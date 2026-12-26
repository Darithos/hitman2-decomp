// Differential test: FUN_004110b0 (0x004110B0, __thiscall, no stack argument, plain RET, jump-table switch inside a loop) against the original. The nine direct calls (sites 0x004110E8, F2, FC,
// 106, 110, 11A, 124, 12E, 138; callees 0x00411280, 0x00411310, 0x004113A0 (twice), 0x00411430, 0x004114C0, 0x00411550, 0x00411610, 0x004116A0: __thiscall, one stack argument = the record index,
// RET 4) are mocked with MockU32<callee, uint32_t> that log ECX and the index; their random results do not reach EAX (the function reloads the count after every call). Record count, record
// types 0..11 (type-1 > 8 unsigned takes the `ja`, including type 0 -> 0xFFFFFFFF), record times against [g_pSysInterface + 0x14] (signed `jg`) are driven, plus counts <= 0 (signed) and a count that a
// mock changes between iterations is NOT driven (the mocks never write). g_pSysInterface (0x006A8C64) is a pointer fixture (lab::SysIf). EAX compared in full (= the last count read).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004110b0.cpp"

LAB_TEST(0x004110B0, 163, FUN_004110b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004110B0;
    lab::CallMocks cm;
    cm.mock(0x00411280, (void*)&lab::MockU32<0x00411280, uint32_t>::fn);
    cm.mock(0x00411310, (void*)&lab::MockU32<0x00411310, uint32_t>::fn);
    cm.mock(0x004113A0, (void*)&lab::MockU32<0x004113A0, uint32_t>::fn);
    cm.mock(0x00411430, (void*)&lab::MockU32<0x00411430, uint32_t>::fn);
    cm.mock(0x004114C0, (void*)&lab::MockU32<0x004114C0, uint32_t>::fn);
    cm.mock(0x00411550, (void*)&lab::MockU32<0x00411550, uint32_t>::fn);
    cm.mock(0x00411610, (void*)&lab::MockU32<0x00411610, uint32_t>::fn);
    cm.mock(0x004116A0, (void*)&lab::MockU32<0x004116A0, uint32_t>::fn);
    cm.sites({0x004110E8, 0x004110F2, 0x004110FC, 0x00411106, 0x00411110, 0x0041111A, 0x00411124, 0x0041112E, 0x00411138});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t r = c.rng.below(10);
        const int32_t n = r == 0 ? 0 : r == 1 ? (int32_t)0x80000000 + (int32_t)c.rng.below(100) : r == 2 ? -1 : (int32_t)c.rng.below(6);   // records 0..4 end below +0x80
        lab::put32(self, 0x80, (uint32_t)n);
        const int32_t lim = (int32_t)c.rng.below(100) - 50;
        lab::put32(sys.blk, 0x14, (uint32_t)lim);
        for (int k = 0; k < 5; ++k) {
            lab::put32(self, 8 + 0x18 * k, c.rng.below(5) == 0 ? c.rng.u32() : c.rng.below(12));                   // type
            const uint32_t m = c.rng.below(4);
            lab::put32(self, 8 + 0x18 * k + 4, (uint32_t)(m == 0 ? lim : m == 1 ? lim + 1 : m == 2 ? lim - 1 : (int32_t)c.rng.below(100) - 50));   // time vs the limit (jg boundary)
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004110b0(self, nullptr); });
    }
}
