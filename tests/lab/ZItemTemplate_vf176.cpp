// Differential test: ZItemTemplate_vf176 (0x00473250) against the original code.
//   * [this+0x70] is a mock list object whose slot 1 (1 stack arg = the index) returns a pointer to one of several 8-byte test blocks (the function stores the geometry reference there);
//   * 0x00424310 (GeomPtrToRef, direct call site 0x00473281) is mocked: __thiscall(ECX = [g_pSysInterface]+0x98, geom), returns a random value;
//   * g_pSysInterface (0x006A8C64) is the standard fixture (tests/lab/sysif.h).
//   * EAX is compared in full on every path, incl. the paths that never write EAX (mask without bits in the visited rounds): the original is called through lab::EaxThunk with a random K
//     and the reimplementation gets the same K as `entryEax`.
//   * masks drive: 0, single bits, all seven bits, bits above 6 only (loop ends by the counter), negative masks (SAR keeps them non-zero: all 7 rounds run), random.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/items/ZItemTemplate_vf176.cpp"

LAB_TEST(0x00473250, 75, ZItemTemplate_vf176) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, int32_t);
    lab::EaxThunk th(0x00473250);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00473281});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT listVt;
    listVt.set(1, (void*)&lab::MockPtr<1, uint32_t>::fn);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t ent[4][8];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (auto& e : ent) sc.add(e, sizeof e);
    sys.declare(sc);
    lab::g_retPtrs = {ent[0], ent[1], ent[2], ent[3]};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        for (auto& e : ent) lab::fill(c.rng, e, sizeof e);
        sys.fill(c.rng);
        lab::putp(list, 0, listVt.slot);
        lab::putp(self, 0x70, list);
        int32_t mask;
        switch (i % 10) {
            case 0: mask = 0; break;
            case 1: mask = 1 << (c.rng.u32() % 7); break;
            case 2: mask = 0x7F; break;
            case 3: mask = (int32_t)(0x80u << (c.rng.u32() % 20)); break;          // bits above 6 only
            case 4: mask = (int32_t)(0x80000000u | c.rng.u32()); break;            // negative
            case 5: mask = -1; break;
            case 6: mask = (int32_t)(c.rng.u32() & 0xFF); break;
            default: mask = (int32_t)c.rng.u32(); break;
        }
        const uint32_t geom = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geom, mask); }, [&] { return h2::impl::ZItemTemplate_vf176(self, k, geom, mask); });
    }
}
