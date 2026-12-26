// Differential test: FUN_00417830 (0x00417830, __thiscall, two stack args, RET 8, entryEax on the first path). Mock vtable of this: slot 15 returns an object or null (MockPtr), slot 16 is a NAKED
// pass-through (logs entry EAX / arg, sometimes returns EAX untouched / only AL); the objects have slot 3 (no args, MockVoid) and a word at +8 that is 0 or not. The slot cell *a is non-zero
// in a quarter of the cases; b is null, "" or a name. The original is entered through lab::EaxThunk; full EAX compared, *a compared as post-state.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00417830.cpp"

namespace {
uint32_t __cdecl H16(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(16, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M16() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H16
                                       add  esp, 12
                                       ret  4 } }
} // namespace

LAB_TEST(0x00417830, 75, FUN_00417830) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*, const char*);
    lab::EaxThunk th(0x00417830);
    const Fn original = th.as<Fn>();
    lab::MockVT vt, ovt;
    vt.set(15, (void*)&lab::MockPtr<15, const char*>::fn);
    vt.set(16, (void*)&M16);
    ovt.set(3, (void*)&lab::MockVoid<3>::fn);
    alignas(16) uint8_t self[0x20], cell[8], o1[0x20], o2[0x20];
    char name[8] = "ab", empty[2] = "";
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cell, sizeof cell);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sc.add(name, sizeof name);
    sc.add(empty, sizeof empty);
    lab::g_retPtrs = {o1, o2, nullptr};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cell, sizeof cell);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::putp(self, 0, vt.slot);
        lab::putp(o1, 0, ovt.slot);
        lab::putp(o2, 0, ovt.slot);
        if (c.rng.below(2)) lab::put32(o1, 8, 0);
        if (c.rng.below(2)) lab::put32(o2, 8, 0);
        if (c.rng.below(4) != 0) lab::put32(cell, 0, 0);
        const char* b = nullptr;
        switch (c.rng.below(3)) { case 0: b = nullptr; break; case 1: b = empty; break; default: b = name; break; }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, reinterpret_cast<uint32_t*>(cell), b); }, [&] { return h2::impl::FUN_00417830(self, k, reinterpret_cast<uint32_t*>(cell), b); });
    }
    lab::g_retPtrs.clear();
}
