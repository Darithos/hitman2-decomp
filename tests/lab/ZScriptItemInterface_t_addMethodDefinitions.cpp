// Differential test: ZScriptItemInterface_t_addMethodDefinitions (0x0057DDF0). registerCallMethod 0x0057DDB0 is mocked (__thiscall, RET 4: logs ECX and the
// method pointer); on a scripted call it clears list->0x0C, so every one of the 21 early exits and the full run are driven. EAX is compared in full; the
// caller's EAX on entry comes through lab::EaxThunk.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZScriptItemInterface_t_addMethodDefinitions.cpp"

namespace {
uint8_t* g_uicItemList = nullptr;
uint32_t g_uicItemStopOdds = 8;
uint32_t __fastcall UicItemRegister(void* self, void*, uint32_t fn) {
    lab::rec(0x0057DDB0, self, fn);
    const uint32_t r = lab::ret32();
    if ((r >> 8) % g_uicItemStopOdds == 0) g_uicItemList[0x0C] = 0;   // the flag goes off after this call
    return r;
}
} // namespace

LAB_TEST(0x0057DDF0, 466, ZScriptItemInterface_t_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0057DDF0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0057DDB0, (void*)&UicItemRegister);
    cm.sites({0x0057DE08, 0x0057DE1F, 0x0057DE36, 0x0057DE4D, 0x0057DE64, 0x0057DE7B, 0x0057DE92, 0x0057DEA9, 0x0057DEC0, 0x0057DED7, 0x0057DEEE,
              0x0057DF05, 0x0057DF1C, 0x0057DF33, 0x0057DF46, 0x0057DF59, 0x0057DF6C, 0x0057DF7F, 0x0057DF92, 0x0057DFA5, 0x0057DFB8});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t list[0x20];
    g_uicItemList = list;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        const uint32_t mode = c.rng.below(4);
        if (mode == 0) list[0x0C] = 0;                       // first test fails: caller's EAX with AL = 0
        else if (list[0x0C] == 0) list[0x0C] = 1;
        g_uicItemStopOdds = (mode == 1) ? 1000000u : (mode == 2 ? 4u : 21u);   // mode 1: all 21 calls
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, list); },
                  [&] { return h2::impl::ZScriptItemInterface_t_addMethodDefinitions(self, k, list); });
    }
}
