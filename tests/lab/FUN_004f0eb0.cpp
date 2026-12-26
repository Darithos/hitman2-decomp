// Differential test: FUN_004f0eb0 (0x004F0EB0) against the original code. __thiscall, no stack argument, plain RET; EAX = [this+0x186] (when this+0x8E != 0) else 0.
// Direct calls mocked: 0x00424330 (own mock: 0 or the object `robj`, 0x004F0EC5), 0x004EB980 (RET 4, 0x004F0EF5), 0x00592AF0 (RET 4, ECX logged, 0x004F0F0E / 0x004F0F26). Virtual: slot 34 of the system
// sub-object [g_pSysInterface+0x170C] (1 arg), slot 142 of robj (no args). this+0x186 points at a 0x1200-byte block (its byte +0x1166 is written). Global g_pSysInterface: lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004f0eb0.cpp"

namespace {
uint8_t* g_b_robj = nullptr;
uint32_t __fastcall b_M424330(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424330, ecxv, a);
    return (lab::ret32() % 3 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_b_robj));
}
} // namespace

LAB_TEST(0x004F0EB0, 161, FUN_004f0eb0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F0EB0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&b_M424330);
    cm.mock(0x004EB980, (void*)&lab::MockU32<0x004EB980, uint32_t>::fn);
    cm.mock(0x00592AF0, (void*)&lab::MockU32<0x00592AF0, uint32_t>::fn);
    cm.sites({0x004F0EC5, 0x004F0EF5, 0x004F0F0E, 0x004F0F26});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300], robj[0x40], sub[0x40], blkP[0x1200];
    g_b_robj = robj;
    lab::MockVT rvt, svt;
    rvt.set(142, (void*)&lab::MockU32<142>::fn);
    svt.set(34, (void*)&lab::MockU32<34, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(robj, sizeof robj);
    sc.add(sub, sizeof sub);
    sc.add(blkP, sizeof blkP);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, robj, sizeof robj);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, blkP, sizeof blkP);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x170C, sub);
        lab::putp(sub, 0, svt.slot);
        lab::putp(robj, 0, rvt.slot);
        lab::putp(self, 0x186, blkP);
        if (c.rng.u32() & 1) lab::put32(self, 0x92, 0);
        if (c.rng.u32() & 1) lab::put32(self, 0x8E, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004f0eb0(self, nullptr); });
    }
}
