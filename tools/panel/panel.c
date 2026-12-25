/* panel.exe - kleines MQTT-Bedienfeld fuer den CP 312 ETH (Windows CE 4.2, 800x600, Touch).
   Das Panel ist "dumm": Beschriftung und Zustand der Tasten kommen ueber MQTT, eine Beruehrung
   wird als MQTT-Nachricht gemeldet. Einstellungen stehen in panel.ini neben dem Programm.

   Panel -> Broker:  <prefix>/status  online|offline (gespeichert)
                     <prefix>/press   Nummer der beruehrten Taste (1..12)
                     <prefix>/key     Tastencode einer Fronttaste (dezimal)
   Broker -> Panel:  <prefix>/set/text              Kopfzeile
                     <prefix>/set/button/N/label    Beschriftung von Taste N
                     <prefix>/set/button/N/state    ON oder OFF
                     <prefix>/set/beep              Summer: "Ton" oder "Ton Dauer_ms", auch mehrere Paare
                                                    hintereinander, z. B. "3 150 0 100 3 150".
                                                    Ton 0 = Pause, 1 = tief, 2 = mittel, 3 = hoch.
                                                    Gespeicherte Nachrichten werden nicht gespielt.
                     <prefix>/set/brightness        Helligkeit im Betrieb, 0..32
                     <prefix>/set/display           ON = hell, DIM = gedimmt, OFF = Beleuchtung aus
                     <prefix>/set/dimmode           was nach dimafter geschieht: OFF (Voreinstellung) oder DIM
                     <prefix>/set/led               Leuchtdiode der Front: "N ZUSTAND BLINKEN", z. B. "1 0 0" = LED 1 aus,
                                                    "1 1 0" = an, "1 1 1" = blinkt (ZUSTAND/BLINKEN: Bit 0 erste Farbe,
                                                    Bit 1 zweite Farbe). Ergebnis auf <prefix>/debug.
                     <prefix>/set/dimlevel          Helligkeit im abgedunkelten Zustand, 0..32
                     <prefix>/set/dimafter          Sekunden ohne Beruehrung bis zum Abdunkeln, 0 = nie
   Panel -> Broker:  <prefix>/display  on|dim|off (gespeichert), <prefix>/brightness  Wert beim Start

   Gedimmt oder aus weckt die erste Beruehrung nur auf; sie loest keine Taste aus.
   Beleuchtung aus = Bit 6 im CPLD-Register 0x08000010 gesetzt (am Geraet ausprobiert, 25.12.2026). */
#include <winsock2.h>
#include <windows.h>
#include "mqtt.h"

#define NBTN 12
#define COLS 4
#define ROWS 3
#define HEAD 70
#define WM_NEU (WM_APP + 1)
#define WM_HELL (WM_APP + 2)             /* wp: 1 Helligkeit, 2 Anzeige an/aus, 3 Dimmwert, 4 Dimmzeit; lp: Wert */

typedef struct { WCHAR label[48]; int on; int flash; RECT rc; } BTN;

static BTN g_btn[NBTN];
static WCHAR g_head[64] = L"CP 312";
static WCHAR g_stat[48] = L"startet";
static char c_broker[64] = "", c_user[64] = "", c_pass[64] = "", c_prefix[32] = "cp312", c_client[32] = "cp312";
static int c_port = 1883;
static HWND g_wnd; static HDC g_mem; static HBITMAP g_bmp; static HFONT g_fbig, g_fsmall;
static int g_w, g_h; static RECT g_exit;
static CRITICAL_SECTION cs_tx, cs_st;
static SOCKET g_sock = INVALID_SOCKET;
static volatile int g_quit = 0, g_online = 0;

/* Summer: CP3Buzzer aus der Hersteller-Bibliothek cp3api.dll (0 = aus, 1..3 = Tonhoehe) */
#define BEEPMAX 16                       /* hoechstens so viele Paare Ton/Dauer */
typedef void (*buzfn)(unsigned short);
static buzfn g_buz; static HANDLE g_bev;
static int g_seq[BEEPMAX * 2], g_nseq;   /* geschuetzt durch cs_st */

/* Helligkeit: CP3GetBrightness/CP3SetBrightness aus cp3api.dll, Wertebereich 0..32 (Zeiger auf ein Byte) */
typedef unsigned (*brifn)(unsigned char *);
static brifn g_getbr, g_setbr;
static int g_bright = 32, g_dim = 0, c_dimafter = 0, c_dimlevel = 0, c_dimmode = 2;   /* g_dim: 0 hell, 1 gedimmt, 2 aus */
static DWORD g_lasttouch;
static void setbr(int v) { unsigned char b; if (v < 0) v = 0; if (v > 32) v = 32; b = (unsigned char)v; if (g_setbr) g_setbr(&b); }
static int pint(const unsigned char *p, int pl) { int v = 0, i = 0; while (i < pl && p[i] >= '0' && p[i] <= '9' && v < 100000) v = v * 10 + (p[i++] - '0'); return v; }

