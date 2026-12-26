// Differential test: FUN_004180c0 (0x004180C0, __thiscall, no stack argument, plain RET; 133 bytes; x87) against the original. Run at FNLAB_PC 24 / 53 / 64.
// this = a 0x2000-byte block with a MockVT at dword 0: slot 56 +0xE0 (__thiscall, one argument, pops 1: frame evidence in the source header) logs ECX
// and the pointer's frame-relative use (the pointer itself differs between the two frames, so it is not logged) and writes all 12 bytes of the
// caller's local (R2): out[0] scripted (in 1 case of 4 chosen so that d = 0), out[1] / out[2] random; returns a random value (unused).
// g_pSysInterface (lab::SysIf): engine+0xB9C = 0 (running) or random non-zero (paused) half the time each. [this+0x195B] (unaligned dword) has its low
// byte 0xFF in 1 case of 4 (divisor 0: 0.0009765625/0 = +inf, and with d = 0 a NaN product).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_004180c0.cpp"

namespace {
typedef uint32_t(__thiscall* v418_Fn)(void*);
uint8_t* v418_self;
uint32_t v418_force;   // 1 = make d = 0 on the running path
uint32_t __fastcall v418_M56(void* self, void*, uint32_t* out) {
    lab::rec(56, self);
    uint32_t v = lab::ret32();
    if (v418_force) v = lab::get32(v418_self, 0x38) - lab::get32(v418_self, 0x44);
    out[0] = v;
    out[1] = lab::ret32();
    out[2] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004180C0, 133, FUN_004180c0) {
    lab::MockVT vt;
    vt.set(56, (void*)&v418_M56);
    alignas(16) static uint8_t self[0x2000];
    v418_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        sys.engine[0xB9C] = c.rng.below(2) ? 0 : (uint8_t)(1u + c.rng.below(255));
        if (c.rng.below(4) == 0) self[0x195B] = 0xFF;
        v418_force = c.rng.below(4) == 0 ? 1u : 0u;
        lab::Both(c, sc, c.rng.u32(), [&] { return ((v418_Fn)0x004180C0)(self); },
                  [&] { return h2::impl::FUN_004180c0(self, nullptr); });
    }
}
