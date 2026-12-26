// Differential test: ZActorIf_addMethodDefinitions (0x00584DB0). registerCallMethod 0x00584D70 is mocked at its 37 sites (__thiscall-shaped, RET 4: logs ECX and
// the method pointer; on a scripted call it clears list->0x0C, so early exits after calls, the first-test exit and the full run are driven).
// The base-class call 0x00588C70 (site 0x005850F4, thiscall RET 4) is a naked pass-through mock: it logs ECX, the list pointer and its ENTRY EAX and returns either that
// EAX or a scripted value, so the preload thunk is checked. The caller's EAX on entry comes through lab::EaxThunk.
// EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/player/ZActorIf_addMethodDefinitions.cpp"

namespace {
uint8_t* g_uoc_4db0_list = nullptr;
uint32_t g_uoc_4db0_odds = 8;
uint32_t __fastcall uoc_4db0_Register(void* self, void*, uint32_t fn) {
    lab::rec(0x00584D70, self, fn);
    const uint32_t r = lab::ret32();
    if ((r >> 8) % g_uoc_4db0_odds == 0) g_uoc_4db0_list[0x0C] = 0;
    return r;
}
uint32_t __fastcall uoc_4db0_BaseImpl(void* ecx, uint32_t eaxIn, uint32_t list) {
    lab::rec(0x00588C70, ecx, eaxIn, list);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : r;
}
__declspec(naked) void uoc_4db0_Base() {
    __asm {
        mov  edx, eax
        jmp  uoc_4db0_BaseImpl
    }
}
} // namespace

LAB_TEST(0x00584DB0, 846, ZActorIf_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00584DB0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00584D70, (void*)&uoc_4db0_Register);
    cm.mock(0x00588C70, (void*)&uoc_4db0_Base);
    cm.sites({0x00584DC8, 0x00584DDF, 0x00584DF6, 0x00584E0D, 0x00584E24, 0x00584E3B, 0x00584E52, 0x00584E69, 0x00584E80, 0x00584E97,
              0x00584EAE, 0x00584EC5, 0x00584EDC, 0x00584EF3, 0x00584F0A, 0x00584F21, 0x00584F38, 0x00584F4F, 0x00584F66, 0x00584F7D,
              0x00584F94, 0x00584FAB, 0x00584FC2, 0x00584FD9, 0x00584FF0, 0x00585007, 0x0058501E, 0x00585035, 0x0058504C, 0x00585063,
              0x00585076, 0x00585089, 0x0058509C, 0x005850AF, 0x005850C2, 0x005850D5, 0x005850E8, 0x005850F4});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t list[0x20];
    g_uoc_4db0_list = list;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        const uint32_t mode = c.rng.below(4);
        if (mode == 0) list[0x0C] = 0;
        else if (list[0x0C] == 0) list[0x0C] = 1;
        g_uoc_4db0_odds = (mode == 1) ? 1000000u : (mode == 2 ? 4u : 36u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, list); },
                  [&] { return h2::impl::ZActorIf_addMethodDefinitions(self, k, list); });
    }
}