static void beepset(const unsigned char *p, int pl) {                   /* Aufrufer haelt cs_st */
    int i = 0, n = 0;
    while (i < pl && n < BEEPMAX * 2) {
        int v = 0, d = 0;
        while (i < pl && (p[i] < '0' || p[i] > '9')) i++;
        while (i < pl && p[i] >= '0' && p[i] <= '9') { if (v < 100000) v = v * 10 + (p[i] - '0'); i++; d = 1; }
        if (d) g_seq[n++] = v;
    }
    if (n & 1) g_seq[n++] = 200;                                        /* Dauer fehlt: 200 ms */
    for (i = 0; i < n; i += 2) { if (g_seq[i] > 3) g_seq[i] = 0; if (g_seq[i + 1] > 5000) g_seq[i + 1] = 5000; }
    g_nseq = n;
    if (g_bev) SetEvent(g_bev);
}
static DWORD WINAPI beeper(LPVOID arg) {
    int seq[BEEPMAX * 2], n, i;
    while (!g_quit) {
        if (WaitForSingleObject(g_bev, INFINITE) != WAIT_OBJECT_0) break;
    neu:
        if (g_quit) break;
        EnterCriticalSection(&cs_st); n = g_nseq; memcpy(seq, g_seq, sizeof seq); LeaveCriticalSection(&cs_st);
        for (i = 0; i < n; i += 2) {
            g_buz((unsigned short)seq[i]);
            if (WaitForSingleObject(g_bev, seq[i + 1]) == WAIT_OBJECT_0) { g_buz(0); goto neu; }   /* neue Folge */
        }
        g_buz(0);
    }
    g_buz(0);
    return 0;
}

static void u8(const unsigned char *s, int n, WCHAR *o, int max) {      /* UTF-8 -> Unicode (nur BMP) */
    int i = 0, k = 0;
    while (i < n && k < max - 1) {
        unsigned c = s[i++];
        if (c >= 0xE0 && c < 0xF0 && i + 1 < n) { c = ((c & 15) << 12) | ((s[i] & 63) << 6) | (s[i + 1] & 63); i += 2; }
        else if (c >= 0xC0 && c < 0xE0 && i < n) { c = ((c & 31) << 6) | (s[i] & 63); i += 1; }
        else if (c >= 0x80) c = '?';
        o[k++] = (WCHAR)c;
    }
    o[k] = 0;
}
static void setstat(const WCHAR *s) {
    EnterCriticalSection(&cs_st); { int i = 0; while (i < 47 && s[i]) { g_stat[i] = s[i]; i++; } g_stat[i] = 0; } LeaveCriticalSection(&cs_st);
    if (g_wnd) PostMessageW(g_wnd, WM_NEU, 0, 0);
}
static int tx(const unsigned char *p, int n) {
    int ok = 0;
    EnterCriticalSection(&cs_tx);
    if (g_sock != INVALID_SOCKET && send(g_sock, (const char *)p, n, 0) == n) ok = 1;
    LeaveCriticalSection(&cs_tx);
    return ok;
}
static int pub(const char *sub, const char *payload, int retain) {
    unsigned char pkt[600]; char t[80];
    strcpy(t, c_prefix); strcat(t, "/"); strcat(t, sub);
    return tx(pkt, mq_publish(pkt, t, payload, retain));
}
static void num(char *d, int v) { char t[12]; int n = 0, k = 0; if (v < 0) v = 0; do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v); while (n) d[k++] = t[--n]; d[k] = 0; }
static void cpy(char *d, const char *s, int n, int max) { if (n > max - 1) n = max - 1; memcpy(d, s, n); d[n] = 0; }

static void readini(void) {
    WCHAR path[MAX_PATH]; char buf[2048]; DWORD got = 0; HANDLE f; int n, i = 0;
    n = GetModuleFileNameW(NULL, path, MAX_PATH);
    if (n < 4) return;
    lstrcpyW(path + n - 3, L"ini");
    f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    ReadFile(f, buf, sizeof buf - 1, &got, NULL); CloseHandle(f); buf[got] = 0;
    while (i < (int)got) {
        int ls = i, eq = -1, le;
        while (i < (int)got && buf[i] != '\n' && buf[i] != '\r') { if (buf[i] == '=' && eq < 0) eq = i; i++; }
        le = i; while (i < (int)got && (buf[i] == '\n' || buf[i] == '\r')) i++;
        while (le > ls && (buf[le - 1] == ' ' || buf[le - 1] == '\t')) le--;
        if (eq < 0 || buf[ls] == '#' || buf[ls] == ';') continue;
        {
            const char *k = buf + ls, *v = buf + eq + 1; int kl = eq - ls, vl = le - eq - 1;
            if (vl < 0) vl = 0;
            if (kl == 6 && !memcmp(k, "broker", 6)) cpy(c_broker, v, vl, 64);
            else if (kl == 4 && !memcmp(k, "user", 4)) cpy(c_user, v, vl, 64);
            else if (kl == 8 && !memcmp(k, "password", 8)) cpy(c_pass, v, vl, 64);
            else if (kl == 6 && !memcmp(k, "prefix", 6)) cpy(c_prefix, v, vl, 32);
            else if (kl == 6 && !memcmp(k, "client", 6)) cpy(c_client, v, vl, 32);
            else if (kl == 5 && !memcmp(k, "title", 5)) u8((const unsigned char *)v, vl, g_head, 64);
            else if (kl == 8 && !memcmp(k, "dimafter", 8)) { char t[8]; cpy(t, v, vl, 8); c_dimafter = atoi(t); }
            else if (kl == 8 && !memcmp(k, "dimlevel", 8)) { char t[8]; cpy(t, v, vl, 8); c_dimlevel = atoi(t); }
            else if (kl == 7 && !memcmp(k, "dimmode", 7)) c_dimmode = (vl && (v[0] == 'd' || v[0] == 'D')) ? 1 : 2;
            else if (kl == 4 && !memcmp(k, "port", 4)) { char t[8]; cpy(t, v, vl, 8); c_port = atoi(t); }
        }
    }
}

