// Differential test: FUN_005bdbc0 (0x005BDBC0): this->0x54 -> +0x10 -> byte +0x18, bit 0; EAX = 1 or 0 (full EAX compared). Every depth is cut short in turn; the flag byte takes the values
// 0, 1, 0xFE (bit 0 clear, others set), 0xFF.
#include "lab.h"
#include "../../src/engine/FUN_005bdbc0.cpp"

LAB_TEST(0x005BDBC0, 29, FUN_005bdbc0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BDBC0;
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t a[0x40];
    alignas(16) uint8_t b[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::putp(self, 0x54, a);
        lab::putp(a, 0x10, b);
        switch (c.rng.below(8)) {
            case 0: lab::put32(self, 0x54, 0); break;
            case 1: lab::put32(a, 0x10, 0); break;
            case 2: b[0x18] = 0; break;
            case 3: b[0x18] = 1; break;
            case 4: b[0x18] = 0xFE; break;
            case 5: b[0x18] = 0xFF; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005bdbc0(self, nullptr); });
    }
}
