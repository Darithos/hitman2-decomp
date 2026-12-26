// Differential test: FUN_00460970 (0x00460970, RET 4, x87) against the original code: __thiscall(this, float x); *(int*)this = ftol(x * [0x0063BC20]); returns this.
//   __ftol 0x005A145C (site 0x0046097D): NAKED mock, pops ST0 as a double, logs its exact bits (the FLD/FMUL chain at the live precision), returns a scripted EAX k.
//   x: random floats, +-0, NaN / inf / denormal patterns (quiet only), values that make x * const large. The dword at [this] is random before the call: it must be overwritten with k (compared via the
//   post-state), EAX = this is compared in full. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00460970.cpp"

namespace {
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145Cu, nullptr, lo, hi);
    return lab::ret32();
}
__declspec(naked) void Mftol() {
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x00460970, 26, FUN_00460970) {
    typedef void*(__thiscall * Fn)(void*, float);
    const Fn original = (Fn)0x00460970;
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x0046097D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t xb;
        if (i % 4 == 0) xb = lab::specialF32q(c.rng);
        else { const float f = c.rng.f(-5000.0f, 5000.0f); memcpy(&xb, &f, 4); }
        float x;
        memcpy(&x, &xb, 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, x); }, [&] { return h2::impl::FUN_00460970(self, nullptr, x); });
    }
}