/* Diagnose: Register des Grafikbausteins Epson S1D13806 lesen und schreiben. Basisadresse 0x14000000 aus der
   Registry (Drivers\Display\SED1386_121_TFT, RegBase). Nachricht "r" = wichtige Register melden,
   "w ADR WERT" (hexadezimal) = ein Byte schreiben und danach melden. Ergebnis auf <prefix>/debug. */
BOOL VirtualCopy(LPVOID dst, LPVOID src, DWORD cb, DWORD prot);
static volatile unsigned char *g_s1d;
static int hexv(const unsigned char *p, int pl, int *i) {
    int v = 0; while (*i < pl && p[*i] == ' ') (*i)++;
    for (; *i < pl; (*i)++) { int c = p[*i]; if (c >= '0' && c <= '9') v = v * 16 + c - '0'; else if ((c | 32) >= 'a' && (c | 32) <= 'f') v = v * 16 + (c | 32) - 'a' + 10; else break; }
    return v;
}
static void s1d(const unsigned char *p, int pl) {
    static const int reg[] = { 0x000, 0x001, 0x004, 0x005, 0x008, 0x009, 0x040, 0x1F0, 0x1F1, 0x1FC };
    static const char hx[] = "0123456789ABCDEF"; char t[160]; int i, k = 0;
    if (!g_s1d) {
        void *v = VirtualAlloc(NULL, 0x1000, MEM_RESERVE, PAGE_NOACCESS);
        if (!v || !VirtualCopy(v, (LPVOID)(0x14000000 >> 8), 0x1000, PAGE_READWRITE | PAGE_NOCACHE | 0x400 /* PAGE_PHYSICAL */)) { pub("debug", "s1d: Abbildung fehlgeschlagen", 0); return; }
        g_s1d = (volatile unsigned char *)v;
    }
    if (pl > 1 && p[0] == 'w') { int j = 1, a = hexv(p, pl, &j), w = hexv(p, pl, &j); if (a < 0x1000) g_s1d[a] = (unsigned char)w; }
    strcpy(t, "s1d"); k = 3;
    for (i = 0; i < (int)(sizeof reg / sizeof reg[0]); i++) {
        unsigned char b = g_s1d[reg[i]];
        t[k++] = ' '; t[k++] = hx[reg[i] >> 8]; t[k++] = hx[(reg[i] >> 4) & 15]; t[k++] = hx[reg[i] & 15]; t[k++] = '=';
        t[k++] = hx[b >> 4]; t[k++] = hx[b & 15];
    }
    t[k] = 0; pub("debug", t, 0);
}

/* Diagnose: Anschluesse des Prozessors (PXA255, GPIO-Register ab 0x40E00000).
   "r"      = Pegel (GPLR0-2), Richtung (GPDR0-2) und Sonderfunktion (GAFR0_L..GAFR2_U) melden
   "p N MS" = Ausgang N (dezimal) fuer MS Millisekunden umschalten und wieder zuruecksetzen (hoechstens 10 s).
              Das Zuruecksetzen laeuft im Panel selbst, auch wenn dabei das Netzwerk ausfaellt. */
static volatile unsigned long *g_gpio;
static void hex8(char *t, unsigned long v) { static const char hx[] = "0123456789ABCDEF"; int i; for (i = 0; i < 8; i++) t[i] = hx[(v >> (28 - 4 * i)) & 15]; t[8] = 0; }
static void gpio(const unsigned char *p, int pl) {
    char t[200]; int i;
    if (!g_gpio) {
        void *v = VirtualAlloc(NULL, 0x1000, MEM_RESERVE, PAGE_NOACCESS);
        if (!v || !VirtualCopy(v, (LPVOID)(0x40E00000 >> 8), 0x1000, PAGE_READWRITE | PAGE_NOCACHE | 0x400)) { pub("debug", "gpio: Abbildung fehlgeschlagen", 0); return; }
        g_gpio = (volatile unsigned long *)v;
    }
    if (pl > 1 && p[0] == 'p') {
        int n = 0, ms = 0, j = 1, bank; unsigned long bit, was;
        while (j < pl && p[j] == ' ') j++;
        while (j < pl && p[j] >= '0' && p[j] <= '9') n = n * 10 + (p[j++] - '0');
        while (j < pl && p[j] == ' ') j++;
        while (j < pl && p[j] >= '0' && p[j] <= '9' && ms < 100000) ms = ms * 10 + (p[j++] - '0');
        if (n > 80 || ms < 1) return;
        if (ms > 10000) ms = 10000;
        bank = n / 32; bit = 1UL << (n % 32);
        if (!(g_gpio[3 + bank] & bit)) { pub("debug", "gpio: kein Ausgang", 0); return; }
        was = g_gpio[bank] & bit;
        g_gpio[(was ? 9 : 6) + bank] = bit;                             /* GPCR bzw. GPSR */
        Sleep(ms);
        g_gpio[(was ? 6 : 9) + bank] = bit;
        strcpy(t, "gpio "); num(t + 5, n); strcat(t, was ? " war 1, kurz 0" : " war 0, kurz 1"); pub("debug", t, 0);
        return;
    }
    strcpy(t, "gpio L"); for (i = 0; i < 3; i++) { strcat(t, " "); hex8(t + strlen(t), g_gpio[i]); }
    strcat(t, " D"); for (i = 3; i < 6; i++) { strcat(t, " "); hex8(t + strlen(t), g_gpio[i]); }
    strcat(t, " AF"); for (i = 21; i < 27; i++) { strcat(t, " "); hex8(t + strlen(t), g_gpio[i]); }
    pub("debug", t, 0);
}

