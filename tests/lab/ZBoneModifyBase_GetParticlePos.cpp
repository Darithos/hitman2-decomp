// Differential test: ZBoneModifyBase_GetParticlePos (0x00613980) against the original code (__thiscall, two stack arguments, RET 8): zero out[0..2], then if [this+0x264] != 0 call
// 0x00614CE0(sub, out, index) (__thiscall, RET 8, EAX at the call = out) and return AL = 1, else AL = 0. Only AL is written by the original, so the FULL EAX is compared: on the null path it is
// out & 0xFFFFFF00, on the call path (callee EAX & 0xFFFFFF00) | 1; the callee is mocked by a NAKED EAX pass-through that logs ECX, both arguments and its entry EAX and often returns that EAX
// unchanged (so a missing preload shows). The mock also scribbles the output vector, so the zeroing must come before the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoneModifyBase_GetParticlePos.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t ecx, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(0x00614CE0, (void*)ecx, a, b, eaxIn);
    const uint32_t junk = lab::ret32();
    memcpy((void*)a, &junk, 4);
    return Leak(eaxIn);
}
__declspec(naked) void M() {        // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]    // b
        push dword ptr [esp + 8]    // a
        push eax
        push ecx
        call H
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00613980, 45, ZBoneModifyBase_GetParticlePos) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00613980;
    lab::CallMocks cm;
    cm.mock(0x00614CE0, (void*)&M);
    cm.sites({0x0061399E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x280], sub[0x20], out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(out, sizeof out);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, out, sizeof out);
        if (c.rng.below(3) == 0) lab::put32(self, 0x264, 0);
        else lab::putp(self, 0x264, sub);
        void* const outp = out + c.rng.below(0x10);
        const uint32_t idx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, outp, idx); }, [&] { return h2::impl::ZBoneModifyBase_GetParticlePos(self, nullptr, outp, idx); });
    }
}
