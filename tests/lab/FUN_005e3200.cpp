// Differential test: FUN_005e3200 (0x005E3200, __thiscall (this, out), RET 4): *out = *(uint32_t*)(*(void**)this + 5); EAX = out. Unaligned +5 field. The out pointer sometimes aliases the source
// (out == node+5, node+4, node+8) or `this` itself (the value is read before the store), otherwise a separate block. EAX and every block are compared.
#include "lab.h"
#include "../../src/engine/FUN_005e3200.cpp"

LAB_TEST(0x005E3200, 14, FUN_005e3200) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005E3200;
    alignas(16) uint8_t self[0x20], node[0x20], dst[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, dst, sizeof dst);
        lab::putp(self, 0, node);
        void* out = dst + 3;
        switch (c.rng.below(6)) {
            case 0: out = node + 5; break;
            case 1: out = node + 4; break;
            case 2: out = node + 8; break;
            case 3: out = self; break;
            case 4: out = self + 1; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005e3200(self, nullptr, out); });
    }
}
