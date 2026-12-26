// Differential test: ZActionSwapItems_CallBack (0x00485710, __thiscall, no stack argument, plain RET) against the original code. Slot 171 of the object at [this+8] is MockU32 with two stack args
// (RET 8). The direct callee 0x0046FF80 (__thiscall, 6 stack dwords, RET 0x18) is a NAKED pass-through mock that logs ECX, the entry EAX (= 0) and all six dwords and returns the entry EAX or a
// random value. EAX = r & 0xFFFFFF00 compared in full; post-state of all blocks.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionSwapItems_CallBack.cpp"

namespace {
uint32_t __cdecl H46FF80(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(0x0046FF80, self, eaxIn, a[0], a[1], a[2], a[3], a[4], a[5]);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M46FF80() {               // __thiscall, 6 stack dwords, RET 0x18
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H46FF80
        add  esp, 12
        ret  0x18
    }
}
} // namespace

LAB_TEST(0x00485710, 71, ZActionSwapItems_CallBack) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00485710;
    lab::CallMocks cm;
    cm.mock(0x0046FF80, (void*)&M46FF80);
    cm.sites({0x0048574C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA;
    vtA.set(171, (void*)&lab::MockU32<171, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40], actor[0x20], member[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(actor, sizeof actor);
    sc.add(member, sizeof member);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, actor, sizeof actor);
        lab::fill(c.rng, member, sizeof member);
        lab::putp(self, 0x8, actor);
        lab::putp(self, 0x10, member);
        lab::putp(actor, 0, vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionSwapItems_CallBack(self, nullptr); });
    }
}
