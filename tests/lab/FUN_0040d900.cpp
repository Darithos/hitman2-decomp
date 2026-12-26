// Differential test: FUN_0040D900 (0x0040D900) against the original code. __thiscall, one stack argument (RET 4: the file name a1); EAX = 0 or the (possibly advanced) a1 pointer.
// Mocks: direct calls 0x005A0E90 (strrchr, cdecl 2 args; optionally clears [this+8] like a side effect to drive the second null test), 0x005A0ED0 (strchr, cdecl 2 args), 0x005B2020 (REGISTER
// convention: ECX = name, EDX = pattern, plain RET: both are logged), 0x00619070 (cdecl 2 args), 0x005B3060 (thiscall on sys+0x120, returns the base directory string pointer), 0x00619100 (cdecl 3 args);
// the iterator object [this+8] has slot 18 (+0x48, 1 arg) and slot 20 (+0x50, 1 arg): both write the whole 0xC-byte cursor, slot 20 logs the cursor's first dword at entry (proves the same
// pointer reaches both). a1 is built as prefix + backslash / other + rest so that the prefix strip, the backslash skip and the length guard are all driven.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040d900.cpp"

namespace {
alignas(16) uint8_t Tds_self[0x20], Tds_it[0x20], Tds_sys[0x140], Tds_a1[0x60], Tds_pre[0x20];
const char* Tds_prePtr = nullptr;                // what 0x005B3060 returns
bool Tds_clearIt = false;                        // 0x005A0E90 clears [this+8]
lab::MockVT Tds_vt;
uint32_t Tds_nonZero(uint32_t r, uint32_t oneIn) { return (r % oneIn) == 0 ? 0u : (r | 1u); }
uint32_t __cdecl Tds_M5a0e90(const char* s, int ch) {
    lab::rec(0x005A0E90u, nullptr, (uint32_t)(uintptr_t)s, (uint32_t)ch);
    if (Tds_clearIt) *reinterpret_cast<uint32_t*>(Tds_self + 8) = 0;
    return Tds_nonZero(lab::ret32(), 8);
}
uint32_t __cdecl Tds_M5a0ed0(const char* s, int ch) { lab::rec(0x005A0ED0u, nullptr, (uint32_t)(uintptr_t)s, (uint32_t)ch); return Tds_nonZero(lab::ret32(), 2); }
uint32_t __fastcall Tds_M5b2020(void* ecx, void* edx) { lab::rec(0x005B2020u, ecx, (uint32_t)(uintptr_t)edx); return Tds_nonZero(lab::ret32(), 5); }
uint32_t __cdecl Tds_M619070(uint32_t a, uint32_t b) { lab::rec(0x00619070u, nullptr, a, b); return Tds_nonZero(lab::ret32(), 5); }
uint32_t __fastcall Tds_M5b3060(void* ecx, void*) { lab::rec(0x005B3060u, ecx); return (uint32_t)(uintptr_t)Tds_prePtr; }
uint32_t __cdecl Tds_M619100(const char* a, const char* b, uint32_t n) { lab::rec(0x00619100u, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b, n); return Tds_nonZero(lab::ret32(), 2); }
uint32_t __fastcall Tds_V18(void* self, void*, uint32_t* p) {
    lab::rec(18u, self);
    p[0] = lab::ret32() % 4 == 0 ? 0u : lab::ret32() | 1u;
    p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall Tds_V20(void* self, void*, uint32_t* p) {
    lab::rec(20u, self, p[0]);
    p[0] = lab::ret32() % 3 == 0 ? 0u : lab::ret32() | 1u;
    p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0040D900, 251, FUN_0040d900) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0040D900;
    lab::CallMocks cm;
    cm.mock(0x005A0E90, (void*)&Tds_M5a0e90);
    cm.mock(0x005A0ED0, (void*)&Tds_M5a0ed0);
    cm.mock(0x005B2020, (void*)&Tds_M5b2020);
    cm.mock(0x00619070, (void*)&Tds_M619070);
    cm.mock(0x005B3060, (void*)&Tds_M5b3060);
    cm.mock(0x00619100, (void*)&Tds_M619100);
    cm.sites({0x0040D91B, 0x0040D963, 0x0040D973, 0x0040D97C, 0x0040D9AA, 0x0040D9D9});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tds_vt.set(18, (void*)&Tds_V18);
    Tds_vt.set(20, (void*)&Tds_V20);
    lab::Scene sc;
    sc.add(Tds_self, sizeof Tds_self);
    sc.add(Tds_it, sizeof Tds_it);
    sc.add(Tds_a1, sizeof Tds_a1);
    sc.add(Tds_pre, sizeof Tds_pre);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, Tds_self, sizeof Tds_self);
        lab::fill(c.rng, Tds_it, sizeof Tds_it);
        lab::fill(c.rng, Tds_sys, sizeof Tds_sys);
        lab::putp(Tds_it, 0, Tds_vt.slot);
        const bool noIt = c.rng.below(8) == 0;
        lab::putp(Tds_self, 8, noIt ? nullptr : (void*)Tds_it);
        Tds_clearIt = !noIt && c.rng.below(8) == 0;
        sc.globalPtr(0x006A8C64, Tds_sys, sizeof Tds_sys);
        // base directory string and the file name
        memset(Tds_pre, 0, sizeof Tds_pre);
        const uint32_t plen = c.rng.below(8) == 0 ? 0 : 1 + c.rng.below(5);
        for (uint32_t k = 0; k < plen; ++k) Tds_pre[k] = (uint8_t)('a' + c.rng.below(5));
        Tds_prePtr = c.rng.below(8) == 0 ? nullptr : (const char*)Tds_pre;
        memset(Tds_a1, 0, sizeof Tds_a1);
        const uint32_t mode = c.rng.below(5);
        uint32_t n = 0;
        if (mode <= 1 || mode == 3) { for (uint32_t k = 0; k < plen; ++k) Tds_a1[n++] = Tds_pre[k]; }       // starts with the prefix
        if (mode == 0) Tds_a1[n++] = '\\';                                                                    // prefix + backslash
        if (mode == 2) { const uint32_t cut = plen ? c.rng.below(plen) : 0; for (uint32_t k = 0; k < cut; ++k) Tds_a1[n++] = Tds_pre[k]; }   // shorter than the prefix
        const uint32_t rest = c.rng.below(12);
        for (uint32_t k = 0; k < rest; ++k) Tds_a1[n++] = (uint8_t)(c.rng.below(4) == 0 ? '.' : 'a' + c.rng.below(5));
        if (mode == 3 && n > 0) Tds_a1[c.rng.below(n)] = 'z';                                                  // near miss
        Tds_a1[n] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tds_self, (const char*)Tds_a1); }, [&] { return h2::impl::FUN_0040d900(Tds_self, nullptr, (const char*)Tds_a1); });
    }
}
