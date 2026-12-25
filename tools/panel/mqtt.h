/* Kleinster MQTT-3.1.1-Kern: nur Pakete bauen und zerlegen, keine Netzwerkaufrufe.
   Wird vom Panel (Windows CE) und vom Testprogramm am Laptop gemeinsam benutzt. */
#ifndef MQTT_H
#define MQTT_H
#include <string.h>
#define MQ_MAXPKT 2048

static int mq_str(unsigned char *p, const char *s) {
    int n = (int)strlen(s); p[0] = (unsigned char)(n >> 8); p[1] = (unsigned char)(n & 255);
    memcpy(p + 2, s, n); return n + 2;
}
static int mq_wrap(unsigned char *out, unsigned char hdr, const unsigned char *body, int n) {
    int i = 1, r = n; out[0] = hdr;
    do { unsigned char b = (unsigned char)(r % 128); r /= 128; if (r) b |= 128; out[i++] = b; } while (r);
    memcpy(out + i, body, n); return i + n;
}
/* Alle Zeichenketten duerfen hoechstens 63 Zeichen lang sein (der Aufrufer sorgt dafuer). */
static int mq_connect(unsigned char *out, const char *id, const char *user, const char *pass,
                      const char *willtopic, const char *willmsg, int keepalive) {
    unsigned char b[512]; int n = 0; unsigned char fl = 0x02;           /* saubere Sitzung */
    n += mq_str(b, "MQTT"); b[n++] = 4;
    if (willtopic && *willtopic) fl |= 0x04 | 0x20;                       /* letzter Wille, gespeichert */
    if (user && *user) { fl |= 0x80; if (pass && *pass) fl |= 0x40; }
    b[n++] = fl; b[n++] = (unsigned char)(keepalive >> 8); b[n++] = (unsigned char)(keepalive & 255);
    n += mq_str(b + n, id);
    if (fl & 0x04) { n += mq_str(b + n, willtopic); n += mq_str(b + n, willmsg); }
    if (fl & 0x80) n += mq_str(b + n, user);
    if (fl & 0x40) n += mq_str(b + n, pass);
    return mq_wrap(out, 0x10, b, n);
}
static int mq_publish(unsigned char *out, const char *topic, const char *payload, int retain) {
    unsigned char b[512]; int n = mq_str(b, topic); int pl = (int)strlen(payload);
    memcpy(b + n, payload, pl); n += pl;
    return mq_wrap(out, (unsigned char)(0x30 | (retain ? 1 : 0)), b, n);
}
static int mq_subscribe(unsigned char *out, int pktid, const char *topic) {
    unsigned char b[256]; int n = 0;
    b[n++] = (unsigned char)(pktid >> 8); b[n++] = (unsigned char)(pktid & 255);
    n += mq_str(b + n, topic); b[n++] = 0;                                /* QoS 0 */
    return mq_wrap(out, 0x82, b, n);
}
/* Liegt in buf[0..n) ein vollstaendiges Paket? >0: Gesamtlaenge, 0: noch unvollstaendig, -1: zu gross/fehlerhaft */
static int mq_peek(const unsigned char *b, int n, int *hdrlen) {
    int i = 1, mul = 1, len = 0;
    for (;;) {
        if (i >= n) return 0;
        len += (b[i] & 127) * mul; mul *= 128;
        if (!(b[i++] & 128)) break;
        if (i > 4) return -1;
    }
    if (i + len > MQ_MAXPKT) return -1;
    *hdrlen = i; return (i + len <= n) ? i + len : 0;
}
#endif
