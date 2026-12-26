// Differential test: ZScriptSceneInterface_t_addMethodDefinitions (0x005804C0, __thiscall(list), RET 4; only AL is written by the function itself, EAX bits 8..31 are the
// caller's EAX or the last callee's) against the original code. The original is called through lab::EaxThunk with a random entry EAX K (passed as `entryEax` to the
// reimplementation); full EAX compared. The 44 calls to registerCallMethod 0x00580480 (one stack argument, RET 4, reads ECX on its overflow path) go to a __fastcall mock
// that logs ECX and the argument, returns a random full EAX, and clears list[0xC] one time in 40 so that early exits at every position and the full run (about 1 case in 3)
// are driven.
// LIMIT: the real registerCallMethod (table of 50 at 0x006B5D98, count 0x006B5E60, overflow error) is not run.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZScriptSceneInterface_t_addMethodDefinitions.cpp"

namespace {
uint8_t* ksce5804c0_list = nullptr;
uint32_t __fastcall ksce5804c0_Reg(void* ecx, void*, uint32_t m) {
    lab::rec(0x00580480, ecx, m);
    if (lab::ret32() % 40 == 0) ksce5804c0_list[0xC] = 0;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005804C0, 995, ZScriptSceneInterface_t_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x005804C0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00580480, (void*)&ksce5804c0_Reg);
    cm.sites({0x005804D8, 0x005804EF, 0x00580506, 0x0058051D, 0x00580534, 0x0058054B, 0x00580562, 0x00580579, 0x00580590, 0x005805A7,
              0x005805BE, 0x005805D5, 0x005805EC, 0x00580603, 0x0058061A, 0x00580631, 0x00580648, 0x0058065F, 0x00580676, 0x0058068D,
              0x005806A4, 0x005806BB, 0x005806D2, 0x005806E9, 0x00580700, 0x00580717, 0x0058072E, 0x00580745, 0x0058075C, 0x00580773,
              0x0058078A, 0x005807A1, 0x005807B8, 0x005807CF, 0x005807E6, 0x005807FD, 0x00580814, 0x00580827, 0x0058083A, 0x0058084D,
              0x00580860, 0x00580873, 0x00580886, 0x00580899});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t list[0x20];
    ksce5804c0_list = list;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        if (c.rng.below(8) == 0) list[0xC] = 0;                       // nothing registered at all
        else if (list[0xC] == 0) list[0xC] = 1;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, list); },
                  [&] { return h2::impl::ZScriptSceneInterface_t_addMethodDefinitions(self, k, list); });
    }
}
