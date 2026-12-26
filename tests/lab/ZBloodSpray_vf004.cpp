// Differential test: ZBloodSpray_vf004 (0x0042CF40) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; only the +0x98 pointer value is passed on).
// The direct call 0x00424330 (__thiscall, 1 stack arg) is mocked at both call sites: it returns one of two mock objects or null. The objects' vtable slots 157 (4 stack args) and 158
// (2 stack args) are mocks. Only the low byte of the flag argument counts, so the upper bytes are random. this+0x1C is the small count, this+0x20 the array of entry pointers.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBloodSpray_vf004.cpp"

LAB_TEST(0x0042CF40, 166, ZBloodSpray_vf004) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042CF40;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0042CF76, 0x0042CFB9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arr[0x40];
    alignas(16) uint8_t ent[6][0x20];
    alignas(16) uint8_t objA[0x20];
    alignas(16) uint8_t objB[0x20];
    lab::MockVT vt;
    vt.set(157, (void*)&lab::MockU32<157, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(158, (void*)&lab::MockU32<158, uint32_t, uint32_t>::fn);
    lab::g_retPtrs.assign({(void*)objA, (void*)objB, (void*)nullptr});
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (auto& e : ent) sc.add(e, sizeof e);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        for (auto& e : ent) lab::fill(c.rng, e, sizeof e);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        for (int k = 0; k < 6; ++k) lab::putp(arr, 4 * k, ent[k]);
        lab::putp(self, 0x20, arr);
        lab::put32(self, 0x1C, c.rng.below(7));                      // 0 .. 6 entries
        uint32_t flag = c.rng.u32();
        switch (c.rng.below(3)) { case 0: flag &= 0xFFFFFF00u; break; case 1: flag |= 1u; break; default: break; }   // low byte 0 / non-zero / random
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZBloodSpray_vf004(self, nullptr, flag); });
    }
    lab::g_retPtrs.clear();
}
