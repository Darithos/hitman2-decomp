// Differential test: FUN_00599800 (0x00599800, __thiscall, one stack argument, RET 4) against the original code. No calls, no globals. Queue block: +0 buffer pointer (a real block of
// 0x182 records of 0x2C bytes), +8 head, +0xC tail. Paths: empty (head == tail, the tail is a random 32-bit value in some cases: EAX = tail with AL cleared), peek (copy 11 dwords to
// `out`, EAX = the buffer pointer with AL = 1, head NOT advanced), and an `out` that overlaps the source record inside the buffer (ascending dword copy, destination 4 bytes after /
// before the source). The full EAX, the queue block, the buffer and `out` are compared.
#include "lab.h"
#include "../../src/engine/FUN_00599800.cpp"

LAB_TEST(0x00599800, 43, FUN_00599800) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00599800;
    alignas(16) static uint8_t buf[0x182 * 0x2C + 0x40];
    alignas(16) uint8_t q[0x20];
    alignas(16) uint8_t out[0x40];
    lab::Scene sc;
    sc.add(q, sizeof q);
    sc.add(buf, sizeof buf);
    sc.add(out, sizeof out);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, q, sizeof q);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, out, sizeof out);
        int32_t head = (int32_t)c.rng.below(0x182);
        uint32_t tail = (uint32_t)head + 1u + c.rng.below(5);
        const int kind = i % 6;
        if (kind == 1) tail = (uint32_t)head;                                                           // empty
        if (kind == 3) { head = (int32_t)c.rng.u32(); tail = (uint32_t)head; }                           // empty with a wild head/tail
        *reinterpret_cast<uint32_t*>(q + 0) = (uint32_t)(uintptr_t)buf;
        *reinterpret_cast<int32_t*>(q + 8) = head;
        *reinterpret_cast<uint32_t*>(q + 0xC) = tail;
        void* dst = out;
        if (kind == 4) dst = buf + (uint32_t)head * 0x2C + 4;
        if (kind == 5 && head > 0) dst = buf + (uint32_t)head * 0x2C - 4;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(q, dst); }, [&] { return h2::impl::FUN_00599800(q, nullptr, dst); });
    }
}
