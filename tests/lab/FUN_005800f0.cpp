// Differential test: FUN_005800f0 (0x005800F0, `mov eax,0x00695F70 ; ret`) against the original code: EAX = the address 0x00695F70 in full for any ECX/EDX (never read). The original is called
// with a random ECX; a preloaded EAX cannot leak (the function writes all of EAX).
#include "lab.h"
#include "../../src/engine/FUN_005800f0.cpp"

LAB_TEST(0x005800F0, 6, FUN_005800f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005800F0;
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_005800f0(ecxv, nullptr); });
    }
}
