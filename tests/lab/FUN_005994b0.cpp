// Differential test: FUN_005994b0 (0x005994B0) against the original code. __thiscall, no stack argument, plain RET; EAX compared in full (it mixes the `this` pointer bits with the record's
// fields). Slot 75 of the system interface object's vtable (2 stack arguments, RET 8) is a NAKED mock that logs ECX, both arguments and the entry EAX and returns: the entry EAX unchanged,
// only AL replaced, or the scripted `now` (boundary-tested against the record: now - o[0] == / > / < o[4]). Paths: o null, o+0x10 == 0, fire / no fire. Global: g_pSysInterface fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005994b0.cpp"

namespace {
uint32_t g_srh_now = 0;
uint32_t __cdecl srh_94b0_H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(75, self, a, b, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return g_srh_now;
    }
}
__declspec(naked) void srh_94b0_M75() { __asm { push dword ptr [esp + 8]
                                                push dword ptr [esp + 8]
                                                push ecx
                                                push eax
                                                call srh_94b0_H
                                                add  esp, 16
                                                ret  8 } }
} // namespace

LAB_TEST(0x005994B0, 93, FUN_005994b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005994B0;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t rec[0x40];
    lab::SysIf sys;
    sys.vt.set(75, (void*)&srh_94b0_M75);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        sys.fill(c.rng);
        sys.vt.set(75, (void*)&srh_94b0_M75);
        lab::putp(self, 0x44, rec);
        const unsigned k = c.rng.below(10);
        if (k == 0) lab::put32(self, 0x44, 0);                       // null record
        else if (k == 1) rec[0x10] = 0;                              // flag byte clear
        else rec[0x10] = static_cast<uint8_t>(1 | c.rng.u32());
        g_srh_now = c.rng.u32();
        const uint32_t thr = c.rng.coin() ? c.rng.below(100) : c.rng.u32();
        lab::put32(rec, 4, thr);
        const uint32_t d = (g_srh_now - thr);                        // now - o[0] == thr when o[0] = d: equal case; d+1 / d-1 around it
        const unsigned m = c.rng.below(4);
        if (m == 0) lab::put32(rec, 0, d);
        else if (m == 1) lab::put32(rec, 0, d + 1);
        else if (m == 2) lab::put32(rec, 0, d - 1);
        if (c.rng.below(3) == 0) lab::put32(rec, 0xC, c.rng.below(4)), lab::put32(rec, 8, c.rng.below(4));    // small values: a < b, a == b, a > b
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005994b0(self, nullptr); });
    }
}
