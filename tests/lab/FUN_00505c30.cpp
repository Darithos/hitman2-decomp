// Differential test: FUN_00505C30 (0x00505C30, ECX = string to look up, plain RET) against the original code. It searches 21 records (12 bytes each) at 0x006575F0 for a record
// whose first dword points at an equal string and returns 0x006575FC + 12 * index. Driven with exact copies of the table's names, copies with one byte changed at every position
// (also the terminator), prefixes / extensions, and random strings.
#include "lab.h"
#include "../../src/engine/FUN_00505c30.cpp"

LAB_TEST(0x00505C30, 89, FUN_00505c30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00505C30;
    alignas(16) uint8_t buf[0x100];
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, buf, sizeof buf);
        const uint32_t idx = c.rng.below(22);
        if (idx < 21) {
            const char* name = reinterpret_cast<const char*>(static_cast<uintptr_t>(*reinterpret_cast<const uint32_t*>(0x006575F0 + 12 * idx)));
            size_t n = strlen(name);
            if (n > 0xF0) n = 0xF0;
            memcpy(buf, name, n);
            buf[n] = 0;
            const uint32_t mode = c.rng.below(5);
            if (mode == 1) buf[c.rng.below((uint32_t)n + 1)] ^= (uint8_t)(1 + c.rng.below(255));      // one byte changed (maybe the terminator)
            else if (mode == 2 && n > 0) buf[c.rng.below((uint32_t)n)] = 0;                           // truncated: a prefix
            else if (mode == 3) { buf[n] = 'x'; buf[n + 1] = 0; }                                      // extended
        } else {
            buf[0xFF] = 0;
            if (c.rng.below(2)) buf[c.rng.below(4)] = 0;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(buf); }, [&] { return h2::impl::FUN_00505c30(buf, nullptr); });
    }
}
