// Differential test: FUN_0053e8a0 (0x0053E8A0, `ret 4`, ECX overwritten before it is read) against the original code. Pure function of its stack argument: random colours plus
// the boundary patterns (0, 0xFFFFFFFF, only alpha, only one colour byte, bytes that lose their low two bits). The original is called with a random ECX (the callers pass `this`
// there) to show that it is ignored; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_0053e8a0.cpp"

LAB_TEST(0x0053E8A0, 25, FUN_0053e8a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0053E8A0;
    lab::Scene sc;
    static const uint32_t special[] = {0u, 0xFFFFFFFFu, 0xFF000000u, 0x000000FFu, 0x0000FF00u, 0x00FF0000u, 0x00030303u, 0x01010101u, 0x80808080u, 0x00040404u};
    for (int i = 0; i < 3000; ++i) {
        const uint32_t a = (i < (int)(sizeof special / sizeof special[0])) ? special[i] : c.rng.u32();
        void* ecx = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, a); }, [&] { return h2::impl::FUN_0053e8a0(ecx, nullptr, a); });
    }
}
