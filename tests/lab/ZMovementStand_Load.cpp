// Differential test: ZMovementStand_Load (0x004584C0, __thiscall, one stack argument, RET 4) against the original code. 0x00458160 (RET 4) is mocked; the three members at this+0xDC / +0x154 /
// +0x1CC have their vtable pointer in the first dword of each; the first two use slot 3 = MockU32 (one stack arg, RET 4), the third a NAKED pass-through slot 3 (logs ECX, the entry EAX = its
// vtable pointer and the argument; returns the entry EAX or a random value). EAX = (r & 0xFFFFFF00) | 1 compared in full; post-state of this.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMovementStand_Load.cpp"

namespace {
uint32_t __cdecl H3l(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(3003, self, eaxIn, a1);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M3l() {               // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H3l
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004584C0, 69, ZMovementStand_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004584C0;
    lab::CallMocks cm;
    cm.mock(0x00458160, (void*)&lab::MockU32<0x00458160, uint32_t>::fn);
    cm.sites({0x004584C9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    vtB.set(3, (void*)&M3l);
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMovementStand_Load(self, nullptr, stream); });
    }
}
