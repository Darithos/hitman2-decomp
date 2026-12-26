// Differential test: ZInputActions_GetActionBase (0x00409060, RET 4, __thiscall) against the original. The lookup 0x005B44A0 (__thiscall, ECX = [this+0x1338], one stack argument, RET 4) is mocked by a
// NAKED EAX pass-through: its entry EAX (= the key) comes back unchanged / with only AL replaced / random, (the key is a pointer into that block or 0), or it returns a pointer to a result block (type dword 0 / 1 / other, base dword at +0xC
// zero or not) or 0. The full EAX is compared (the result reaches EAX at every RET) and so are the writes to [this+0x133C].
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZInputActions_GetActionBase.cpp"

namespace {
alignas(256) uint8_t g_gabRes[0x200];   // 256-aligned: a pass-through result with only AL replaced still points inside the block
uint32_t __cdecl GAB_MH(uint32_t eaxIn, void* ecxIn, uint32_t key) {
    lab::rec(0x005B44A0, ecxIn, key, eaxIn);
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return eaxIn ? ((eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu)) : 0u;   // a null key stays null (a replaced AL would be a wild pointer)
        case 2: return 0u;
        default: return (uint32_t)(uintptr_t)g_gabRes;
    }
}
__declspec(naked) void GAB_M5B44A0() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call GAB_MH
                                               add  esp, 12
                                               ret  4 } }
}

LAB_TEST(0x00409060, 86, ZInputActions_GetActionBase) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00409060;
    lab::CallMocks cm;
    cm.mock(0x005B44A0, (void*)&GAB_M5B44A0);
    cm.sites({0x0040906E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_gabRes, sizeof g_gabRes);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_gabRes, sizeof g_gabRes);
        const uint32_t kinds[4] = {0u, 1u, 2u, c.rng.u32()};
        lab::put32(g_gabRes, 0, kinds[c.rng.below(4)]);
        lab::put32(g_gabRes, 0xC, c.rng.coin() ? 0u : c.rng.u32());
        const uint32_t key = c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)g_gabRes + (c.rng.coin() ? 0u : (c.rng.u32() & 0xFFu));   // a pointer into the block (the pass-through mock may return it as the result)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::ZInputActions_GetActionBase(self, nullptr, key); });
    }
}
