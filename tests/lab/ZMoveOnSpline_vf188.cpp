// Differential test: ZMoveOnSpline_vf188 (0x00593180) against the original code. Global fixture: g_pSysInterface (sysif.h) for the float at +0x40. The virtual callee
// (slot 0x1FC = index 127 of the receiver's vtable) is a naked mock that logs (this, argument 1) and returns either a random full EAX or the EAX it was entered with.
// The cases: this->+0x16B null (EAX = entry EAX), the compare not "less" (EAX = (sysif & 0xFFFF0000) | status), and "less" (the call). The original's EAX
// is compared in full (entry EAX via lab::EaxThunk). The FPU flags are cleared before each run so the status word is the same in both runs.
#include "lab.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/player/ZMoveOnSpline_vf188.cpp"

namespace {
uint32_t Vt1FC(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x1FC, self, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                       // EAX untouched by the callee
    return lab::ret32();                           // full EAX
}
uint32_t __cdecl H1FC(void* self, uint32_t eaxIn, uint32_t a1) { return Vt1FC(self, eaxIn, a1); }
__declspec(naked) void M1FC() {                    // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1FC
        add  esp, 12
        ret  4
    }
}
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }     // inline asm is not allowed inside a lambda
} // namespace

LAB_TEST(0x00593180, 82, ZMoveOnSpline_vf188) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00593180);
    const Fn original = th.as<Fn>();
    lab::MockVT ovt;
    ovt.set(0x1FC / 4, (void*)&M1FC);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t O[0x80];                   // the object at this->+0x16B
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(O, sizeof O);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, O, sizeof O);
        sys.fill(c.rng);
        lab::putp(O, 0, ovt.slot);
        if (c.rng.below(6) == 0) lab::putp(self, 0x16B, nullptr);       // the null-object path
        else lab::putp(self, 0x16B, O);
        // the compare self+0x173 - sysif+0x40 against 0.0: small random values (about half "less") and special bit patterns (NaN, zero, inf) now and then
        if (c.rng.below(5) == 0) {
            lab::put32(self, 0x173, lab::specialF32(c.rng));
            lab::put32(sys.blk, 0x40, lab::specialF32(c.rng));
        } else {
            lab::putF(self, 0x173, c.rng.f(-10.0f, 10.0f));
            lab::putF(sys.blk, 0x40, c.rng.f(-10.0f, 10.0f));
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self); },
                  [&] { clearX87Flags(); return h2::impl::ZMoveOnSpline_vf188(self, k); });
    }
}
