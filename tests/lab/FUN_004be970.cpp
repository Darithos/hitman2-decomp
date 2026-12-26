// Differential test: FUN_004be970 (0x004BE970, `mov eax,ecx ; mov ecx,[esp+4] ; mov [eax],ecx ; ret 4`) against the original code. No call: random object bytes and a random
// argument; the written dword (post-state of the object block) and the full EAX (= this) are compared.
#include "lab.h"
#include "../../src/engine/FUN_004be970.cpp"

LAB_TEST(0x004BE970, 11, FUN_004be970) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BE970;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_004be970(self, nullptr, a); });
    }
}
