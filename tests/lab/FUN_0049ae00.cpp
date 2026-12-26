// Differential test: FUN_0049ae00 (0x0049AE00), __thiscall, plain RET, EAX = the list object (empty list) or the last result of virtual 21 (all 32 bits compared). g_pSysInterface (0x006A8C64) is the
// lab::SysIf fixture; [sys.engine+0xAD8] = a list block `L` ([L+8] = first element, vtable slot 21 = NAKED pass-through mock that logs the entry EAX and the current element, stores the next element
// (pool or null) through its pointer argument and sometimes returns the entry EAX / only AL / random). Elements E[k] -> child C[k] (+0x54) -> class block T[k] (+0xC) with the dword at +0x23 equal
// to 0x200015 or random. 0x005BC450 (__thiscall, one stack argument, RET 4; site 0x0049AE49) is mocked. The filler `lea esp,[esp]` at 0x0049AE2C is executed by the original only.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049ae00.cpp"

namespace {
uint8_t g_E[4][0x80], g_C[4][0x40], g_T[4][0x40];
uint32_t __cdecl ssf9AE00_H(uint32_t eaxIn, void* self, uint32_t* pElem) {
    lab::rec(21, self, *pElem, eaxIn);
    const uint32_t r = lab::ret32();
    *pElem = (r % 3 == 0) ? 0u : (uint32_t)(uintptr_t)g_E[(r >> 4) & 3];
    switch ((r >> 8) % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void ssf9AE00_M21() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call ssf9AE00_H
                                               add  esp, 12
                                               ret  4 } }
} // namespace

LAB_TEST(0x0049AE00, 117, FUN_0049ae00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0049AE00;
    lab::CallMocks cm;
    cm.mock(0x005BC450, (void*)&lab::MockU32<0x005BC450, uint32_t>::fn);
    cm.sites({0x0049AE49});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT lvt;
    lvt.set(21, (void*)&ssf9AE00_M21);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t L[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    sc.add(L, sizeof L);
    for (int k = 0; k < 4; ++k) { sc.add(g_E[k], sizeof g_E[k]); sc.add(g_C[k], sizeof g_C[k]); sc.add(g_T[k], sizeof g_T[k]); }
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::fill(c.rng, L, sizeof L);
        lab::putp(L, 0, lvt.slot);
        lab::putp(sys.engine, 0xAD8, L);
        lab::putp(L, 8, c.rng.below(5) == 0 ? nullptr : (void*)g_E[c.rng.below(4)]);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, g_E[k], sizeof g_E[k]);
            lab::fill(c.rng, g_C[k], sizeof g_C[k]);
            lab::fill(c.rng, g_T[k], sizeof g_T[k]);
            lab::putp(g_E[k], 0x54, c.rng.below(4) == 0 ? nullptr : (void*)g_C[k]);
            lab::putp(g_C[k], 0xC, g_T[k]);
            if (c.rng.below(2) == 0) lab::put32(g_T[k], 0x23, 0x200015u);
        }
        void* const flagOwner = self;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(flagOwner); }, [&] { return h2::impl::FUN_0049ae00(flagOwner, nullptr); });
    }
}