/* Diagnose: beliebige physikalische Adresse lesen oder schreiben (alles hexadezimal).
   "r8 ADR N", "r16 ADR N", "r32 ADR N" = N Werte ab ADR lesen (hoechstens 16)
   "w8 ADR WERT", "w16 ADR WERT", "w32 ADR WERT" = einen Wert schreiben und zuruecklesen
   "p16 ADR WERT MS" (auch p8, p32) = WERT schreiben, MS Millisekunden (dezimal) warten, alten Wert zurueckschreiben */
static void *physmap(unsigned long adr) {
    static unsigned long page[8]; static void *va[8]; static int n; int i; void *v;
    for (i = 0; i < n; i++) if (page[i] == (adr & ~0xFFFUL)) return (char *)va[i] + (adr & 0xFFF);
    if (n == 8) return NULL;
    v = VirtualAlloc(NULL, 0x1000, MEM_RESERVE, PAGE_NOACCESS);
    if (!v || !VirtualCopy(v, (LPVOID)((adr & ~0xFFFUL) >> 8), 0x1000, PAGE_READWRITE | PAGE_NOCACHE | 0x400)) return NULL;
    page[n] = adr & ~0xFFFUL; va[n++] = v;
    return (char *)v + (adr & 0xFFF);
}
static unsigned long mrd(void *q, int w) { return w == 8 ? *(volatile unsigned char *)q : w == 16 ? *(volatile unsigned short *)q : *(volatile unsigned long *)q; }
static void mwr(void *q, int w, unsigned long v) { if (w == 8) *(volatile unsigned char *)q = (unsigned char)v; else if (w == 16) *(volatile unsigned short *)q = (unsigned short)v; else *(volatile unsigned long *)q = v; }
static void mem(const unsigned char *p, int pl) {
    char t[220], h[9]; int j = 1, w = 0, i, cnt; unsigned long adr, val, old; void *q; char op;
    if (pl < 3) return;
    op = (char)p[0];
    while (j < pl && p[j] >= '0' && p[j] <= '9') w = w * 10 + (p[j++] - '0');
    if (w != 8 && w != 16 && w != 32) return;
    adr = (unsigned long)hexv(p, pl, &j); val = (unsigned long)hexv(p, pl, &j);
    if ((adr & (w / 8 - 1)) || !(q = physmap(adr))) { pub("debug", "mem: Adresse nicht abbildbar", 0); return; }
    strcpy(t, "mem "); hex8(h, adr); strcat(t, h); strcat(t, ":");
    if (op == 'r') {
        cnt = (int)val; if (cnt < 1) cnt = 1; if (cnt > 16) cnt = 16;
        if ((adr & 0xFFF) + (unsigned long)cnt * (w / 8) > 0x1000) cnt = (int)((0x1000 - (adr & 0xFFF)) / (w / 8));
        for (i = 0; i < cnt; i++) { hex8(h, mrd((char *)q + i * (w / 8), w)); strcat(t, " "); strcat(t, h + 8 - w / 4); }
    } else if (op == 'w') {
        mwr(q, w, val); hex8(h, mrd(q, w)); strcat(t, " geschrieben, liest "); strcat(t, h + 8 - w / 4);
    } else if (op == 'p') {
        int ms = 0; while (j < pl && p[j] == ' ') j++;
        while (j < pl && p[j] >= '0' && p[j] <= '9' && ms < 100000) ms = ms * 10 + (p[j++] - '0');
        if (ms < 1) return; if (ms > 10000) ms = 10000;
        old = mrd(q, w); mwr(q, w, val); Sleep(ms); mwr(q, w, old);
        hex8(h, old); strcat(t, " kurz geaendert, zurueck auf "); strcat(t, h + 8 - w / 4);
    } else return;
    pub("debug", t, 0);
}

/* Leuchtdioden ueber die Hersteller-Bibliothek: CP3LedOpen(Index 0..63) liefert die Nummer (Index + 1) oder 0,
   wenn die LED schon belegt ist; CP3LedState(Nummer, Zustand, Blinken) prueft nur, ob sie belegt ist. */
