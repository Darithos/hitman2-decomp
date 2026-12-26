// Differential test: FUN_00421670 (0x00421670) against the original code (__thiscall, one argument, RET 4). Calls:
//   this.vf1 (call [vt+4]; the real target 0x005B34F0 is `lea eax,[ecx+4]; ret`, NO stack argument: mock of arity 0 although the original pushes the argument first)
//   0x005B3060 (direct, __thiscall, no argument, `mov eax,[ecx]; ret`): mock logs ECX, returns a random full EAX (the value the original keeps in EAX for the next call)
//   0x00421C80 (direct, __thiscall, RET 12 = three stack arguments (0, r, a1)): NAKED EAX pass-through mock (the real callee writes only AL: `xor al,al`), logs ECX, the three arguments and
//   the entry EAX; returns it unchanged / with AL replaced / random. The full EAX is compared; ECX = [this+0x104] is a random value (the mock never dereferences it).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00421670.cpp"

namespace {
uint32_t __cdecl H1C80(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(0x00421C80, ecxv, a[0], a[1], a[2], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M1C80() { __asm { lea  edx, [esp + 4]
                                         push edx
                                         push eax
                                         push ecx
                                         call H1C80
                                         add  esp, 12
                                         ret  12 } }
}

LAB_TEST(0x00421670, 38, FUN_00421670) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00421670;
    lab::MockVT vt;
    vt.set(1, (void*)&lab::MockU32<1>::fn);                                 // 0x005B34F0: no stack argument
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x00421C80, (void*)&M1C80);
    cm.sites({0x0042167F, 0x0042168D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00421670(self, nullptr, a1); });
    }
}
