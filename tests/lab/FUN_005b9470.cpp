// Differential test: FUN_005b9470 (0x005B9470, __thiscall, one stack argument `size`, RET 4) against the original code. No calls, no globals. The object (0x20 bytes) holds the table
// pointer [0] and the record count [8]; the table (8 records of start/length, separate block) points its starts into a 0x200-byte heap block (the header dword is stored at the start of the
// chosen block). Driven: size 0, count 0, no fitting record, first fit with remainder < 8 (loop break, remainder merged), best fit among several, exact fit (record removed: both the
// "last record is the chosen one" and the "move the last record into the hole" paths), a huge request. EAX compared in full; table, heap and object are compared after the call.
#include "lab.h"
#include "../../src/engine/FUN_005b9470.cpp"

LAB_TEST(0x005B9470, 156, FUN_005b9470) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B9470;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t tab[0x40];
    alignas(16) uint8_t heap[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    sc.add(heap, sizeof heap);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        lab::fill(c.rng, heap, sizeof heap);
        uint32_t size;
        switch (c.rng.below(8)) {
            case 0: size = 0; break;
            case 1: size = c.rng.u32(); break;
            default: size = 1 + c.rng.below(60); break;
        }
        const uint32_t need = (size + 7) & ~3u;
        uint32_t n = c.rng.below(10) == 0 ? 0 : 1 + c.rng.below(8);
        for (uint32_t r = 0; r < 8; ++r) {
            lab::put32(tab, r * 8, (uint32_t)(uintptr_t)heap + 4 * c.rng.below(100));
            uint32_t len;
            switch (c.rng.below(6)) {
                case 0: len = need; break;                          // exact fit
                case 1: len = need + c.rng.below(12); break;        // remainder around 8
                case 2: len = need + 8 + c.rng.below(40); break;    // comfortable fit
                case 3: len = need - (need ? 1 : 0); break;         // just too small
                case 4: len = c.rng.below(200); break;
                default: len = c.rng.u32(); break;
            }
            lab::put32(tab, r * 8 + 4, len);
        }
        lab::putp(self, 0, tab);
        lab::put32(self, 8, n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, size); }, [&] { return h2::impl::FUN_005b9470(self, nullptr, size); });
    }
}
