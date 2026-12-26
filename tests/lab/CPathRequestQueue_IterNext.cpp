// Differential test: CPathRequestQueue_IterNext (0x00599750, __thiscall, no stack argument, plain RET) against the original code. No calls, no globals. Queue fields: +0 buffer pointer
// (random: only used as a number), +4 capacity (signed `idiv`: positive, negative, large; never 0 or -1, which would fault in the original), +0xC tail, +0x10 cursor (equal to the tail in about
// a third of the cases: the end path). EAX (record pointer or 0, full 32 bits) and the advanced cursor are compared.
#include "lab.h"
#include "../../src/engine/CPathRequestQueue_IterNext.cpp"

LAB_TEST(0x00599750, 33, CPathRequestQueue_IterNext) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00599750;
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        uint8_t* const self = obj[c.rng.u32() & 1];
        int32_t cap, cur, tail;
        switch (i % 5) {
            case 0: cap = (int32_t)(c.rng.below(60) + 1); cur = (int32_t)c.rng.below((uint32_t)cap); tail = cur; break;           // end of the queue
            case 1: cap = (int32_t)(c.rng.below(60) + 1); cur = (int32_t)c.rng.below((uint32_t)cap); tail = (int32_t)c.rng.below((uint32_t)cap); break;
            case 2: cap = -(int32_t)(c.rng.below(60) + 2); cur = (int32_t)c.rng.u32(); tail = (int32_t)c.rng.u32(); break;
            case 3: cap = (int32_t)c.rng.u32(); cur = (int32_t)c.rng.u32(); tail = cur; break;
            default: cap = (int32_t)c.rng.u32(); cur = (int32_t)c.rng.u32(); tail = (int32_t)c.rng.u32(); break;
        }
        if (cap == 0 || cap == -1) cap = 7;
        *reinterpret_cast<int32_t*>(self + 4) = cap;
        *reinterpret_cast<int32_t*>(self + 0xC) = tail;
        *reinterpret_cast<int32_t*>(self + 0x10) = cur;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CPathRequestQueue_IterNext(self, nullptr); });
    }
}