typedef unsigned (*ledofn)(unsigned); typedef unsigned (*ledsfn)(unsigned, unsigned char, unsigned char);
static ledofn g_ledopen; static ledsfn g_ledstate;
static void led(const unsigned char *p, int pl) {
    int v[3] = { 0, 0, 0 }, i = 0, k; unsigned r, h = 99; char t[80];
    for (k = 0; k < 3; k++) { while (i < pl && p[i] == ' ') i++; while (i < pl && p[i] >= '0' && p[i] <= '9') v[k] = v[k] * 10 + (p[i++] - '0'); }
    if (!g_ledstate || v[0] < 1 || v[0] > 64) { pub("debug", "led: nicht verfuegbar", 0); return; }
    r = g_ledstate((unsigned)v[0], (unsigned char)v[1], (unsigned char)v[2]);
    if (!r && g_ledopen) { h = g_ledopen((unsigned)v[0] - 1); r = g_ledstate((unsigned)v[0], (unsigned char)v[1], (unsigned char)v[2]); }
    strcpy(t, "led "); num(t + strlen(t), v[0]); strcat(t, " zustand "); num(t + strlen(t), v[1]); strcat(t, " blinken "); num(t + strlen(t), v[2]);
    strcat(t, r ? " ok" : " abgelehnt"); if (h != 99) { strcat(t, ", vorher geoeffnet="); num(t + strlen(t), (int)h); }
    pub("debug", t, 0);
}

/* Ein empfangenes Paket auswerten. Rueckgabe 0 = Verbindung beenden. */
static int handle(const unsigned char *b, int hl, int total) {
    int type = b[0] >> 4;
    if (type == 2) {                                                     /* CONNACK */
        unsigned char pkt[200]; char t[80]; WCHAR m[48];
        if (total < hl + 2) return 0;
        if (b[hl + 1] != 0) { wsprintfW(m, L"Broker lehnt ab (%d)", b[hl + 1]); setstat(m); return 0; }
        g_online = 1;
        pub("status", "online", 1);
        { char v[8]; num(v, g_bright); pub("brightness", v, 0); pub("display", g_dim == 2 ? "off" : g_dim ? "dim" : "on", 1); }
        strcpy(t, c_prefix); strcat(t, "/set/#");
        tx(pkt, mq_subscribe(pkt, 1, t));
        setstat(L"verbunden");
    } else if (type == 3) {                                              /* PUBLISH */
        int qos = (b[0] >> 1) & 3, tl, po, pl, pre; const unsigned char *t, *p; char num[4]; int k = 0, idx;
        if (total < hl + 2) return 1;
        tl = (b[hl] << 8) | b[hl + 1]; t = b + hl + 2; po = hl + 2 + tl + (qos ? 2 : 0);
        if (po > total) return 1;
        p = b + po; pl = total - po;
        pre = (int)strlen(c_prefix);
        if (tl < pre + 5 || memcmp(t, c_prefix, pre) || memcmp(t + pre, "/set/", 5)) return 1;
        t += pre + 5; tl -= pre + 5;
        EnterCriticalSection(&cs_st);
        if (tl == 4 && !memcmp(t, "text", 4)) u8(p, pl, g_head, 64);
        else if (tl == 4 && !memcmp(t, "beep", 4)) { if (!(b[0] & 1)) beepset(p, pl); }
        else if (tl == 10 && !memcmp(t, "brightness", 10)) PostMessageW(g_wnd, WM_HELL, 1, pint(p, pl));
        else if (tl == 7 && !memcmp(t, "display", 7))       /* lp: 0 hell, 1 gedimmt, 2 aus */
            PostMessageW(g_wnd, WM_HELL, 2, (pl >= 2 && (p[0] | 32) == 'o' && (p[1] | 32) == 'n') || (pl == 1 && p[0] == '1') ? 0 : (pl && (p[0] | 32) == 'd') ? 1 : 2);
        else if (tl == 7 && !memcmp(t, "dimmode", 7)) PostMessageW(g_wnd, WM_HELL, 6, (pl && (p[0] | 32) == 'd') ? 1 : 2);
        else if (tl == 5 && !memcmp(t, "video", 5)) { if (!(b[0] & 1)) PostMessageW(g_wnd, WM_HELL, 5, pl && p[0] == '?' ? 2 : (pl >= 2 && (p[1] == 'N' || p[1] == 'n'))); }
        else if (tl == 3 && !memcmp(t, "s1d", 3)) { if (!(b[0] & 1)) s1d(p, pl); }
        else if (tl == 4 && !memcmp(t, "gpio", 4)) { if (!(b[0] & 1)) gpio(p, pl); }
        else if (tl == 3 && !memcmp(t, "mem", 3)) { if (!(b[0] & 1)) mem(p, pl); }
        else if (tl == 3 && !memcmp(t, "led", 3)) { if (!(b[0] & 1)) led(p, pl); }
        else if (tl == 8 && !memcmp(t, "dimlevel", 8)) PostMessageW(g_wnd, WM_HELL, 3, pint(p, pl));
        else if (tl == 8 && !memcmp(t, "dimafter", 8)) PostMessageW(g_wnd, WM_HELL, 4, pint(p, pl));
        else if (tl > 7 && !memcmp(t, "button/", 7)) {
            t += 7; tl -= 7;
            while (k < tl && k < 3 && t[k] >= '0' && t[k] <= '9') { num[k] = (char)t[k]; k++; }
            num[k] = 0; idx = atoi(num) - 1;
            if (idx >= 0 && idx < NBTN && k < tl && t[k] == '/') {
                t += k + 1; tl -= k + 1;
                if (tl == 5 && !memcmp(t, "label", 5)) u8(p, pl, g_btn[idx].label, 48);
                else if (tl == 5 && !memcmp(t, "state", 5))
                    g_btn[idx].on = (pl >= 2 && (p[0] == 'O' || p[0] == 'o') && (p[1] == 'N' || p[1] == 'n')) || (pl == 1 && p[0] == '1');
            }
        }
        LeaveCriticalSection(&cs_st);
        PostMessageW(g_wnd, WM_NEU, 0, 0);
    }
    return 1;
}

