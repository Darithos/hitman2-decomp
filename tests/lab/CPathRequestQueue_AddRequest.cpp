// Differential test: CPathRequestQueue_AddRequest (0x00599780, __thiscall, one stack argument, RET 4) against the original code. No calls, no globals. Queue block: +0 buffer pointer (a real
// block of 0x182 records of 0x2C bytes), +4 capacity (1..8, or 1..3 with a large tail so that the signed idiv quotient has non-zero bits above AL), +8 head, +0xC tail. Paths: not full
// (copy 11 dwords, re-read tail/capacity, second idiv, AL = 1), full (r1 == head: EAX = quotient with AL cleared), a record source that overlaps the destination in the buffer (ascending
// dword copy, source 4 bytes after / before the destination). The full EAX (quotient bits included), the queue block and the buffer are compared.
#include "lab.h"
#include "../../src/engine/CPathRequestQueue_AddRequest.cpp"

LAB_TEST(0x00599780, 64, CPathRequestQueue_AddRequest) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00599780;
    alignas(16) static uint8_t buf[0x182 * 0x2C + 0x40];
    alignas(16) uint8_t q[0x20];
    alignas(16) uint8_t rec[0x40];
    lab::Scene sc;
    sc.add(q, sizeof q);
    sc.add(buf, sizeof buf);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, q, sizeof q);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, rec, sizeof rec);
        int32_t cap, tail, head;
        const int kind = i % 6;
        if (kind == 2 || kind == 3) {
            cap = (int32_t)(c.rng.below(3) + 1);
            tail = (int32_t)(0x100 + c.rng.below(0x81));
        } else {
            cap = (int32_t)(c.rng.below(8) + 1);
            tail = (int32_t)c.rng.below((uint32_t)cap);
        }
        const int32_t r1 = (tail + 1) % cap;
        if (kind == 1 || kind == 3) head = r1;                                   // full
        else head = (cap == 1) ? (int32_t)(c.rng.u32() | 1u) : (r1 + 1 + (int32_t)c.rng.below((uint32_t)cap - 1)) % cap;   // not the next slot
        if (kind == 0 && c.rng.below(3) == 0) head = r1;
        *reinterpret_cast<uint32_t*>(q + 0) = (uint32_t)(uintptr_t)buf;
        *reinterpret_cast<int32_t*>(q + 4) = cap;
        *reinterpret_cast<int32_t*>(q + 8) = head;
        *reinterpret_cast<int32_t*>(q + 0xC) = tail;
        const void* src = rec;
        if (kind == 4) src = buf + (uint32_t)tail * 0x2C + 4;
        if (kind == 5 && tail > 0) src = buf + (uint32_t)tail * 0x2C - 4;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(q, src); }, [&] { return h2::impl::CPathRequestQueue_AddRequest(q, nullptr, src); });
    }
}
