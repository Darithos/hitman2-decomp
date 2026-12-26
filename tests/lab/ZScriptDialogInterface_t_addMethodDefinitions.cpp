// Differential test: ZScriptDialogInterface_t_addMethodDefinitions (0x0057A560, __thiscall(list), RET 4; only AL is written by the function itself, EAX bits 8..31 are the
// caller's EAX or the last callee's) against the original code. The original is called through lab::EaxThunk with a random entry EAX K (passed as `entryEax` to the
// reimplementation); full EAX compared. The 19 calls to registerCallMethod 0x0057A520 (one stack argument, RET 4, reads ECX on its overflow path) go to a __fastcall mock
// that logs ECX and the argument, returns a random full EAX, and clears list[0xC] one time in 20 so that every early exit is driven.
// LIMIT: the real registerCallMethod (table of 50 at 0x006B5AD8, count 0x006B5BA0, overflow error) is not run.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZScriptDialogInterface_t_addMethodDefinitions.cpp"

namespace {
uint8_t* kdlg57a560_list = nullptr;
uint32_t __fastcall kdlg57a560_Reg(void* ecx, void*, uint32_t m) {
    lab::rec(0x0057A520, ecx, m);
    if (lab::ret32() % 20 == 0) kdlg57a560_list[0xC] = 0;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0057A560, 420, ZScriptDialogInterface_t_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0057A560);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0057A520, (void*)&kdlg57a560_Reg);
    cm.sites({0x0057A578, 0x0057A58F, 0x0057A5A6, 0x0057A5BD, 0x0057A5D4, 0x0057A5EB, 0x0057A602, 0x0057A619, 0x0057A630, 0x0057A647,
              0x0057A65E, 0x0057A675, 0x0057A688, 0x0057A69B, 0x0057A6AE, 0x0057A6C1, 0x0057A6D4, 0x0057A6E7, 0x0057A6FA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t list[0x20];
    kdlg57a560_list = list;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        if (c.rng.below(6) == 0) list[0xC] = 0;                       // nothing registered at all
        else if (list[0xC] == 0) list[0xC] = 1;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, list); },
                  [&] { return h2::impl::ZScriptDialogInterface_t_addMethodDefinitions(self, k, list); });
    }
}