static DWORD WINAPI net(LPVOID arg) {
    static unsigned char buf[MQ_MAXPKT]; unsigned char pkt[600]; char will[80];
    while (!g_quit) {
        struct sockaddr_in a; SOCKET s; int n = 0, k, hl, pl; DWORD lastping, lastrx; unsigned long ip;
        memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons((unsigned short)c_port);
        ip = inet_addr(c_broker);
        if (ip == INADDR_NONE) { struct hostent *h = gethostbyname(c_broker); if (h) memcpy(&ip, h->h_addr_list[0], 4); }
        a.sin_addr.s_addr = ip;
        s = socket(AF_INET, SOCK_STREAM, 0);
        if (ip == INADDR_NONE || s == INVALID_SOCKET || connect(s, (struct sockaddr *)&a, sizeof a) != 0) {
            if (s != INVALID_SOCKET) closesocket(s);
            setstat(L"Broker nicht erreichbar");
            for (k = 0; k < 50 && !g_quit; k++) Sleep(100);
            continue;
        }
        EnterCriticalSection(&cs_tx); g_sock = s; LeaveCriticalSection(&cs_tx);
        strcpy(will, c_prefix); strcat(will, "/status");
        tx(pkt, mq_connect(pkt, c_client, c_user, c_pass, will, "offline", 60));
        lastping = lastrx = GetTickCount();
        while (!g_quit) {
            fd_set r; struct timeval tv; DWORD now;
            tv.tv_sec = 1; tv.tv_usec = 0; FD_ZERO(&r); FD_SET(s, &r);
            k = select(0, &r, NULL, NULL, &tv);
            if (k < 0) break;
            if (k > 0) {
                k = recv(s, (char *)buf + n, sizeof buf - n, 0);
                if (k <= 0) break;
                n += k; lastrx = GetTickCount(); k = 1;
                while ((pl = mq_peek(buf, n, &hl)) > 0) {
                    k = handle(buf, hl, pl);
                    memmove(buf, buf + pl, n - pl); n -= pl;
                    if (!k) break;
                }
                if (!k || pl < 0 || n == (int)sizeof buf) break;
            }
            now = GetTickCount();
            if (now - lastping > 20000) { static const unsigned char ping[2] = { 0xC0, 0 }; if (!tx(ping, 2)) break; lastping = now; }
            if (now - lastrx > 70000) break;
        }
        EnterCriticalSection(&cs_tx); g_sock = INVALID_SOCKET; LeaveCriticalSection(&cs_tx);
        closesocket(s);
        if (g_online) setstat(L"Verbindung getrennt");
        g_online = 0;
        for (k = 0; k < 50 && !g_quit; k++) Sleep(100);
    }
    return 0;
}

static void fill(HDC dc, const RECT *r, COLORREF c) { HBRUSH b = CreateSolidBrush(c); FillRect(dc, r, b); DeleteObject(b); }

