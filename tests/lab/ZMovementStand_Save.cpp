// Differential test: ZMovementStand_Save (0x00458470, __thiscall, one stack argument, RET 4) against the original code. 0x00458140 (RET 4) is mocked; the three members at this+0xDC / +0x154 /
// +0x1CC have their vtable pointer in the first dword of each; the first two use slot 2 = MockU32 (one stack arg, RET 4), the third a NAKED pass-through slot 2 (logs ECX, the entry EAX = its
// vtable pointer and the argument; returns the entry EAX or a random value). EAX = (r & 0xFFFFFF00) | 1 compared in full; post-state of this.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMovementStand_Save.cpp"

namespace {
uint32_t __cdecl H2s(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(2002, self, eaxIn, a1);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M2s() {               // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H2s
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00458470, 69, ZMovementStand_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00458470;
    lab::CallMocks cm;
    cm.mock(0x00458140, (void*)&lab::MockU32<0x00458140, uint32_t>::fn);
    cm.sites({0x00458479});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(2, (void*)&lab::MockU32<2, uint32_t>::fn);
    vtB.set(2, (void*)&M2s);
    alignas(16) uint8_t self[0x210], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0xDC, vtA.slot);
        lab::putp(self, 0x154, vtA.slot);
        lab::putp(self, 0x1CC, vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMovementStand_Save(self, nullptr, stream); });
    }
}
