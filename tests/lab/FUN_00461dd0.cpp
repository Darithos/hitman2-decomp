// Differential test: FUN_00461dd0 (0x00461DD0) against the original code. __thiscall, one stack arg i (RET 4).
// this (0x700 bytes): 20-byte records at +0x1B3 (state 0 / 1 / other), current index [+0x6B3] (0..7), words [+0x64] (< 0x8000) / [+0x66] (>= 0x8000, so the vf71 mock knows
// which local struct it got), vtable slot 71 (3 args; naked: logs ECX, the two values, the struct dwords the original defines (2 on the state-0 path, 7 on the state-1 path) and
// its entry EAX; returns entry EAX / AL only / a new value). GeomRefToPtr 0x00424330 (thiscall RET 4, logs ECX = the engine object) returns a mock object whose slot 34 (1 arg)
// fills 12 bytes of the local and logs. g_pSysInterface: sysif.h fixture. The `r.ref == current.b` early return is driven. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00461dd0.cpp"

namespace {
alignas(16) uint8_t T1DD0_self[0x700], T1DD0_obj[0x20];
uint32_t __cdecl T1DD0_H71(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, const uint32_t* d) {
    if (b & 0x8000u) lab::rec(71, ecxIn, a, b, d[0], d[1], d[2], d[3], d[4], d[5], d[6], eaxIn);
    else lab::rec(71, ecxIn, a, b, d[0], d[1], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T1DD0_S71() { __asm { push dword ptr [esp + 12]
                                            push dword ptr [esp + 12]
                                            push dword ptr [esp + 12]
                                            push ecx
                                            push eax
                                            call T1DD0_H71
                                            add  esp, 20
                                            ret  12 } }
uint32_t __fastcall T1DD0_S34(void* self, void*, uint32_t* p) {
    lab::rec(34, self);
    for (int k = 0; k < 3; ++k) p[k] = lab::ret32();
    return lab::ret32();
}
void* __fastcall T1DD0_Geom(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330u, self, ref);
    lab::ret32();
    return T1DD0_obj;
}
} // namespace

LAB_TEST(0x00461DD0, 322, FUN_00461dd0) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x00461DD0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&T1DD0_Geom);
    cm.sites({0x00461E12, 0x00461E87, 0x00461ED6});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT vt, ovt;
    vt.set(71, (void*)&T1DD0_S71);
    ovt.set(34, (void*)&T1DD0_S34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(T1DD0_self, sizeof T1DD0_self);
    sc.add(T1DD0_obj, sizeof T1DD0_obj);
    sys.declare(sc);
    for (int it = 0; it < 6000; ++it) {
        lab::fill(c.rng, T1DD0_self, sizeof T1DD0_self);
        lab::fill(c.rng, T1DD0_obj, sizeof T1DD0_obj);
        sys.fill(c.rng);
        lab::putp(T1DD0_self, 0, vt.slot);
        lab::putp(T1DD0_obj, 0, ovt.slot);
        const int32_t i = (int32_t)c.rng.below(8);
        const uint32_t k = c.rng.below(8);
        lab::put32(T1DD0_self, 0x6b3, k);
        const uint32_t w64 = c.rng.below(0x8000), w66 = 0x8000u + c.rng.below(0x8000);
        memcpy(T1DD0_self + 0x64, &w64, 2);
        memcpy(T1DD0_self + 0x66, &w66, 2);
        const uint32_t m = c.rng.below(5);
        uint8_t* const r = T1DD0_self + 0x1b3 + 20 * i;
        lab::put32(r, 0, m < 2 ? 0u : (m < 4 ? 1u : c.rng.u32()));
        if (c.rng.below(3) == 0) { uint32_t ref; memcpy(&ref, r + 4, 4); lab::put32(T1DD0_self + 0x1b3 + 20 * k, 0xc, ref); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(T1DD0_self, i); }, [&] { return h2::impl::FUN_00461dd0(T1DD0_self, nullptr, i); });
    }
}
