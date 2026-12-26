// Differential test: ZWINGROUP_vf170 (0x004B9180) against the original code, with mock vtables for this and its parent.
#include "lab.h"
#include "../../src/ui/ZWINGROUP_vf170.cpp"

namespace {
void* g_a = nullptr;
void* g_x = nullptr;
void* g_y = nullptr;
// slot 9 of this: the parent (never null); slot 170 of the parent: some object or null
void* __fastcall Slot9(void* self, void*) { lab::rec(9, self); return g_a; }
void* __fastcall Slot170(void* self, void*) { lab::rec(170, self); const uint32_t r = lab::ret32() % 3; return (r == 0) ? nullptr : (r == 1) ? g_x : g_y; }
} // namespace

LAB_TEST(0x004B9180, 85, ZWINGROUP_vf170) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B9180;
    lab::MockVT vtThis, vtParent;
    vtThis.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtThis.set(9, (void*)&Slot9);
    vtParent.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtParent.set(170, (void*)&Slot170);
    alignas(16) uint8_t self[0x80], parent[0x40], x[0x20], y[0x20];
    g_a = parent;
    g_x = x;
    g_y = y;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parent, sizeof parent);
    sc.add(x, sizeof x);
    sc.add(y, sizeof y);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, parent, sizeof parent);
        lab::fill(c.rng, x, sizeof x);
        lab::fill(c.rng, y, sizeof y);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(parent, 0, vtParent.slot);
        if (c.rng.below(3) != 0) lab::put32(self, 0x5C, 0);        // usually not cached yet
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZWINGROUP_vf170(self, nullptr); });
    }
}
