// Differential test: ZMoveOnSplineIf_addMethodDefinitions (0x0058E3D0). registerCallMethod 0x0058E390 is mocked at its 25 sites (__thiscall-shaped, RET 4: logs ECX and
// the method pointer; on a scripted call it clears list->0x0C, so early exits after every call, the first-test exit and the full run are driven).
// The base-class call 0x0058A680 (site 0x0058E600, thiscall RET 4) is a naked pass-through mock: it logs ECX, the list pointer and its ENTRY EAX and returns either that
// EAX (as the real one does when list->0x0C is 0) or a scripted value, so the preload thunk is checked. The caller's EAX on entry comes through lab::EaxThunk.
// EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/player/ZMoveOnSplineIf_addMethodDefinitions.cpp"

namespace {
uint8_t* g_ukc_e3d0_list = nullptr;
uint32_t g_ukc_e3d0_odds = 8;
uint32_t __fastcall ukc_e3d0_Register(void* self, void*, uint32_t fn) {
    lab::rec(0x0058E390, self, fn);
    const uint32_t r = lab::ret32();
    if ((r >> 8) % g_ukc_e3d0_odds == 0) g_ukc_e3d0_list[0x0C] = 0;
    return r;
}
uint32_t __fastcall ukc_e3d0_BaseImpl(void* ecx, uint32_t eaxIn, uint32_t list) {
    lab::rec(0x0058A680, ecx, eaxIn, list);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : r;
}
__declspec(naked) void ukc_e3d0_Base() {
    __asm {
        mov  edx, eax
        jmp  ukc_e3d0_BaseImpl
    }
}
} // namespace

LAB_TEST(0x0058E3D0, 570, ZMoveOnSplineIf_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0058E3D0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0058E390, (void*)&ukc_e3d0_Register);
    cm.mock(0x0058A680, (void*)&ukc_e3d0_Base);
    cm.sites({0x0058E3E8, 0x0058E3FF, 0x0058E416, 0x0058E42D, 0x0058E444, 0x0058E45B, 0x0058E472, 0x0058E489, 0x0058E4A0, 0x0058E4B7, 0x0058E4CE, 0x0058E4E5,
              0x0058E4FC, 0x0058E513, 0x0058E52A, 0x0058E541, 0x0058E558, 0x0058E56F, 0x0058E582, 0x0058E595, 0x0058E5A8, 0x0058E5BB, 0x0058E5CE, 0x0058E5E1,
              0x0058E5F4, 0x0058E600});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t list[0x20];
    g_ukc_e3d0_list = list;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        const uint32_t mode = c.rng.below(4);
        if (mode == 0) list[0x0C] = 0;
        else if (list[0x0C] == 0) list[0x0C] = 1;
        g_ukc_e3d0_odds = (mode == 1) ? 1000000u : (mode == 2 ? 4u : 25u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, list); },
                  [&] { return h2::impl::ZMoveOnSplineIf_addMethodDefinitions(self, k, list); });
    }
}
