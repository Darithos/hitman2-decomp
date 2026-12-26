// Differential test: CSoundMenu_Init (0x005501C0) against the original code. The three direct callees are mocked (0x0054BD70 RET 8, 0x00550100 RET 4, 0x0054BEC0 RET 0; each logs ECX and its
// arguments; 0x0054BEC0 returns a random full EAX). Slot 48 of the child object at this+0x6E is a naked EAX pass-through mock (RET 4): half of the time it returns its ENTRY EAX unchanged
// (like a real target that returns without writing EAX: then EAX = the result of 0x0054BEC0, which the reimplementation only gets right when it preloads EAX like the original), sometimes
// only AL, sometimes a full random EAX. The full 32-bit EAX is compared, the log shows ECX, the argument 1 and the order of all four calls.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CSoundMenu_Init.cpp"

namespace {
uint32_t __cdecl H48(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(48u, self, a1);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M48() {              // __thiscall (one stack argument), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H48
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005501C0, 52, CSoundMenu_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005501C0;
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, uint32_t>::fn);
    cm.mock(0x00550100, (void*)&lab::MockU32<0x00550100, uint32_t>::fn);
    cm.mock(0x0054BEC0, (void*)&lab::MockU32<0x0054BEC0>::fn);
    cm.sites({0x005501CE, 0x005501D6, 0x005501DD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(48, (void*)&M48);
    alignas(16) uint8_t self[0x100], child[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        lab::putp(child, 0, vt.slot);
        lab::putp(self, 0x6E, child);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CSoundMenu_Init(self, nullptr, a1, a2); });
    }
}
