// Differential test: FUN_00418f60 (0x00418F60) against the original code: `mov byte ptr [ecx+0x54],1 ; ret`. The object is random (the byte at +0x54 also 0 / 1 / 0xFF
// before the call); the post-state shows the single byte written. EAX is never written: the original is entered with a chosen EAX (lab::EaxThunk), the same value is passed
// as `entryEax`, full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00418f60.cpp"

LAB_TEST(0x00418F60, 5, FUN_00418f60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00418F60);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint8_t pre[] = {0u, 1u, 0xFFu};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i % 5 == 0) self[0x54] = pre[(i / 5) % 3];
        const uint32_t k = c.rng.u32();                             // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00418f60(self, k); });
    }
}
