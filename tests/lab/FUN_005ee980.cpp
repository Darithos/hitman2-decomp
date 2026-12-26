// Differential test: FUN_005ee980 (0x005EE980) against the original. __thiscall with six stack arguments (RET 0x18), partial EAX (`mov al,1`): entryEax is driven through lab::EaxThunk.
// Mocks: 0x005FB560 (__thiscall, no stack arg, returns a pointer to the record block), the function pointer in .data 0x0066445C (pristine 0x00424310 -> 0x004283E0, __thiscall one stack arg,
// RET 4; patched to a logging mock for the test and restored). Globals: 0x006643D8 is a pointer fixture (g -> [g] -> +0x98 -> object).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ee980.cpp"

namespace {
struct Dp {
    uintptr_t slot; uint32_t old;
    Dp(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~Dp() { memcpy((void*)slot, &old, 4); }
};
}

LAB_TEST(0x005EE980, 99, FUN_005ee980) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*, void*, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x005EE980);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005FB560, (void*)&lab::MockPtr<0x005FB560>::fn);
    cm.sites({0x005EE994});
    if (!cm.ok()) c.fail("call mock setup failed");
    Dp p(0x0066445C, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    alignas(16) uint8_t self[0x5000], rec[0x40], vec[0x10], arg3[0x10], gblk[0x20], mid[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sc.add(vec, sizeof vec);
    sc.add(arg3, sizeof arg3);
    sc.add(mid, sizeof mid);
    sc.globalPtr(0x006643D8, gblk, sizeof gblk);
    lab::g_retPtrs = {rec};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, vec, sizeof vec);
        lab::fill(c.rng, arg3, sizeof arg3);
        lab::fill(c.rng, gblk, sizeof gblk);
        lab::fill(c.rng, mid, sizeof mid);
        lab::putp(gblk, 0, mid);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t sel = c.rng.below(8);
        void* a3 = (sel == 0) ? nullptr : (void*)arg3;                 // edi == 0 exit
        if (sel == 1) lab::put32(self, 0x49FC, 0);                     // owner == 0 exit
        uint32_t a1 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, vec, a3, a4, a5, a6); },
                  [&] { return h2::impl::FUN_005ee980(self, k, a1, vec, a3, a4, a5, a6); });
    }
    lab::g_retPtrs.clear();
}
