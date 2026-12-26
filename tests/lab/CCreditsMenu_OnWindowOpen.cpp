// Differential test: CCreditsMenu_OnWindowOpen (0x00550DB0, __thiscall, two stack arguments, RET 8; two list walks) against the original code.
// The list L = this[+0x6E] holds a chain of 0..4 geom blocks (L+8 = first); L slot 21 (RET 4) logs the iterator value it is handed (the current geom index) and writes the next
// geom or 0 (rule (z): the loop ends through the mock). 0x005BDED0 (__fastcall mock, logs ECX, no stack argument) returns "ScrollText" or another name by a byte of the geom
// (0x00619070 strcmp runs FOR REAL); 0x005BDB40 (RET 4, logs ECX + the type id) returns a random AL. Each geom's +0x54 is the block S (slots 149 / 48 / 0 ... all logged with
// every popped dword; slot 217 is a naked EAX pass-through whose result is stored into this+0x9C); F = [[sys+0x98]+0xAE0] slot 0 (RET 8). 0x0054C220 (RET 8) is a naked EAX
// pass-through (entered with EAX = a2 in the original): entry EAX / AL replaced / random; the full EAX is compared. Fields driven: byte this+0xA4 (0 / non-zero).
// Global: g_pSysInterface (lab::SysIf; +0x28 copied into this+0xA0, +0x98 the engine object).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/CCreditsMenu_OnWindowOpen.cpp"

namespace {
uint8_t* g_geo_550db0[4] = {};
int g_n_550db0 = 0;
uint32_t g_eax217_550db0 = 0;
uint32_t g_eaxb_550db0 = 0;
const char k_scroll_550db0[] = "ScrollText";
const char k_other_550db0[] = "ScrollTexts";
int Idx_550db0(const void* p) {
    for (int k = 0; k < g_n_550db0; ++k) if (g_geo_550db0[k] == p) return k;
    return -1;
}
uint32_t __fastcall M21_550db0(void* self, void*, void** it) {
    const int k = Idx_550db0(*it);
    lab::rec(21, self, (uint32_t)k);
    *it = (k >= 0 && k + 1 < g_n_550db0) ? g_geo_550db0[k + 1] : nullptr;
    return lab::ret32();
}
uint32_t __fastcall Mded0_550db0(void* self, void*) {
    lab::rec(0x005BDED0u, nullptr, (uint32_t)Idx_550db0(self));
    return (uint32_t)(uintptr_t)((static_cast<uint8_t*>(self)[0x10] & 1) ? k_scroll_550db0 : k_other_550db0);
}
uint32_t __fastcall Mdb40_550db0(void* self, void*, uint32_t a) { lab::rec(0x005BDB40u, nullptr, (uint32_t)Idx_550db0(self), a); return lab::ret32(); }
uint32_t __fastcall M0_550db0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x100, self, a, b); return lab::ret32(); }
uint32_t __fastcall M149_550db0(void* self, void*, uint32_t a) { lab::rec(149, self, a); return lab::ret32(); }
uint32_t __fastcall M48_550db0(void* self, void*, uint32_t a) { lab::rec(48, self, a); return lab::ret32(); }
uint32_t __fastcall M212_550db0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(212, self, a, b); return lab::ret32(); }
uint32_t __fastcall M218_550db0(void* self, void*, uint32_t a) { lab::rec(218, self, a); return lab::ret32(); }
uint32_t Pick_550db0(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
void __cdecl H217_550db0(void* ecxIn, uint32_t eaxIn) { lab::rec(217, ecxIn, eaxIn); g_eax217_550db0 = Pick_550db0(eaxIn); }
__declspec(naked) void M217_550db0() {   // thiscall, no stack argument
    __asm {
        push eax
        push ecx
        call H217_550db0
        add  esp, 8
        mov  eax, dword ptr [g_eax217_550db0]
        ret
    }
}
void __cdecl Hb_550db0(void* ecxIn, uint32_t eaxIn, uint32_t a1, uint32_t a2) { lab::rec(0x0054C220u, ecxIn, a1, a2, eaxIn); g_eaxb_550db0 = Pick_550db0(eaxIn); }
__declspec(naked) void Mb_550db0() {   // thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call Hb_550db0
        add  esp, 16
        mov  eax, dword ptr [g_eaxb_550db0]
        ret  8
    }
}
} // namespace

LAB_TEST(0x00550DB0, 351, CCreditsMenu_OnWindowOpen) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00550DB0;
    lab::CallMocks cm;
    cm.mock(0x005BDED0, (void*)&Mded0_550db0);
    cm.mock(0x005BDB40, (void*)&Mdb40_550db0);
    cm.mock(0x0054C220, (void*)&Mb_550db0);
    cm.sites({0x00550DE6, 0x00550E58, 0x00550F01});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t l[0x20];
    alignas(16) uint8_t geo[4][0x60];
    alignas(16) uint8_t s[0x20];
    alignas(16) uint8_t f[0x20];
    for (int k = 0; k < 4; ++k) g_geo_550db0[k] = geo[k];
    lab::MockVT lvt, svt, fvt;
    lvt.set(21, (void*)&M21_550db0);
    svt.set(149, (void*)&M149_550db0);
    svt.set(48, (void*)&M48_550db0);
    svt.set(212, (void*)&M212_550db0);
    svt.set(218, (void*)&M218_550db0);
    svt.set(217, (void*)&M217_550db0);
    fvt.set(0, (void*)&M0_550db0);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(l, sizeof l);
    sc.add(geo, sizeof geo);
    sc.add(s, sizeof s);
    sc.add(f, sizeof f);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, l, sizeof l);
        lab::fill(c.rng, geo, sizeof geo);
        lab::fill(c.rng, s, sizeof s);
        lab::fill(c.rng, f, sizeof f);
        sys.fill(c.rng);
        g_n_550db0 = (int)c.rng.below(5);
        lab::putp(self, 0x6E, l);
        lab::putp(l, 0, lvt.slot);
        lab::putp(l, 8, g_n_550db0 ? (void*)geo[0] : nullptr);
        for (int k = 0; k < 4; ++k) lab::putp(geo[k], 0x54, s);
        lab::putp(s, 0, svt.slot);
        lab::putp(f, 0, fvt.slot);
        lab::putp(sys.engine, 0xAE0, f);
        self[0xA4] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CCreditsMenu_OnWindowOpen(self, nullptr, a1, a2); });
    }
}
