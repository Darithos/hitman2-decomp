// Differential test: CNewGameMenu_Init (0x0054DCE0, __thiscall, (a1, a2), RET 8) against the original code. Direct calls mocked: 0x0054BD70 (__thiscall, two stack arguments, RET 8) at 0x0054DCEE,
// 0x005C1430 x2 (__thiscall, ECX = a2, no stack argument, full EAX) at 0x0054DCF5 / 0x0054DD02, 0x0054BEC0 (__thiscall, plain RET) at 0x0054DD1C as a NAKED pass-through (logs ECX and entry EAX,
// returns entry EAX / only AL replaced / random); the list object's slot 48 (+0xC0, one stack argument) is a NAKED pass-through too (logs entry EAX = the second 0x005C1430 result). EAX (the
// 0x0054BEC0 result) compared in full; this+0x9C / +0xA0 are written.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CNewGameMenu_Init.cpp"

namespace {
uint32_t CNGM_Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl CNGM_H48(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(48, self, a, eaxIn);
    return CNGM_Partial(eaxIn);
}
uint32_t __cdecl CNGM_HBEC0(uint32_t eaxIn, void* self) {
    lab::rec(0x0054BEC0, self, eaxIn);
    return CNGM_Partial(eaxIn);
}
__declspec(naked) void CNGM_S48() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           call CNGM_H48
                                           add  esp, 12
                                           ret  4 } }
__declspec(naked) void CNGM_MBEC0() { __asm { push ecx
                                             push eax
                                             call CNGM_HBEC0
                                             add  esp, 8
                                             ret } }
alignas(16) uint8_t g_src[0x40];
} // namespace

LAB_TEST(0x0054DCE0, 70, CNewGameMenu_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0054DCE0;
    lab::MockVT vtList;
    vtList.set(48, (void*)&CNGM_S48);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t list[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(g_src, sizeof g_src);
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x0054BEC0, (void*)&CNGM_MBEC0);
    cm.sites({0x0054DCEE, 0x0054DCF5, 0x0054DD02, 0x0054DD1C});
    if (!cm.ok()) c.fail("call mock setup failed");
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, g_src, sizeof g_src);
        lab::putp(list, 0, vtList.slot);
        lab::putp(self, 0x6E, list);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, g_src); }, [&] { return h2::impl::CNewGameMenu_Init(self, nullptr, a1, g_src); });
    }
}
