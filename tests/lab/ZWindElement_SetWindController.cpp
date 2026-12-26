// Differential test: ZWindElement_SetWindController (0x004B1390, `mov eax,[esp+4] ; mov edx,[esp+8] ; mov [ecx+0x72],eax ; mov [ecx+0x76],edx ; ret 8`) against the original code. The result is
// the first argument in all of EAX; this+0x72 and this+0x76 (unaligned dwords, overlapping neighbours stay intact) are in the post-state.
#include "lab.h"
#include "../../src/engine/ZWindElement_SetWindController.cpp"

LAB_TEST(0x004B1390, 17, ZWindElement_SetWindController) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B1390;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZWindElement_SetWindController(self, nullptr, a, b); });
    }
}
