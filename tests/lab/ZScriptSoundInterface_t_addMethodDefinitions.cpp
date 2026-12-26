// Differential test: ZScriptSoundInterface_t_addMethodDefinitions (0x00583960, __thiscall(list), RET 4; only AL is written by the function itself, EAX bits 8..31 are the
// caller's EAX or the last callee's) against the original code. The original is called through lab::EaxThunk with a random entry EAX K (passed as `entryEax` to the
// reimplementation); full EAX compared. The 19 calls to registerCallMethod 0x00583920 (one stack argument, RET 4, reads ECX on its overflow path) go to a __fastcall mock
// that logs ECX and the argument, returns a random full EAX, and clears list[0xC] one time in 20 so that every early exit is driven.
// LIMIT: the real registerCallMethod (table of 50 at 0x006B5E68, count 0x006B5F30, overflow error) is not run.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZScriptSoundInterface_t_addMethodDefinitions.cpp"

namespace {
uint8_t* ksnd583960_list = nullptr;
uint32_t __fastcall ksnd583960_Reg(void* ecx, void*, uint32_t m) {
    lab::rec(0x00583920, ecx, m);
    if (lab::ret32() % 20 == 0) ksnd583960_list[0xC] = 0;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00583960, 420, ZScriptSoundInterface_t_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00583960);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00583920, (void*)&ksnd583960_Reg);
    cm.sites({0x00583978, 0x0058398F, 0x005839A6, 0x005839BD, 0x005839D4, 0x005839EB, 0x00583A02, 0x00583A19, 0x00583A30, 0x00583A47,
              0x00583A5E, 0x00583A75, 0x00583A88, 0x00583A9B, 0x00583AAE, 0x00583AC1, 0x00583AD4, 0x00583AE7, 0x00583AFA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t list[0x20];
    ksnd583960_list = list;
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
                  [&] { return h2::impl::ZScriptSoundInterface_t_addMethodDefinitions(self, k, list); });
    }
}
