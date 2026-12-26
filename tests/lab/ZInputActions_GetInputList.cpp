// Differential test: ZInputActions_GetInputList (0x004090C0) against the original code. Global fixture: the 16-byte-entry table at 0x006820C8 declared over 16 entries; each iteration makes
// n valid entries (non-zero first dword) ended by a zero first dword (n = 0 included), and asks for an index below n, == n, above n, and huge. Full EAX compared.
#include "lab.h"
#include "../../src/engine/ZInputActions_GetInputList.cpp"

LAB_TEST(0x004090C0, 56, ZInputActions_GetInputList) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004090C0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006820C8, 0x100);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        const uint32_t n = c.rng.below(8) == 0 ? 0u : c.rng.below(15);                  // entry n is the zero terminator (n <= 14 keeps every read inside the 16 entries)
        for (uint32_t e = 0; e < 16; ++e) {
            uint32_t v = c.rng.u32();
            if (v == 0) v = 1;
            sc.setG<uint32_t>(0x006820C8 + 16 * e, e < n ? v : 0u);
        }
        uint32_t arg;
        switch (c.rng.below(6)) {
            case 0: arg = n; break;
            case 1: arg = n ? n - 1 : 0; break;
            case 2: arg = n + 1; break;
            case 3: arg = 0xFFFFFFFFu; break;
            case 4: arg = c.rng.u32(); break;
            default: arg = c.rng.below(16); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZInputActions_GetInputList(self, nullptr, arg); });
    }
}
