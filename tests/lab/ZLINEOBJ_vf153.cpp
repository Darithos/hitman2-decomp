// Differential test: ZLINEOBJ_vf153 (0x004C0890) against the original code.
// The ZString helpers are mocked by a working little string class (data pointer at +0, inline buffer at +4, longer strings in a static arena that is reset before each
// run so both sides get the same addresses): ctor() 0x005B2900, ctor(char*) 0x005B2980, operator+= 0x005B2C70 (logs the appended bytes), c_str 0x005B3060, dtor 0x005B28D0
// (logs the content, returns a scripted EAX: the real one returns the data pointer, a stack address). 0x004DFA10 (alloc, cdecl) hands out arena memory, 0x004029D0 (free,
// cdecl) logs the pointer. 0x00422270 / 0x00424330 return mock objects (x: vf34 writes the id through its out pointer; y: the font scale float at +0x94). The real __ftol
// (0x005A145C) runs. this->vf154 logs the char at *p, advances p by one and returns a glyph width 0..12; this->vf155 logs (s, n) and returns a width near the limit.
// 0x004BB7D0 logs the bytes of the string it gets (or the global's address 0x006A537C) and returns a scripted EAX. Texts: printable chars with blanks, tabs, CR / LF / CRLF,
// leading newlines, long words (> 0x19 chars), lengths 0..250; this->0x12C = 0 / 1..60, this->0x128 null sometimes. A quarter of the cases is a boundary mode (glyph width 1,
// scale 1.0, exact width) that places the blank the back-off searches for at exactly k = 0x16..0x1C and k = n-1 / n / none, and makes vf155 return exactly the width
// (the `jle` boundary) or more. Not driven: width < 0 (the original reads an uninitialised
// frame dword) and the unreachable `jmp` at 0x004C0B19 (cur == 0 after cur += n).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLINEOBJ_vf153.cpp"

