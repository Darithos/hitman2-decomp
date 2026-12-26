// Differential test: ZPianoWirePart_vf082 (0x00504FA0): this.vf62(0x10,0); this.vf62(0x20,0); `mov ecx,esi; pop esi; jmp 0x00455290` (tail call, E9 site 0x00504FC0).
//   slot 62 of this: MockU32 (2 stack args, random full EAX result); the second call's result is the EAX at the jump.
//   0x00455290  __thiscall (ECX = this), no stack args, plain RET: NAKED pass-through mock that returns its ENTRY EAX unchanged 1/3 of the time, only AL changed 1/3, a full value otherwise
//   (like the real callee, which returns with a bare `ret` when its flag is clear). The original calls it with EAX = the result of the second vf62 call, so the full-EAX comparison fails
//   unless the reimplementation preloads that EAX (naked thunk).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZPianoWirePart_vf082.cpp"

namespace {
uint32_t __cdecl H455290(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00455290, ecxv);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M455290() {          // __thiscall, no stack args, RET 0
    __asm {
        push eax
        push ecx
        call H455290
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00504FA0, 37, ZPianoWirePart_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00504FA0;
    lab::CallMocks cm;
    cm.mock(0x00455290, (void*)&M455290);
    cm.sites({0x00504FC0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(62, (void*)&lab::MockU32<62, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPianoWirePart_vf082(self, nullptr); });
    }
}
