// Differential test: ZSlider_vf208 (0x004C3550): ST0 = (double)(int)(this[0xA8]-this[0xA4]) * (float)this[0xB4] + (int)this[0xA4] + (float)[0x0063B628]; tail call (E9 site 0x004C3580) to __ftol (0x005A145C).
// EAX (all 32 bits) is the scripted result of the __ftol mock; ST0 at the jump is logged as a double, so the FILD/FMUL/FIADD/FADD sequence, its order and the live precision are compared bit for bit.
// 0x005A145C (__ftol: value in ST0, plain RET): NAKED stub that pops ST0, logs it as a double and returns a scripted EAX. Run at FNLAB_PC=24, 53 and 64.
// [0x0063B628] is a .rdata constant (real memory, no fixture needed). Both sides run the same asm sequence, so signalling NaNs (specialF32) are fine.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_vf208.cpp"

namespace {
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }

uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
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

LAB_TEST(0x004C3550, 53, ZSlider_vf208) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C3550;
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x004C3580});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t sp[] = {0u, 1u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 100u, 0xFFFFFF9Cu};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t m = c.rng.below(4);
        const uint32_t a4 = m == 0 ? sp[c.rng.below(7)] : (m == 1 ? c.rng.u32() : c.rng.below(2000) - 1000);
        const uint32_t a8 = c.rng.below(4) == 0 ? sp[c.rng.below(7)] : (m == 1 ? c.rng.u32() : c.rng.below(2000) - 1000);
        lab::put32(self, 0xA4, a4);
        lab::put32(self, 0xA8, a8);
        lab::put32(self, 0xB4, c.rng.below(3) == 0 ? lab::specialF32q(c.rng) : lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self); }, [&] { clearX87Flags(); return h2::impl::ZSlider_vf208(self, nullptr); });
    }
}
