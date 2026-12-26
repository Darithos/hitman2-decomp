// Differential test: FUN_005b1e40 (0x005B1E40, __thiscall (dst, cap, index), RET 0xC; EAX = (dst & ~0xFF) | 1 or the running offset sum with AL = 0) against the original code.
//  * this +8 = a record buffer, this +0xC = its byte size (0 or 1..0x100): records of 0x14..0x38 bytes, +4 enabled flag (0 about a quarter of the time), +5 name length 0..30, name at +0x11.
//  * index 0..6; cap 0..40 so len+1 > cap (signed) happens about a third of the time and runs the handler: the handler pointer global 0x006A8C88 (reached through the .rdata constant 0x006643D4)
//    holds a mock (__thiscall, no stack args, logs ECX) - the null-handler INT3 is not driven (cov_waiver).
//  * dst = a 0x80-byte block (one tested at an odd offset), compared afterwards.
#include "lab.h"
#include "../../src/engine/FUN_005b1e40.cpp"

LAB_TEST(0x005B1E40, 120, FUN_005b1e40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, int32_t, uint32_t);
    const Fn original = (Fn)0x005B1E40;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t buf[0x240];
    alignas(16) uint8_t dstb[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    sc.add(dstb, sizeof dstb);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, dstb, sizeof dstb);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&lab::MockU32<0x6A8C88>::fn);
        lab::putp(self, 8, buf);
        lab::put32(self, 0xC, c.rng.below(8) == 0 ? 0u : 1u + c.rng.below(0x100));
        uint32_t o = 0;
        while (o < 0x100u) {
            const uint32_t sz = 0x14u + c.rng.below(0x25);
            lab::put32(buf, o, sz);
            buf[o + 4] = c.rng.below(4) == 0 ? 0 : (uint8_t)(1u + c.rng.below(255));
            lab::put32(buf, o + 5, c.rng.below(31));
            o += sz;
        }
        const uint32_t dst = (uint32_t)(uintptr_t)(dstb + (c.rng.below(5) == 0 ? c.rng.below(4) : 0u));
        const int32_t cap = (int32_t)c.rng.below(41);
        const uint32_t index = c.rng.below(7);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dst, cap, index); }, [&] { return h2::impl::FUN_005b1e40(self, nullptr, dst, cap, index); });
    }
}
