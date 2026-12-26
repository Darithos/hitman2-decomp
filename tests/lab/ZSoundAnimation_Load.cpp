// Differential test: ZSoundAnimation_Load (0x004A7410). __thiscall, one stack argument (the stream), RET 4. Calls operator>>(word) 0x0042BDA0 (site 0x004A7427), operator>>(dword) 0x0042BDE0 three times
// (sites 0x004A7432, 0x004A743D, 0x004A744B; ECX = stream, one stack argument, RET 4), virtual slot 9 of its own vtable (vtable 0x0064D688; no argument, result in EAX) and 0x004A7210 (ECX = this, one
// stack argument, RET 4; site 0x004A745A). The 0x004A7210 mock is a NAKED pass-through (the real function writes only AL at its end): it returns its entry EAX / entry EAX with AL replaced / random,
// so a missing EAX preload in the reimplementation fails. EAX = (result & ~0xFF) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSoundAnimation_Load.cpp"

namespace {
uint32_t __cdecl snc_sal_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(0x004A7210, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void snc_sal_M() { __asm { push dword ptr [esp + 4]
                                             push ecx
                                             push eax
                                             call snc_sal_H
                                             add  esp, 12
                                             ret  4 } }
} // namespace

LAB_TEST(0x004A7410, 86, ZSoundAnimation_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A7410;
    lab::CallMocks cm;
    cm.mock(0x0042BDA0, (void*)&lab::MockU32<0x0042BDA0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x004A7210, (void*)&snc_sal_M);
    cm.sites({0x004A7427, 0x004A7432, 0x004A743D, 0x004A744B, 0x004A745A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);                  // vtable 0x0064D688 slot 9 (+0x24): no stack argument
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, stream); },
                  [&] { return h2::impl::ZSoundAnimation_Load(self, nullptr, stream); });
    }
}
