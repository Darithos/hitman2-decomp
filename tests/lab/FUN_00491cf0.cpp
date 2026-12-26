// Differential test: FUN_00491cf0 (0x00491CF0, __thiscall, one stack argument = index, RET 4) against the original code. this+0x6E -> geom block, geom+0x18 -> the list block with a mock vtable
// (slot 18 RunInitNxtRef and slot 20 RunNxtRef, both RET 4: custom mocks that fill the stack RefRun the pointer argument points at, no stack address is logged). Slot 20 ends the iteration
// at random (RefRun word 0 = 0) so the index is hit, missed and the list ends early; the list pointer is null in some cases. Direct call 0x00424330 (GeomRefToPtr, __thiscall, 1 arg,
// RET 4, mocked at 0x00491D66): EAX = its result in full; receiver = [sys+0x98] (lab::SysIf fixture for g_pSysInterface).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00491cf0.cpp"

namespace {
uint32_t __fastcall syb_00491cf0_M18(void* self, void*, uint32_t* p) {
    lab::rec(18, self);
    p[0] = lab::ret32();
    p[1] = lab::ret32();
    p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall syb_00491cf0_M20(void* self, void*, uint32_t* p) {
    lab::rec(20, self);
    const uint32_t r = lab::ret32();
    p[0] = (r % 5u == 0u) ? 0u : (lab::ret32() | 1u);
    p[1] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00491CF0, 132, FUN_00491cf0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00491CF0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00491D66});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t geom[0x40];
    alignas(16) uint8_t lst[0x40];
    lab::MockVT lvt;
    lvt.set(18, (void*)&syb_00491cf0_M18);
    lvt.set(20, (void*)&syb_00491cf0_M20);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sc.add(lst, sizeof lst);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, lst, sizeof lst);
        sys.fill(c.rng);
        lab::putp(self, 0x6E, geom);
        lab::putp(geom, 0x18, (c.rng.below(10) == 0) ? nullptr : lst);
        lab::putp(lst, 0, lvt.slot);
        const uint32_t idx = (c.rng.below(8) == 0) ? c.rng.u32() : c.rng.below(7);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::FUN_00491cf0(self, nullptr, idx); });
    }
}
