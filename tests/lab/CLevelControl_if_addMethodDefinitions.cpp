// Differential test: CLevelControl_if_addMethodDefinitions (0x0056CC10, __thiscall(list), RET 4; only AL is written by the function itself, EAX bits 8..31 are the
// caller's EAX or the last callee's) against the original code. The original is called through lab::EaxThunk with a random entry EAX K (passed as `entryEax` to the
// reimplementation); full EAX compared. The 45 calls to registerCallMethod 0x0056CBD0 (one stack argument, RET 4, reads ECX on its overflow path) go to a __fastcall mock
// that logs ECX and the argument, returns a random full EAX, and clears list[0xC] one time in 40 so that early exits at every position and the full run (about 1 case in 3)
// are driven.
// LIMIT: the real registerCallMethod (table of 50 at 0x006B5890, count 0x006B5958, overflow error) is not run.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/CLevelControl_if_addMethodDefinitions.cpp"

namespace {
uint8_t* klvl56cc10_list = nullptr;
uint32_t __fastcall klvl56cc10_Reg(void* ecx, void*, uint32_t m) {
    lab::rec(0x0056CBD0, ecx, m);
    if (lab::ret32() % 40 == 0) klvl56cc10_list[0xC] = 0;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0056CC10, 1018, CLevelControl_if_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0056CC10);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0056CBD0, (void*)&klvl56cc10_Reg);
    cm.sites({0x0056CC28, 0x0056CC3F, 0x0056CC56, 0x0056CC6D, 0x0056CC84, 0x0056CC9B, 0x0056CCB2, 0x0056CCC9, 0x0056CCE0, 0x0056CCF7,
              0x0056CD0E, 0x0056CD25, 0x0056CD3C, 0x0056CD53, 0x0056CD6A, 0x0056CD81, 0x0056CD98, 0x0056CDAF, 0x0056CDC6, 0x0056CDDD,
              0x0056CDF4, 0x0056CE0B, 0x0056CE22, 0x0056CE39, 0x0056CE50, 0x0056CE67, 0x0056CE7E, 0x0056CE95, 0x0056CEAC, 0x0056CEC3,
              0x0056CEDA, 0x0056CEF1, 0x0056CF08, 0x0056CF1F, 0x0056CF36, 0x0056CF4D, 0x0056CF64, 0x0056CF7B, 0x0056CF8E, 0x0056CFA1,
              0x0056CFB4, 0x0056CFC7, 0x0056CFDA, 0x0056CFED, 0x0056D000});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t list[0x20];
    klvl56cc10_list = list;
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
                  [&] { return h2::impl::CLevelControl_if_addMethodDefinitions(self, k, list); });
    }
}
