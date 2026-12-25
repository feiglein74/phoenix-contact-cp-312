/* panel.exe - kleines MQTT-Bedienfeld fuer den CP 312 ETH (Windows CE 4.2, 800x600, Touch).
   Das Panel ist "dumm": Beschriftung und Zustand der Tasten kommen ueber MQTT, eine Beruehrung
   wird als MQTT-Nachricht gemeldet. Einstellungen stehen in panel.ini neben dem Programm.

   Panel -> Broker:  <prefix>/status  online|offline (gespeichert)
                     <prefix>/press   Nummer der beruehrten Taste (1..12)
                     <prefix>/key     Tastencode einer Fronttaste (dezimal)
   Broker -> Panel:  <prefix>/set/text              Kopfzeile
                     <prefix>/set/button/N/label    Beschriftung von Taste N
                     <prefix>/set/button/N/state    ON oder OFF */
#include <winsock2.h>
#include <windows.h>
#include "mqtt.h"

#define NBTN 12
#define COLS 4
#define ROWS 3
#define HEAD 70
#define WM_NEU (WM_APP + 1)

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
            else if (kl == 4 && !memcmp(k, "port", 4)) { char t[8]; cpy(t, v, vl, 8); c_port = atoi(t); }
        }
    }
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

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    switch (m) {
    case WM_NEU: InvalidateRect(w, NULL, FALSE); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: { PAINTSTRUCT ps; HDC dc = BeginPaint(w, &ps); paint(); BitBlt(dc, 0, 0, g_w, g_h, g_mem, 0, 0, SRCCOPY); EndPaint(w, &ps); return 0; }
    case WM_LBUTTONDOWN: {
        POINT p; int i; p.x = (short)LOWORD(lp); p.y = (short)HIWORD(lp);
        if (GetFocus() != w) { pub("debug", "touch ohne fokus", 0); SetForegroundWindow(w); SetFocus(w); }
        if (PtInRect(&g_exit, p)) { if (MessageBoxW(w, L"Panel beenden?", L"CP 312", MB_YESNO) == IDYES) DestroyWindow(w); return 0; }
        for (i = 0; i < NBTN; i++) if (PtInRect(&g_btn[i].rc, p)) {
            char n[8]; num(n, i + 1);
            g_btn[i].flash = 1; InvalidateRect(w, NULL, FALSE); SetTimer(w, 1, 200, NULL);
            pub("press", n, 0); break;
        }
        return 0; }
    case WM_TIMER: { int i; KillTimer(w, 1); for (i = 0; i < NBTN; i++) g_btn[i].flash = 0; InvalidateRect(w, NULL, FALSE); return 0; }
    case WM_KEYDOWN: { char n[12]; num(n, (int)wp); pub("key", n, 0); return 0; }
    /* Diagnose: weitere Tastatur- und Fokusmeldungen auf <prefix>/debug melden */
    case WM_KEYUP: case WM_CHAR: case WM_SYSKEYDOWN: case WM_SYSKEYUP: case WM_HOTKEY: {
        char t[32]; strcpy(t, m == WM_KEYUP ? "keyup " : m == WM_CHAR ? "char " : m == WM_SYSKEYDOWN ? "syskeydown " : m == WM_SYSKEYUP ? "syskeyup " : "hotkey ");
        num(t + strlen(t), (int)wp); pub("debug", t, 0); break; }
    case WM_SETFOCUS: pub("debug", "setfocus", 0); break;
    case WM_KILLFOCUS: pub("debug", "killfocus", 0); break;
    case WM_ACTIVATE: pub("debug", LOWORD(wp) ? "activate" : "deactivate", 0); if (LOWORD(wp)) SetFocus(w); return 0;
    case WM_DESTROY: {
        static const unsigned char bye[2] = { 0xE0, 0 };
        pub("status", "offline", 1); tx(bye, 2); g_quit = 1; PostQuitMessage(0); return 0; }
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
    if (!c_broker[0]) setstat(L"panel.ini fehlt");
    else CloseHandle(CreateThread(NULL, 0, net, NULL, 0, &tid));
    SetForegroundWindow(g_wnd); SetFocus(g_wnd); UpdateWindow(g_wnd);
    while (GetMessageW(&msg, NULL, 0, 0)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    Sleep(200);
    return 0;
}
