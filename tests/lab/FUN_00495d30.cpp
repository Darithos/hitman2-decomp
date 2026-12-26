// Differential test: FUN_00495d30 (0x00495D30, __thiscall, plain RET, x87 compare whose status word reaches EAX) against the original code. Global fixture g_pSysInterface (+0x38 = a time
// value, +0x189C = a mock object whose vtable slot 51 (call [eax+0xCC], 1 stack arg) is a NAKED pass-through returning its entry EAX (= the vtable pointer) / only AL replaced / zero / random).
// The two runtime helpers 0x005A2380 / 0x005A2350 (64-bit multiply, arithmetic shift) are NOT mocked: they are pure and run for real in the original. The test builds this+0x82 so that the
// compare gives less, equal, greater and (through a NaN-free input) every C0/C3 combination: d = k*1024 gives ST1 = 25*k exactly. fnclex runs (from a non-lambda helper) before both calls so
// stale x87 exception flags cannot differ. Run at FNLAB_PC=24 / 53 / 64.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00495d30.cpp"

namespace {
__declspec(noinline) void f5d30_clearFpu() { __asm { fnclex } }
uint32_t __cdecl f5d30_H(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(51, self, a, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void f5d30_M51() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call f5d30_H
                                            add  esp, 12
                                            ret  4 } }
} // namespace

LAB_TEST(0x00495D30, 93, FUN_00495d30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00495D30;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(51, (void*)&f5d30_M51);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(sys.blk, 0x189C, obj);
        const uint32_t b = lab::get32(self, 0x7A);
        const int32_t k = static_cast<int32_t>(c.rng.below(2001)) - 1000;
        switch (c.rng.below(5)) {
            case 0: lab::put32(sys.blk, 0x38, b + static_cast<uint32_t>(k) * 1024u); lab::put32(self, 0x82, static_cast<uint32_t>(k * 25)); break;            // equal (C3)
            case 1: lab::put32(sys.blk, 0x38, b + static_cast<uint32_t>(k) * 1024u); lab::put32(self, 0x82, static_cast<uint32_t>(k * 25 + 1)); break;        // ST0 > ST1
            case 2: lab::put32(sys.blk, 0x38, b + static_cast<uint32_t>(k) * 1024u); lab::put32(self, 0x82, static_cast<uint32_t>(k * 25 - 1)); break;        // ST0 < ST1
            case 3: lab::put32(sys.blk, 0x38, b + static_cast<uint32_t>(k)); break;                                                                            // small d, random this+0x82
            default: break;                                                                                                                                  // fully random
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { f5d30_clearFpu(); return original(self); },
                  [&] { f5d30_clearFpu(); return h2::impl::FUN_00495d30(self, nullptr); });
    }
}
