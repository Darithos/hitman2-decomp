// Differential test: ZSlider_vf196 (0x004C34D0), RET 4: msg 0x102 -> this.vf210(-(float)this[0xB0]) then AL = 1; msg 0x103 -> this.vf210(this[0xB0]) then AL = 1; otherwise tail call (E9 site 0x004C3513)
// to 0x004BFBE0(this, msg). EAX is compared in all 32 bits.
//  * slot 210 of this (one stack arg = float bits, RET 4): NAKED EAX pass-through mock; logs this and the argument bits; returns its ENTRY EAX unchanged 1/3 of the time, only AL changed 1/3, a
//    full value otherwise. The original enters it with EAX = this's vtable pointer (msg 0x102) / the dword at +0xB0 (msg 0x103), so the full-EAX comparison fails unless the reimplementation preloads
//    exactly that EAX. (Real ZSlider_vf210 returns after FNSTSW AX, writing only AX, so this is the real behaviour.)
//  * 0x004BFBE0 (tail target, RET 4, starts with `mov eax,[esp+4]`): MockU32 with one argument.
// The float at +0xB0 is a special value (zeros, NaNs, signalling NaNs, infinities...): -x must reproduce FLD (quiets sNaN) + FCHS + FSTP bit for bit.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_vf196.cpp"

namespace {
uint32_t __cdecl M210_H(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(210, self, a[0]);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M210() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call M210_H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004C34D0, 72, ZSlider_vf196) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C34D0;
    lab::CallMocks cm;
    cm.mock(0x004BFBE0, (void*)&lab::MockU32<0x004BFBE0, uint32_t>::fn);
    cm.sites({0x004C3513});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(210, (void*)&M210);
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t msgs[] = {0x102u, 0x103u, 0x101u, 0x104u, 0x100u, 0u, 0x102u, 0x103u, 0xFFFFFFFFu, 0x10102u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::put32(self, 0xB0, lab::specialF32(c.rng));
        const uint32_t msg = c.rng.below(5) == 0 ? c.rng.u32() : msgs[c.rng.below(10)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg); }, [&] { return h2::impl::ZSlider_vf196(self, nullptr, msg); });
    }
}
