// Differential test: ZBoidIf_addMethodDefinitions (0x00564310). registerCallMethod 0x005642D0 is mocked at its 31 sites (__thiscall-shaped, RET 4: logs ECX and
// the method pointer; on a scripted call it clears list->0x0C, so early exits after every call, the first-test exit and the full run are driven).
// The base-class call 0x0058A680 (site 0x005645CA, thiscall RET 4) is a naked pass-through mock: it logs ECX, the list pointer and its ENTRY EAX and returns either that
// EAX (as the real one does when list->0x0C is 0) or a scripted value, so the preload thunk is checked. The caller's EAX on entry comes through lab::EaxThunk.
// EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZBoidIf_addMethodDefinitions.cpp"

namespace {
uint8_t* g_uma_4310_list = nullptr;
uint32_t g_uma_4310_odds = 8;
uint32_t __fastcall uma_4310_Register(void* self, void*, uint32_t fn) {
    lab::rec(0x005642D0, self, fn);
    const uint32_t r = lab::ret32();
    if ((r >> 8) % g_uma_4310_odds == 0) g_uma_4310_list[0x0C] = 0;
    return r;
}
uint32_t __fastcall uma_4310_BaseImpl(void* ecx, uint32_t eaxIn, uint32_t list) {
    lab::rec(0x0058A680, ecx, eaxIn, list);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : r;
}
__declspec(naked) void uma_4310_Base() {
    __asm {
        mov  edx, eax
        jmp  uma_4310_BaseImpl
    }
}
} // namespace

LAB_TEST(0x00564310, 708, ZBoidIf_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00564310);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005642D0, (void*)&uma_4310_Register);
    cm.mock(0x0058A680, (void*)&uma_4310_Base);
    cm.sites({0x00564328, 0x0056433F, 0x00564356, 0x0056436D, 0x00564384, 0x0056439B, 0x005643B2, 0x005643C9, 0x005643E0, 0x005643F7, 0x0056440E,
              0x00564425, 0x0056443C, 0x00564453, 0x0056446A, 0x00564481, 0x00564498, 0x005644AF, 0x005644C6, 0x005644DD, 0x005644F4, 0x0056450B,
              0x00564522, 0x00564539, 0x0056454C, 0x0056455F, 0x00564572, 0x00564585, 0x00564598, 0x005645AB, 0x005645BE, 0x005645CA});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t list[0x20];
    g_uma_4310_list = list;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        const uint32_t mode = c.rng.below(4);
        if (mode == 0) list[0x0C] = 0;
        else if (list[0x0C] == 0) list[0x0C] = 1;
        g_uma_4310_odds = (mode == 1) ? 1000000u : (mode == 2 ? 4u : 30u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, list); },
                  [&] { return h2::impl::ZBoidIf_addMethodDefinitions(self, k, list); });
    }
}
