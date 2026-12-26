// Differential test: FUN_005ec440 (0x005EC440) against the original code (`mov eax,[ecx+0x4B8C] ; ret`, __thiscall, no argument, plain RET). The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005ec440.cpp"

LAB_TEST(0x005EC440, 7, FUN_005ec440) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EC440;
    alignas(16) static uint8_t self[0x4C00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ec440(self, nullptr); });
    }
}
