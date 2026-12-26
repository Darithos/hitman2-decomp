// Differential test: FUN_0046de50 (0x0046DE50, __thiscall, two stack arguments, RET 8) against the original code. `this+0x5A` holds a pointer to a 16-byte-element array; g_pSysInterface
// (0x006A8C64) is a pointer global to a block whose dword +0x38 is copied into elem[index].+4 unless that field IS sys+0x38 (the alias path: the array is placed so that
// array + index*16 + 4 == sys + 0x38, in the same block). A third case makes the store to elem.+0xC overwrite the array pointer itself (`this+0x5A`), which the original RE-READS.
// EAX (= &elem.+4) is compared in full; the array, the system block, `this` and the global are compared afterwards.
#include "lab.h"
#include "../../src/engine/FUN_0046de50.cpp"

LAB_TEST(0x0046DE50, 47, FUN_0046de50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046DE50;
    alignas(16) uint8_t self[0x100], arr[0x140], sys[0x100], scratch[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sc.add(scratch, sizeof scratch);
    sc.globalPtr(0x006A8C64, sys, sizeof sys);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, sys, sizeof sys);
        lab::fill(c.rng, scratch, sizeof scratch);
        uint32_t index = c.rng.below(8), value = c.rng.u32();
        switch (c.rng.below(5)) {
            case 0: {                                                   // alias: elem.+4 == sys+0x38 (array inside the system block)
                index = c.rng.below(3);
                const uintptr_t base = (uintptr_t)sys + 0x38 - 4 - (index << 4);
                lab::put32(self, 0x5A, (uint32_t)base);
                break;
            }
            case 1: {                                                   // the store at elem.+0xC overwrites this+0x5A: the original re-reads it
                lab::put32(self, 0x5A, (uint32_t)((uintptr_t)self + 0x5A - 0xC));
                index = 0;
                value = (uint32_t)((uintptr_t)scratch + 0x10 - 4);       // the new array pointer: the re-read gives elem.+4 = scratch+0x10, inside a block of the Scene
                break;
            }
            default:
                lab::put32(self, 0x5A, (uint32_t)(uintptr_t)arr);
                break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index, value); }, [&] { return h2::impl::FUN_0046de50(self, nullptr, index, value); });
    }
}
