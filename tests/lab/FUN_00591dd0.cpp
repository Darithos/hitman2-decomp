// Differential test: FUN_00591dd0 (0x00591DD0, thiscall, RET 4): it = pointer argument; [it] += 8; if ([it] == [this] + [this+8]*8) [it] = [this]; EAX = it.
// Cases: random; the wrap case ([it] + 8 == end, for random and for large counts so the 32-bit wrap of `lea` is covered); `it` aliasing this (it == this, it == this+8) so the order of the
// store of [it] and the reads of [this], [this+8] matters.
#include "lab.h"
#include "../../src/engine/FUN_00591dd0.cpp"

LAB_TEST(0x00591DD0, 32, FUN_00591dd0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00591DD0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t itb[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(itb, sizeof itb);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, itb, sizeof itb);
        uint32_t it = (uint32_t)(uintptr_t)itb;
        switch (i % 8) {
            case 0: {                                           // wrap: [it]+8 == base + n*8
                const uint32_t base = lab::get32(self, 0), n = lab::get32(self, 8);
                lab::put32(itb, 0, base + n * 8u - 8u);
                break;
            }
            case 1: {                                           // wrap with a small count
                const uint32_t n = c.rng.below(5);
                lab::put32(self, 8, n);
                lab::put32(itb, 0, lab::get32(self, 0) + n * 8u - 8u);
                break;
            }
            case 2: it = (uint32_t)(uintptr_t)self; break;      // it aliases this: [it] is [this]
            case 3: {                                           // it aliases this+8 (the count): the store changes n before it is read
                it = (uint32_t)(uintptr_t)self + 8;
                break;
            }
            case 4: {                                           // alias where the new [this] makes the comparison true: [this] += 8 then [this] == [this] + n*8 with n == 0
                it = (uint32_t)(uintptr_t)self;
                lab::put32(self, 8, 0);
                break;
            }
            case 5: {                                           // it aliases this+8, wrap through the changed count: base + (n+8)*8 == n+8  is rarely true, force with base
                it = (uint32_t)(uintptr_t)self + 8;
                const uint32_t n = lab::get32(self, 8);
                lab::put32(self, 0, (n + 8u) - (n + 8u) * 8u);
                break;
            }
            case 6: lab::put32(itb, 0, 0xFFFFFFF8u); break;     // [it]+8 wraps to 0
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, it); }, [&] { return h2::impl::FUN_00591dd0(self, nullptr, it); });
    }
}
