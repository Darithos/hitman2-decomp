// Differential test: ZActionMap_GetActionBase (0x0040A2D0, __thiscall, one stack argument, RET 4) against the original code. The list at this+0x1D (null in 1/6 of the cases) has a mock vtable: slot 18 fills
// the 12-byte iterator, slot 20 refills it (first dword zero a third of the time) and returns one of four node blocks or zero; each node's +8 is zero or points at one of five NUL-terminated strings (short
// strings over a 3-letter alphabet so that equal, prefix and different pairs all occur, including the empty string). `name` is null in 1/6 of the cases, else one of the strings. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/ZActionMap_GetActionBase.cpp"

namespace {
alignas(16) uint8_t g_gbNodes[4][0x10];
alignas(16) char g_gbStr[6][8];
uint32_t Hash12(void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    return h;
}
uint32_t __fastcall GB_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall GB_En20(void* self, void*, void* buf) {
    lab::rec(20, self, Hash12(buf));
    const uint32_t z = lab::ret32();
    lab::put32(buf, 0, (z % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(buf, 4, lab::ret32());
    lab::put32(buf, 8, lab::ret32());
    const uint32_t r = lab::ret32();
    return (r % 5 == 0) ? 0u : (uint32_t)(uintptr_t)g_gbNodes[(r >> 3) & 3];
}
} // namespace

LAB_TEST(0x0040A2D0, 172, ZActionMap_GetActionBase) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0040A2D0;
    lab::MockVT vtE;
    vtE.set(18, (void*)&GB_En18);
    vtE.set(20, (void*)&GB_En20);
    alignas(16) uint8_t self[0x40], en[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    sc.add(g_gbNodes[0], sizeof g_gbNodes);
    sc.add((uint8_t*)g_gbStr[0], sizeof g_gbStr);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::fill(c.rng, g_gbNodes[0], sizeof g_gbNodes);
        for (int s = 0; s < 6; ++s) {
            const uint32_t len = c.rng.below(4);
            for (uint32_t k = 0; k < 8; ++k) g_gbStr[s][k] = k < len ? (char)('a' + c.rng.below(3)) : '\0';
        }
        for (int n = 0; n < 4; ++n) {
            if (c.rng.below(4) == 0) lab::put32(g_gbNodes[n], 8, 0u);
            else lab::putp(g_gbNodes[n], 8, g_gbStr[c.rng.below(6)]);
        }
        lab::putp(en, 0, vtE.slot);
        lab::putp(self, 0x1D, c.rng.below(6) == 0 ? nullptr : (void*)en);
        const char* const name = c.rng.below(6) == 0 ? nullptr : g_gbStr[c.rng.below(6)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZActionMap_GetActionBase(self, nullptr, name); });
    }
}
