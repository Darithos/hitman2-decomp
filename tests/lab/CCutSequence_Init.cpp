// Differential test: CCutSequence_Init (0x0048FDB0, __thiscall, two stack arguments (the first unused) = ZLIST*, DBREAD*, RET 8) against the original code. Own slot 33 (1 arg, RET 4) is a
// mock; this+0x6E -> geom block, geom+0x18 -> the list block (null in some cases) whose slots 18 / 20 (RET 4 each) are custom mocks that fill the stack RefRun the argument points at (no stack
// address is logged); slot 20 ends the walk at random. Direct callees (sites 0x0048FDFF, 0x0048FE11, 0x0048FE17, 0x0048FE27): 0x00424320 (__thiscall, 1 arg, zero half of the time), 0x005BDED0
// (plain RET), 0x005A2650 (__cdecl, 2 args, caller cleans), 0x005BC210 (RET 4). EAX compared in full (the last vf20 result, or vf33's when there is no list). g_pSysInterface = lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CCutSequence_Init.cpp"

namespace {
uint32_t __fastcall syb_fdb0_M18(void* self, void*, uint32_t* p) {
    lab::rec(18, self);
    p[0] = lab::ret32(); p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall syb_fdb0_M20(void* self, void*, uint32_t* p) {
    lab::rec(20, self);
    const uint32_t r = lab::ret32();
    p[0] = (r % 4u == 0u) ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl syb_fdb0_Strstr(uint32_t a, uint32_t b) {
    lab::rec(0x005A2650, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? (r | 2u) : 0u;
}
} // namespace

LAB_TEST(0x0048FDB0, 156, CCutSequence_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0048FDB0;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&lab::MockZ<0x00424320, uint32_t>::fn);
    cm.mock(0x005BDED0, (void*)&lab::MockU32<0x005BDED0>::fn);
    cm.mock(0x005A2650, (void*)&syb_fdb0_Strstr);
    cm.mock(0x005BC210, (void*)&lab::MockU32<0x005BC210, uint32_t>::fn);
    cm.sites({0x0048FDFF, 0x0048FE11, 0x0048FE17, 0x0048FE27});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t geom[0x40];
    alignas(16) uint8_t lst[0x40];
    alignas(16) uint8_t zl[16];
    alignas(16) uint8_t dbr[16];
    lab::MockVT selfVt, lvt;
    selfVt.set(33, (void*)&lab::MockU32<33, uint32_t>::fn);
    lvt.set(18, (void*)&syb_fdb0_M18);
    lvt.set(20, (void*)&syb_fdb0_M20);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sc.add(lst, sizeof lst);
    sc.add(zl, sizeof zl);
    sc.add(dbr, sizeof dbr);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, zl, sizeof zl);
        lab::fill(c.rng, dbr, sizeof dbr);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(self, 0x6E, geom);
        lab::putp(geom, 0x18, (c.rng.below(8) == 0) ? nullptr : lst);
        lab::putp(lst, 0, lvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, zl, dbr); }, [&] { return h2::impl::CCutSequence_Init(self, nullptr, zl, dbr); });
    }
}
