// Differential test: ZScriptEngineInterface_t_addMethodDefinitions (0x0057CF40, __thiscall(list), RET 4; only AL is written by the function itself, EAX bits 8..31 are the
// caller's EAX or the last callee's) against the original code. The original is called through lab::EaxThunk with a random entry EAX K (passed as `entryEax` to the
// reimplementation); full EAX compared. The 19 calls to registerCallMethod 0x0057CF00 (one stack argument, RET 4, reads ECX on its overflow path) go to a __fastcall mock
// that logs ECX and the argument, returns a random full EAX, and clears list[0xC] one time in 20 so that every early exit is driven.
// LIMIT: the real registerCallMethod (table of 50 at 0x006B5BB0, count 0x006B5C78, overflow error) is not run.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZScriptEngineInterface_t_addMethodDefinitions.cpp"

namespace {
uint8_t* keng57cf40_list = nullptr;
uint32_t __fastcall keng57cf40_Reg(void* ecx, void*, uint32_t m) {
    lab::rec(0x0057CF00, ecx, m);
    if (lab::ret32() % 20 == 0) keng57cf40_list[0xC] = 0;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0057CF40, 420, ZScriptEngineInterface_t_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0057CF40);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0057CF00, (void*)&keng57cf40_Reg);
    cm.sites({0x0057CF58, 0x0057CF6F, 0x0057CF86, 0x0057CF9D, 0x0057CFB4, 0x0057CFCB, 0x0057CFE2, 0x0057CFF9, 0x0057D010, 0x0057D027,
              0x0057D03E, 0x0057D055, 0x0057D068, 0x0057D07B, 0x0057D08E, 0x0057D0A1, 0x0057D0B4, 0x0057D0C7, 0x0057D0DA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t list[0x20];
    keng57cf40_list = list;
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
                  [&] { return h2::impl::ZScriptEngineInterface_t_addMethodDefinitions(self, k, list); });
    }
}