namespace {
alignas(16) uint8_t g_arena[0x40000];
uint32_t g_apos = 0;
alignas(16) uint8_t g_x[0x40], g_y[0x100];
bool g_unit = false;                                                  // boundary mode: every glyph is 1 pixel wide, the width is exact

uint8_t* Alloc(uint32_t n) { uint8_t* p = g_arena + g_apos; g_apos += (n + 15) & ~15u; if (g_apos > sizeof g_arena) g_apos = 0; return p; }
void LogStr(const char* s) { uint32_t n = 0; while (s[n] && n < 600) { lab::g_env.log.push_back((uint8_t)s[n]); ++n; } lab::g_env.log.push_back(0xFFFF0000u | n); }
const char* Data(void* s) { return (const char*)(uintptr_t)lab::get32(s, 0); }
void Assign(uint8_t* s, const char* src, uint32_t n) {
    uint8_t* d = (n + 1 <= 0x7C) ? s + 4 : Alloc(n + 1);
    memmove(d, src, n);
    d[n] = 0;
    lab::putp(s, 0, d);
}
uint32_t __fastcall MCtor0(uint8_t* s, void*) { lab::rec(0x005B2900, nullptr); lab::putp(s, 0, s + 4); s[4] = 0; return (uint32_t)(uintptr_t)s; }
uint32_t __fastcall MCtorStr(uint8_t* s, void*, const char* src) { lab::rec(0x005B2980, nullptr, src); Assign(s, src, (uint32_t)strlen(src)); return (uint32_t)(uintptr_t)s; }
uint32_t __fastcall MAppend(uint8_t* s, void*, uint8_t* o) {
    lab::rec(0x005B2C70, nullptr);
    LogStr(Data(o));
    const char* a = Data(s);
    const char* b = Data(o);
    const uint32_t na = (uint32_t)strlen(a), nb = (uint32_t)strlen(b);
    uint8_t* d = Alloc(na + nb + 1);
    memcpy(d, a, na);
    memcpy(d + na, b, nb);
    d[na + nb] = 0;
    lab::putp(s, 0, d);
    return (uint32_t)(uintptr_t)s;
}
uint32_t __fastcall MDtor(uint8_t* s, void*) { lab::rec(0x005B28D0, nullptr); LogStr(Data(s)); return lab::ret32(); }
uint32_t __fastcall MCStr(uint8_t* s, void*) { return lab::get32(s, 0); }
uint32_t __cdecl MAlloc(uint32_t n) { lab::rec(0x004DFA10, nullptr, n); return (uint32_t)(uintptr_t)Alloc(n); }
uint32_t __cdecl MFree(void* p) { lab::rec(0x004029D0, nullptr, p); return lab::ret32(); }
uint32_t __fastcall M422270(void* ecxv, void*) { lab::rec(0x00422270, ecxv); return (uint32_t)(uintptr_t)g_x; }
uint32_t __fastcall M424330(void* ecxv, void*, uint32_t id) { lab::rec(0x00424330, ecxv, id); return (uint32_t)(uintptr_t)g_y; }
uint32_t __fastcall MX34(void* self, void*, const char* name, uint32_t* out) { lab::rec(34, self, name); *out = lab::ret32(); return lab::ret32(); }
uint32_t __fastcall M154(void* self, void*, const char** pp) {
    lab::rec(154, self, (uint32_t)(uint8_t)**pp);
    ++*pp;
    const uint32_t r = lab::ret32();
    return g_unit ? 1u : r % 13;
}
int32_t g_width = 0;
uint32_t __fastcall M155(void* self, void*, const char* s, int32_t n) {
    lab::rec(155, self, s, n);
    const uint32_t r = lab::ret32();
    if (g_unit) return (uint32_t)(g_width + ((r & 3) == 0 ? 0 : 1 + (int32_t)((r >> 2) % 3)));   // == width (no back-off) or > width (back-off)
    return (uint32_t)(g_width - 20 + (int32_t)(r % 41));
}
uint32_t __fastcall M4BB7D0(void* self, void*, const char* s) {
    lab::rec(0x004BB7D0, self);
    if ((uintptr_t)s == 0x006A537C) lab::g_env.log.push_back(0x006A537C); else LogStr(s);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C0890, 715, ZLINEOBJ_vf153) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C0890;
    lab::CallMocks cm;
    cm.mock(0x005B2900, (void*)&MCtor0);
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005B3060, (void*)&MCStr);
    cm.mock(0x004BB7D0, (void*)&M4BB7D0);
    cm.mock(0x005B28D0, (void*)&MDtor);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005B2980, (void*)&MCtorStr);
    cm.mock(0x005B2C70, (void*)&MAppend);
    cm.mock(0x004029D0, (void*)&MFree);
    cm.sites({0x004C08DB, 0x004C08F2, 0x004C091F, 0x004C0947, 0x004C094F, 0x004C0965, 0x004C0A2E, 0x004C0A56, 0x004C0A6F, 0x004C0A83, 0x004C0A89, 0x004C0ABC,
              0x004C0AD5, 0x004C0AE9, 0x004C0B2D, 0x004C0B3D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vSelf, vX;
    vSelf.set(154, (void*)&M154);
    vSelf.set(155, (void*)&M155);
    vX.set(34, (void*)&MX34);
    alignas(16) uint8_t self[0x140];
    alignas(16) char text[0x120];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(text, sizeof text);
    sc.add(g_x, sizeof g_x);
    sc.add(g_y, sizeof g_y);
    sys.declare(sc);
    static const char pool[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,!?-";
    for (int it = 0; it < 4000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_x, sizeof g_x);
        lab::fill(c.rng, g_y, sizeof g_y);
        sys.fill(c.rng);
        lab::putp(self, 0, vSelf.slot);
        lab::putp(g_x, 0, vX.slot);
        memset(text, 0, sizeof text);
        const uint32_t sel = c.rng.u32();
        const uint32_t len = (sel & 7) == 0 ? 0 : c.rng.below(70);
        const uint32_t wordMax = (sel & 0x30) == 0 ? 60 : 8;
        uint32_t w = 0;
        for (uint32_t k = 0; k < len; ++k) {
            uint32_t r = c.rng.below(100);
            if (wordMax == 60 && r < 18) r = 50;                     // long-word texts: (almost) no blanks, so the back-off runs past 0x19 chars
            char ch;
            if (w >= wordMax || r < 12) ch = ' ';
            else if (r < 15) ch = '\t';
            else if (r < 18) ch = '\n';
            else if (r < 20) ch = '\r';
            else ch = pool[c.rng.below(sizeof pool - 1)];
            if (k < 3 && ((sel >> 8) & 3) == 0) ch = (k & 1) ? '\r' : '\n';
            w = (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') ? 0 : w + 1;
            text[k] = ch;
            if (ch == '\r' && k + 1 < len && c.rng.coin()) text[++k] = '\n';
        }
        lab::putp(self, 0x128, ((sel >> 12) & 15) == 0 ? nullptr : (void*)text);
        lab::put32(self, 0x12C, ((sel >> 16) & 15) == 0 ? 0u : 1u + c.rng.below(60));
        float scale = 0.5f + (float)c.rng.below(3000) / 1000.0f;
        g_unit = ((sel >> 24) & 3) == 0;
        if (g_unit) {
            // Boundary mode (1/4 of the cases): glyph width 1 and scale 1.0, so width = W exactly and the first line ends at n = W (text[0..W] has no NUL/CR/LF).
            // text[W-L+1..W] are non-blank and text[W-L] is a blank (' ' or '\t'), so the back-off loop (cmp ecx,0x19 / jle at 0x004C0A18, cmp ecx,0x19 / jg and
            // cmp ecx,ebp / jge at 0x004C0A1F) ends with k = L when L <= 0x19, k = 0x1A when L > 0x19, k = n when L >= n.
            //   wide:   W = 0x1C..0x3C, L = 0x16..0x1C  (k = 0x18 / 0x19 / 0x1A boundaries and the run that stops at the limit)
            //   narrow: W = 2..0x1B,    L = W-1..W+1   (k = n-1 / k = n: the `k < n` boundary; L = W+1 means no blank at all)
            int32_t W, L;
            if ((sel >> 26) & 1) { W = 0x1C + (int32_t)c.rng.below(0x21); L = 0x16 + (int32_t)c.rng.below(7); }
            else { W = 2 + (int32_t)c.rng.below(0x1A); L = W - 1 + (int32_t)c.rng.below(3); }
            memset(text, 0, sizeof text);
            for (int32_t k = 0; k <= W; ++k) text[k] = pool[c.rng.below(sizeof pool - 1)];
            if (L <= W) text[W - L] = c.rng.coin() ? ' ' : '\t';
            const uint32_t tail = c.rng.below(40);
            for (uint32_t k = 0; k < tail; ++k) {
                const uint32_t r = c.rng.below(100);
                text[W + 1 + k] = r < 15 ? ' ' : r < 20 ? '\n' : pool[c.rng.below(sizeof pool - 1)];
            }
            lab::putp(self, 0x128, text);
            lab::put32(self, 0x12C, (uint32_t)W);
            scale = 1.0f;
        }
        lab::putF(g_y, 0x94, scale);
        g_width = (int32_t)((float)(int32_t)lab::get32(self, 0x12C) * scale);
        lab::Both(c, sc, c.rng.u32(), [&] { g_apos = 0; return original(self); }, [&] { g_apos = 0; return h2::impl::ZLINEOBJ_vf153(self, nullptr); });
    }
}
