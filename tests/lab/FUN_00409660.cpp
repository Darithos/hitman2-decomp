// Differential test: FUN_00409660 (0x00409660, __thiscall, one stack argument (a flag byte), RET 4, entryEax on the this+0x25 == 0 path) against the original code. The enumerator at this+0x25 (null in 1/4 of the
// cases) has a mock vtable (slot 18 fills the 12-byte iterator, slot 20 refills it, first dword zero a third of the time, and returns a record id 0..3); 0x00409AE0 (__thiscall, plain RET) returns a block whose
// +0x15 owner has the 10-byte record table at +4; each record id has a list of 0..3 nodes ([node] -> {kind (0 about half), owner}, [node+5] = next); the owner is `this` about half of the time, else a
// pool block; the weight dword at owner+0x19 is random (negative values drive `sar`). The flag byte is zero / non-zero. Post-state (owners' weights) and the full EAX are compared; the original is entered
// through lab::EaxThunk with the same K as entryEax.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00409660.cpp"

namespace {
alignas(16) uint8_t g_96A[0x40];
alignas(16) uint8_t g_96Node[12][0x10];
alignas(16) uint8_t g_96Rec[12][0x10];
alignas(16) uint8_t g_96Own[4][0x40];
void* __fastcall K96_AE0(void* self, void*) { lab::rec(0x00409AE0, self); return g_96A; }
uint32_t Hash12(void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    return h;
}
uint32_t __fastcall K96_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall K96_En20(void* self, void*, void* buf) {
    lab::rec(20, self, Hash12(buf));
    const uint32_t z = lab::ret32();
    lab::put32(buf, 0, (z % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(buf, 4, lab::ret32());
    lab::put32(buf, 8, lab::ret32());
    return lab::ret32() % 4u;
}
} // namespace

LAB_TEST(0x00409660, 169, FUN_00409660) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00409660);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00409AE0, (void*)&K96_AE0);
    cm.sites({0x004096A2});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtE;
    vtE.set(18, (void*)&K96_En18);
    vtE.set(20, (void*)&K96_En20);
    alignas(16) uint8_t self[0x80], en[0x40], objB[0x40], tab[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    sc.add(objB, sizeof objB);
    sc.add(tab, sizeof tab);
    sc.add(g_96A, sizeof g_96A);
    sc.add(g_96Node[0], sizeof g_96Node);
    sc.add(g_96Rec[0], sizeof g_96Rec);
    sc.add(g_96Own[0], sizeof g_96Own);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, tab, sizeof tab);
        lab::fill(c.rng, g_96A, sizeof g_96A);
        lab::fill(c.rng, g_96Node[0], sizeof g_96Node);
        lab::fill(c.rng, g_96Rec[0], sizeof g_96Rec);
        lab::fill(c.rng, g_96Own[0], sizeof g_96Own);
        lab::putp(en, 0, vtE.slot);
        lab::putp(g_96A, 0x15, objB);
        lab::putp(objB, 4, tab);
        int next = 0;
        for (int id = 0; id < 4; ++id) {
            const int len = (int)c.rng.below(4);
            uint8_t* prev = nullptr;
            for (int k = 0; k < len; ++k) {
                uint8_t* const n = g_96Node[next];
                uint8_t* const r = g_96Rec[next];
                ++next;
                lab::put32(r, 0, c.rng.below(2) ? 0u : 1u + c.rng.below(3));
                lab::putp(r, 4, c.rng.below(2) ? (void*)self : (void*)g_96Own[c.rng.below(4)]);
                lab::putp(n, 0, r);
                lab::put32(n, 5, 0u);
                if (prev) lab::putp(prev, 5, n); else lab::putp(tab, id * 10 + 4, n);
                prev = n;
            }
            if (len == 0) lab::put32(tab, id * 10 + 4, 0u);
        }
        lab::putp(self, 0x25, c.rng.below(4) == 0 ? nullptr : (void*)en);
        const uint32_t a1 = c.rng.below(2) ? 0u : (c.rng.u32() | 1u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00409660(self, k, a1); });
    }
}
