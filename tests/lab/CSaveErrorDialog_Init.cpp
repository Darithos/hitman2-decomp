// Differential test: CSaveErrorDialog_Init (0x00558520, __thiscall, two stack arguments, RET 8) against the original code. No globals. Direct calls mocked: 0x0054BD70 (__thiscall, RET 8, two
// arguments logged) at 0x0055852E, 0x005C1330 (__thiscall, plain RET; ECX = a2 is logged; result scripted: zero or non-zero, 50% each) at 0x00558542 and 0x00558554, 0x0054BEC0 (__thiscall, plain RET)
// at 0x00558566 as a NAKED pass-through (logs ECX; returns its entry EAX = the second 0x005C1330 result / only AL replaced / random) so the EAX preload is checked in full. Slot 48 (vtable offset
// 0xC0) of the object at this[0x6E] is a mock with one stack argument. The two flag bytes at this+0x9F / +0xA0 and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CSaveErrorDialog_Init.cpp"

namespace {
uint32_t __fastcall MSE_5C1330(void* ecx, void*) {
    lab::rec(0x005C1330, ecx);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? 0u : (r | 2u);
}
uint32_t __cdecl HSE_54BEC0(uint32_t eaxIn, void* ecx) {
    lab::rec(0x0054BEC0, ecx);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MSE_54BEC0() { __asm { push ecx
                                             push eax
                                             call HSE_54BEC0
                                             add  esp, 8
                                             ret } }
} // namespace

LAB_TEST(0x00558520, 80, CSaveErrorDialog_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00558520;
    lab::MockVT vt;
    vt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t sub[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, uint32_t>::fn);
    cm.mock(0x005C1330, (void*)&MSE_5C1330);
    cm.mock(0x0054BEC0, (void*)&MSE_54BEC0);
    cm.sites({0x0055852E, 0x00558542, 0x00558554, 0x00558566});
    if (!cm.ok()) c.fail("call mock setup failed");
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::putp(sub, 0, vt.slot);
        lab::putp(self, 0x6E, sub);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::CSaveErrorDialog_Init(self, nullptr, a, b); });
    }
}
