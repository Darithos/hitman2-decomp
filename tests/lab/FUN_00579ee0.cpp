// Differential test: FUN_00579ee0 (0x00579EE0, `mov eax,0x00695F84 ; ret`) against the original code: EAX = the address 0x00695F84 in full for any ECX/EDX (never read). The original is called
// with a random ECX; a preloaded EAX cannot leak (the function writes all of EAX).
#include "lab.h"
#include "../../src/engine/FUN_00579ee0.cpp"

LAB_TEST(0x00579EE0, 6, FUN_00579ee0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00579EE0;
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_00579ee0(ecxv, nullptr); });
    }
}
