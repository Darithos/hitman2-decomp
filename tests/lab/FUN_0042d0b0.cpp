// Differential test: FUN_0042d0b0 (0x0042D0B0, __thiscall, one stack argument idx, RET 4) against the original code. Global g_pSysInterface (sysif.h fixture) supplies the engine object at
// +0x98; the direct call 0x00424330 (GeomRefToPtr, thiscall, 1 stack arg; site 0x0042D0CF) is mocked and returns null or a mock geometry object whose slot 158 (offset 0x278, two stack
// args, RET 8) is mocked too. The pointer array (this+0x20) holds 8 record pointers, the count (this+0x1C) is 1..8, idx 0..7 (idx == count-1 is the self-swap case). The mock logs ECX and its
// arguments, the post-state covers the array, the records and the object. EAX = the new count, full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0042d0b0.cpp"

LAB_TEST(0x0042D0B0, 98, FUN_0042d0b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042D0B0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);          // thiscall, 1 stack arg (RET 4 through its tail jmp), result = object pointer or null
    cm.sites({0x0042D0CF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint32_t arr[16];
    alignas(16) uint8_t recs[8][0x20];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(158, (void*)&lab::MockU32<158, uint32_t, uint32_t>::fn);               // 0x278 / 4; pops 2 dwords
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sc.add(recs, sizeof recs);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {nullptr, obj};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        const uint32_t cnt = 1 + c.rng.below(8);
        lab::put32(self, 0x1C, cnt);
        lab::putp(self, 0x20, arr);
        for (uint32_t k = 0; k < 8; ++k) arr[k] = (uint32_t)(uintptr_t)recs[k];
        const uint32_t idx = c.rng.below(4) == 0 ? cnt - 1 : c.rng.below(8);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::FUN_0042d0b0(self, nullptr, idx); });
    }
}