static void paint(void) {
    RECT r; int i; WCHAR st[48];
    SetRect(&r, 0, 0, g_w, g_h); fill(g_mem, &r, RGB(18, 22, 30));
    SetRect(&r, 0, 0, g_w, HEAD); fill(g_mem, &r, RGB(34, 42, 58));
    SetBkMode(g_mem, TRANSPARENT);
    EnterCriticalSection(&cs_st);
    SelectObject(g_mem, g_fbig); SetTextColor(g_mem, RGB(255, 255, 255));
    SetRect(&r, 16, 0, g_w - 330, HEAD); DrawTextW(g_mem, g_head, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    lstrcpyW(st, g_stat);
    SelectObject(g_mem, g_fsmall); SetTextColor(g_mem, g_online ? RGB(120, 220, 120) : RGB(255, 140, 90));
    SetRect(&r, g_w - 330, 0, g_w - 80, HEAD); DrawTextW(g_mem, st, -1, &r, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    fill(g_mem, &g_exit, RGB(70, 80, 100)); SetTextColor(g_mem, RGB(220, 220, 220));
    r = g_exit; DrawTextW(g_mem, L"X", -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(g_mem, g_fbig);
    for (i = 0; i < NBTN; i++) {
        BTN *b = &g_btn[i]; COLORREF c = b->flash ? RGB(110, 150, 255) : b->on ? RGB(245, 175, 35) : RGB(58, 66, 82);
        fill(g_mem, &b->rc, c);
        SetTextColor(g_mem, (b->on || b->flash) ? RGB(0, 0, 0) : RGB(235, 235, 235));
        r = b->rc; InflateRect(&r, -8, -8);
        DrawTextW(g_mem, b->label, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    LeaveCriticalSection(&cs_st);
}

/* Versuch: Anzeige ueber den Bildschirmtreiber schalten (ExtEscape SETPOWERMANAGEMENT). mode 0 = aus, 1 = an,
   2 = nur abfragen. Das Ergebnis geht auf <prefix>/debug. */
static void video(int mode) {
    struct { ULONG len, ver, state; } v; HDC dc = GetDC(g_wnd); char t[64]; int q1 = 6147, q2 = 6148, a, b, r = -99;
    a = ExtEscape(dc, 8, sizeof q1, (LPCSTR)&q1, 0, NULL); b = ExtEscape(dc, 8, sizeof q2, (LPCSTR)&q2, 0, NULL);
    if (mode < 2) { v.len = sizeof v; v.ver = 1; v.state = mode ? 1 : 4; r = ExtEscape(dc, 6147, sizeof v, (LPCSTR)&v, 0, NULL); }
    ReleaseDC(g_wnd, dc);
    strcpy(t, "video mode="); num(t + strlen(t), mode);
    strcat(t, " query set="); if (a < 0) strcat(t, "-"); num(t + strlen(t), a < 0 ? -a : a);
    strcat(t, " get="); if (b < 0) strcat(t, "-"); num(t + strlen(t), b < 0 ? -b : b);
    strcat(t, " ret="); if (r < 0) strcat(t, "-"); num(t + strlen(t), r < 0 ? -r : r);
    pub("debug", t, 0);
}

static void backlight(int on) {                                         /* Bit 6 in CPLD +0x10: 1 = Beleuchtung aus */
    volatile unsigned short *q = (volatile unsigned short *)physmap(0x08000010); unsigned short v;
    if (!q) return;
    v = (unsigned short)(*q & 0xFF);
    *q = on ? (unsigned short)(v & ~0x40) : (unsigned short)(v | 0x40);
}
static void dim(int st) {                                               /* nur aus dem Fensterthread; 0 hell, 1 gedimmt, 2 aus */
    if (st == g_dim) return;
    if (st != 2) setbr(st ? c_dimlevel : g_bright);
    if (g_dim == 2) backlight(1);
    if (st == 2) backlight(0);
    g_dim = st;
    if (!st) g_lasttouch = GetTickCount();
    pub("display", st == 2 ? "off" : st ? "dim" : "on", 1);
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    switch (m) {
    case WM_HELL:
        if (wp == 1) { g_bright = (int)lp > 32 ? 32 : (int)lp; if (!g_dim) setbr(g_bright); }
        else if (wp == 2) dim((int)lp);
        else if (wp == 3) { c_dimlevel = (int)lp > 32 ? 32 : (int)lp; if (g_dim == 1) setbr(c_dimlevel); }
        else if (wp == 6) c_dimmode = (int)lp;
        else if (wp == 4) { c_dimafter = (int)lp; g_lasttouch = GetTickCount(); }
        else if (wp == 5) video((int)lp);
        return 0;
    case WM_NEU: InvalidateRect(w, NULL, FALSE); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: { PAINTSTRUCT ps; HDC dc = BeginPaint(w, &ps); paint(); BitBlt(dc, 0, 0, g_w, g_h, g_mem, 0, 0, SRCCOPY); EndPaint(w, &ps); return 0; }
    case WM_LBUTTONDOWN: {
        POINT p; int i; p.x = (short)LOWORD(lp); p.y = (short)HIWORD(lp);
        g_lasttouch = GetTickCount();
        if (g_dim) { dim(0); return 0; }                                /* nur aufwecken, keine Taste */
        if (GetFocus() != w) { pub("debug", "touch ohne fokus", 0); SetForegroundWindow(w); SetFocus(w); }
        if (PtInRect(&g_exit, p)) { if (MessageBoxW(w, L"Panel beenden?", L"CP 312", MB_YESNO) == IDYES) DestroyWindow(w); return 0; }
        for (i = 0; i < NBTN; i++) if (PtInRect(&g_btn[i].rc, p)) {
            char n[8]; num(n, i + 1);
            g_btn[i].flash = 1; InvalidateRect(w, NULL, FALSE); SetTimer(w, 1, 200, NULL);
            pub("press", n, 0); break;
        }
        return 0; }
    case WM_TIMER: { int i;
        if (wp == 2) { if (!g_dim && c_dimafter > 0 && GetTickCount() - g_lasttouch > (DWORD)c_dimafter * 1000) dim(c_dimmode); return 0; }
        KillTimer(w, 1); for (i = 0; i < NBTN; i++) g_btn[i].flash = 0; InvalidateRect(w, NULL, FALSE); return 0; }
    case WM_KEYDOWN: { char n[12]; g_lasttouch = GetTickCount(); if (g_dim) dim(0); num(n, (int)wp); pub("key", n, 0); return 0; }
    /* Diagnose: weitere Tastatur- und Fokusmeldungen auf <prefix>/debug melden */
    case WM_KEYUP: case WM_CHAR: case WM_SYSKEYDOWN: case WM_SYSKEYUP: case WM_HOTKEY: {
        char t[32]; strcpy(t, m == WM_KEYUP ? "keyup " : m == WM_CHAR ? "char " : m == WM_SYSKEYDOWN ? "syskeydown " : m == WM_SYSKEYUP ? "syskeyup " : "hotkey ");
        num(t + strlen(t), (int)wp); pub("debug", t, 0); break; }
    case WM_SETFOCUS: pub("debug", "setfocus", 0); break;
    case WM_KILLFOCUS: pub("debug", "killfocus", 0); break;
    case WM_ACTIVATE: pub("debug", LOWORD(wp) ? "activate" : "deactivate", 0); if (LOWORD(wp)) SetFocus(w); return 0;
    case WM_DESTROY: {
        static const unsigned char bye[2] = { 0xE0, 0 };
        pub("status", "offline", 1); tx(bye, 2); g_quit = 1; if (g_bev) SetEvent(g_bev); PostQuitMessage(0); return 0; }
    }
    return DefWindowProcW(w, m, wp, lp);
}

int WINAPI WinMain(HINSTANCE hi, HINSTANCE hp, LPWSTR cmd, int show) {
    WNDCLASSW wc; MSG msg; WSADATA wsa; LOGFONTW lf; HDC dc; int i, bw, bh, gap = 10; DWORD tid;
    InitializeCriticalSection(&cs_tx); InitializeCriticalSection(&cs_st);
    WSAStartup(MAKEWORD(1, 1), &wsa);
    readini();
    g_w = GetSystemMetrics(SM_CXSCREEN); g_h = GetSystemMetrics(SM_CYSCREEN);
    bw = (g_w - gap * (COLS + 1)) / COLS; bh = (g_h - HEAD - gap * (ROWS + 1)) / ROWS;
    for (i = 0; i < NBTN; i++) {
        int x = gap + (i % COLS) * (bw + gap), y = HEAD + gap + (i / COLS) * (bh + gap);
        SetRect(&g_btn[i].rc, x, y, x + bw, y + bh); wsprintfW(g_btn[i].label, L"Taste %d", i + 1);
    }
    SetRect(&g_exit, g_w - 64, 10, g_w - 10, HEAD - 10);
    memset(&wc, 0, sizeof wc); wc.lpfnWndProc = proc; wc.hInstance = hi; wc.lpszClassName = L"CP312Panel";
    RegisterClassW(&wc);
    g_wnd = CreateWindowExW(WS_EX_TOPMOST, L"CP312Panel", L"CP 312 Panel", WS_POPUP | WS_VISIBLE, 0, 0, g_w, g_h, NULL, NULL, hi, NULL);
    if (!g_wnd) return 1;
    dc = GetDC(g_wnd); g_mem = CreateCompatibleDC(dc); g_bmp = CreateCompatibleBitmap(dc, g_w, g_h); ReleaseDC(g_wnd, dc);
    SelectObject(g_mem, g_bmp);
    memset(&lf, 0, sizeof lf); lf.lfHeight = -28; lf.lfWeight = FW_BOLD; lstrcpyW(lf.lfFaceName, L"Tahoma");
    g_fbig = CreateFontIndirectW(&lf); lf.lfHeight = -20; lf.lfWeight = FW_NORMAL; g_fsmall = CreateFontIndirectW(&lf);
    {   HMODULE m = LoadLibraryW(L"cp3api.dll");
        if (m) g_buz = (buzfn)GetProcAddressW(m, L"?CP3Buzzer@@YAXG@Z");
        if (m) { g_getbr = (brifn)GetProcAddressW(m, L"?CP3GetBrightness@@YAIPAE@Z"); g_setbr = (brifn)GetProcAddressW(m, L"?CP3SetBrightness@@YAIPAE@Z"); }
        if (m) { g_ledopen = (ledofn)GetProcAddressW(m, L"?CP3LedOpen@@YAII@Z"); g_ledstate = (ledsfn)GetProcAddressW(m, L"?CP3LedState@@YAIIEE@Z"); }
        if (g_getbr) { unsigned char v = 32; g_getbr(&v); g_bright = v > 32 ? 32 : v; }
        if (g_buz) { g_bev = CreateEventW(NULL, FALSE, FALSE, NULL); CloseHandle(CreateThread(NULL, 0, beeper, NULL, 0, &tid)); }
    }
    if (!c_broker[0]) setstat(L"panel.ini fehlt");
    else CloseHandle(CreateThread(NULL, 0, net, NULL, 0, &tid));
    g_lasttouch = GetTickCount(); SetTimer(g_wnd, 2, 1000, NULL);
    SetForegroundWindow(g_wnd); SetFocus(g_wnd); UpdateWindow(g_wnd);
    while (GetMessageW(&msg, NULL, 0, 0)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    if (g_dim == 2) backlight(1);                                       /* nicht dunkel zuruecklassen */
    if (g_dim) setbr(g_bright);
    Sleep(200);
    return 0;
}
