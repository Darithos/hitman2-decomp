// Differential test: CHM2Button_vf213 (0x00533DC0) against the original code: three chained virtual getters (vf0, vf170, vf203; no stack arguments, each result is the next receiver), then a
// jump-table switch on (a1 - 1) (RET 4) that returns a dword field of the third object.
//   All objects (this and a pool of four result objects) share one MockVT: slot 0 is a plain mock returning a pool object (never a pass-through: the original enters it with EAX = this's vtable
//   pointer, which is not an object, and the real targets in the CHM2Button hierarchy always write EAX); slots 170 and 203 are NAKED mocks that log ECX and their entry EAX (= the receiver
//   object) and return that entry EAX unchanged about a third of the time (a target that returns without writing EAX, which hands the receiver back), else a pool object. If the
//   reimplementation did not enter those calls with EAX = the receiver object, the next receiver would differ and the field read / call log would differ.
//   Every a1 from -8 to 45 is driven (all 6 table targets and the default; the three calls happen for every value), then random values. The compared EAX is a random field of the pool
//   object or 0xFFFF9988.
#include "lab.h"
#include "../../src/ui/CHM2Button_vf213.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_pool[4][0xA0];
uint32_t __cdecl H170(void* self, uint32_t eaxIn) {
    lab::rec(170u, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? eaxIn : (uint32_t)(uintptr_t)g_pool[(r >> 4) & 3];
}
uint32_t __cdecl H203(void* self, uint32_t eaxIn) {
    lab::rec(203u, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? eaxIn : (uint32_t)(uintptr_t)g_pool[(r >> 4) & 3];
}
__declspec(naked) void Mock170() {
    __asm {
        push eax
        push ecx
        call H170
        add  esp, 8
        ret
    }
}
__declspec(naked) void Mock203() {
    __asm {
        push eax
        push ecx
        call H203
        add  esp, 8
        ret
    }
}
void* __fastcall Mock0(void* self, void*) {
    lab::rec(0u, self);
    return g_pool[lab::ret32() & 3];
}
} // namespace

LAB_TEST(0x00533DC0, 110, CHM2Button_vf213) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00533DC0;
    lab::MockVT vt;
    vt.set(0, (void*)&Mock0);
    vt.set(170, (void*)&Mock170);
    vt.set(203, (void*)&Mock203);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (auto& p : g_pool) sc.add(p, sizeof p);
    static const uint32_t kX[] = {0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0x20u, 0x21u, 0x1Fu, 0x100u, 0xFFFFFF00u, 0x40000000u};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        for (auto& p : g_pool) { lab::fill(c.rng, p, sizeof p); lab::putp(p, 0, vt.slot); }
        lab::putp(g_self, 0, vt.slot);
        uint32_t a1;
        if (i < 54 * 8) a1 = (uint32_t)((i % 54) - 8);
        else if (i & 1) a1 = c.rng.u32();
        else a1 = kX[c.rng.below(sizeof kX / sizeof kX[0])] + (c.rng.below(3) - 1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1); }, [&] { return h2::impl::CHM2Button_vf213(g_self, nullptr, a1); });
    }
}
