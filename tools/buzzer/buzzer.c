/* buzzer.exe – Test der Herstellerfunktion CP3Buzzer aus cp3api.dll (CP 312 ETH, Windows CE 4.2)

   CP3Buzzer(unsigned short w) schreibt laut Disassemblat den Wert (w << 6) als 16-Bit-Wort in ein
   Register (Kern-Aufruf 0x0101284C, virtuelle Adresse 0xAB900018). Ergebnis am Gerät (25.12.2026):
   0 = aus, 1 = tiefer, 2 = mittlerer, 3 = hoher Ton; die Werte 4 … 512 bleiben stumm.

   Aufruf ohne Angabe: Werte 1, 2, 3, 4, 8 … 512 einzeln, vor jedem eine Meldung, dann 1 s an (0 = aus).
   Aufruf mit Zahl:    diesen Wert 1 s lang setzen, dann 0.                                   */
#include <windows.h>

typedef void (*buzfn)(unsigned short);

int WINAPI WinMain(HINSTANCE h, HINSTANCE p, LPWSTR cmd, int n) {
    HMODULE m = LoadLibraryW(L"cp3api.dll");
    buzfn f; int v = 0, i;
    if (!m) { MessageBoxW(NULL, L"cp3api.dll nicht geladen", L"buzzer", MB_OK); return 1; }
    f = (buzfn)GetProcAddressW(m, L"?CP3Buzzer@@YAXG@Z");
    if (!f) { MessageBoxW(NULL, L"CP3Buzzer nicht gefunden", L"buzzer", MB_OK); return 2; }
    while (cmd && *cmd >= L'0' && *cmd <= L'9') v = v * 10 + (*cmd++ - L'0');
    if (v) { f((unsigned short)v); Sleep(1000); f(0); return 0; }
    {   /* Schritt für Schritt: vor jedem Wert eine Meldung, damit klar ist, welcher Wert tönt */
        static const unsigned short w[] = { 1, 2, 3, 4, 8, 16, 32, 64, 128, 256, 512 };
        WCHAR t[80];
        for (i = 0; i < (int)(sizeof w / sizeof w[0]); i++) {
            wsprintfW(t, L"Schritt %d von 11: Wert %d\nNach OK 1 s lang.", i + 1, w[i]);
            MessageBoxW(NULL, t, L"buzzer", MB_OK);
            f(w[i]); Sleep(1000); f(0);
        }
    }
    MessageBoxW(NULL, L"Fertig.", L"buzzer", MB_OK);
    return 0;
}
