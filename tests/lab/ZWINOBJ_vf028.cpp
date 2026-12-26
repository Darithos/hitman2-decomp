// Differential test: ZWINOBJ_vf028 (0x004BA1B0) against the original code. `repe cmpsd` x9 compares the 36 bytes at *(this+8) with the 36 bytes at val. Equal: EAX = val, no
// call. Different (at every dword position 0..8 and at every byte of it): call 0x0043D170 (__thiscall, 1 stack arg, full random EAX) and byte[this+0x95] = 1. Aliasing: val == the
// compared block (always equal), val inside it at an offset, unaligned val.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJ_vf028.cpp"

LAB_TEST(0x004BA1B0, 46, ZWINOBJ_vf028) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);                              // RET 4
    const Fn original = (Fn)0x004BA1B0;
    lab::CallMocks cm;
    cm.mock(0x0043D170, (void*)&lab::MockU32<0x0043D170, const void*>::fn);
    cm.sites({0x004BA1CC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t blk[0x80];
    alignas(16) uint8_t val[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    sc.add(val, sizeof val);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, val, sizeof val);
        const unsigned adj = c.rng.u32() & 3;                                           // unaligned compared block
        uint8_t* const cmpb = blk + adj;
        lab::putp(self, 8, cmpb);
        const uint8_t* arg = val + (c.rng.u32() & 3);
        switch (c.rng.u32() % 5) {
        case 0: memcpy((void*)arg, cmpb, 36); break;                                    // equal
        case 1: arg = cmpb; break;                                                      // the same memory
        case 2: {                                                                       // equal except for one byte
            memcpy((void*)arg, cmpb, 36);
            ((uint8_t*)arg)[c.rng.u32() % 36] ^= (uint8_t)(1u << (c.rng.u32() & 7));
            break;
        }
        case 3: {                                                                       // equal up to a chosen dword, then different
            memcpy((void*)arg, cmpb, 36);
            const unsigned k = c.rng.u32() % 9;
            ((uint8_t*)arg)[4 * k + (c.rng.u32() & 3)] += 1 + (uint8_t)(c.rng.u32() % 255);
            break;
        }
        default: arg = cmpb + 4 * (c.rng.u32() % 4); break;                             // overlapping view of the same block
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZWINOBJ_vf028(self, nullptr, arg); });
    }
}
