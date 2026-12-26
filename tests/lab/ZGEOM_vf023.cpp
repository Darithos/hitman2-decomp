// Differential test: ZGEOM_vf023 (0x0043C340) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x38 is an int that is converted to float).
// this->0x10 -> node block (null in some cases); node->0x14 -> list object (null in some cases) with vtable slots 18 (fills the 12-byte iterator local) and 21 (logs the local by value,
// changes it, returns the next child or null); children are mock blocks (+0x10 = a pointer, +8 = the float that is written). Direct call 0x005B2020 is a __fastcall(ecx, edx) mock
// (zero about a quarter of the time). EAX is 0 on every path except the `list == null` one (EAX = the node pointer); the written float is compared through the post-state.
// Run the lab at FNLAB_PC=24, 53 and 64 (FILD / FMUL / FSTP rounding depends on the live precision control).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf023.cpp"

namespace {
void __fastcall M18(void* self, void*, uint32_t* it) {            // __thiscall, 1 stack arg: fills the 12-byte local
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) it[i] = lab::ret32();
}
void* __fastcall M21(void* self, void*, uint32_t* it) {           // __thiscall, 1 stack arg: logs the local by value, may change it, returns the next child or null
    lab::rec(21, self, it[0], it[1], it[2]);
    if (lab::ret32() & 1) it[lab::ret32() % 3] = lab::ret32();
    return lab::retPtr();
}
uint32_t __fastcall M5B2020(void* ecxv, uint32_t edx) {            // __fastcall(ecx, edx), plain RET
    lab::rec(0x005B2020, ecxv, edx);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 1u);
}
}

LAB_TEST(0x0043C340, 136, ZGEOM_vf023) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0043C340;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.sites({0x0043C385});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtList;
    vtList.set(18, (void*)&M18);
    vtList.set(21, (void*)&M21);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t node[0x40];
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t kids[4][0x40];
    lab::g_retPtrs = {nullptr, kids[0], kids[1], kids[2], kids[3], kids[0], kids[1]};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    sc.add(list, sizeof list);
    sc.add(kids, sizeof kids);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, kids, sizeof kids);
        lab::putp(list, 0, vtList.slot);
        const uint32_t shape = c.rng.below(10);                      // 0: no node, 1: node without list, else full
        lab::putp(self, 0x10, shape == 0 ? nullptr : (void*)node);
        lab::putp(node, 0x14, shape == 1 ? nullptr : (void*)list);
        sys.fill(c.rng);
        if (c.rng.below(4) == 0) lab::put32(sys.blk, 0x38, c.rng.below(2) ? 0u : 0x80000000u);   // int extremes for FILD
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::ZGEOM_vf023(self, nullptr, key); });
    }
}
