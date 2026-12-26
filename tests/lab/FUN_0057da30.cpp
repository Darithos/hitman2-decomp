// Differential test: FUN_0057da30 (0x0057DA30, 6 bytes, `mov eax,0x00695F7C ; ret`): the full EAX is compared for random ECX / EDX (neither is read), the stack is untouched.
#include "lab.h"
#include "../../src/engine/FUN_0057da30.cpp"

LAB_TEST(0x0057DA30, 6, FUN_0057da30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0057DA30;
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        void* const self = (i & 1) ? (void*)obj : (void*)(uintptr_t)c.rng.u32();      // ECX is never read: even a wild value is fine
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0057da30(self, nullptr); });
    }
}
