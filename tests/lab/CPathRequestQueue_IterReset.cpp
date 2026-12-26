// Differential test: CPathRequestQueue_IterReset (0x00599730, __thiscall, no stack argument, plain RET) against the original code. The tail jump `jmp 0x00599750` (IterNext) at 0x00599746 is
// mocked (a __thiscall mock without stack arguments that logs ECX and returns a random full EAX). Queue fields: +4 capacity (signed `idiv`: positive, negative and large values; never 0 or
// -1, which would fault in the original), +8 head, +0xC tail (equal in about a third of the cases: the empty path), +0x10 cursor (overwritten). Cursor, EAX and the call log are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CPathRequestQueue_IterReset.cpp"

LAB_TEST(0x00599730, 27, CPathRequestQueue_IterReset) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00599730;
    lab::CallMocks cm;
    cm.mock(0x00599750, (void*)&lab::MockU32<0x00599750>::fn);
    cm.sites({0x00599746});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        uint8_t* const self = obj[c.rng.u32() & 1];
        int32_t cap, head, tail;
        switch (i % 5) {
            case 0: cap = (int32_t)(c.rng.below(60) + 1); head = (int32_t)c.rng.below((uint32_t)cap); tail = head; break;       // empty
            case 1: cap = (int32_t)(c.rng.below(60) + 1); head = (int32_t)c.rng.below((uint32_t)cap); tail = (int32_t)c.rng.below((uint32_t)cap); break;
            case 2: cap = -(int32_t)(c.rng.below(60) + 2); head = (int32_t)c.rng.u32(); tail = (int32_t)c.rng.u32(); break;       // negative divisor, signed remainder
            case 3: cap = (int32_t)c.rng.u32(); head = (int32_t)c.rng.u32(); tail = head; break;
            default: cap = (int32_t)c.rng.u32(); head = (int32_t)c.rng.u32(); tail = (int32_t)c.rng.u32(); break;
        }
        if (cap == 0 || cap == -1) cap = 7;
        *reinterpret_cast<int32_t*>(self + 4) = cap;
        *reinterpret_cast<int32_t*>(self + 8) = head;
        *reinterpret_cast<int32_t*>(self + 0xC) = tail;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CPathRequestQueue_IterReset(self, nullptr); });
    }
}
