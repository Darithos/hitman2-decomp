// Differential test: ZGROUP_vf154 (0x00440250) against the original code, over scripted chains of 0..5 nodes.
#include "lab.h"
#include "../../src/engine/ZGROUP_vf154.cpp"

namespace {
// slot 9: the next object of the chain, kept at +0x38 of each node by the test
void* __fastcall Slot9(void* self, void*) { lab::rec(9, self); return (void*)(uintptr_t)lab::get32(self, 0x38); }
} // namespace

LAB_TEST(0x00440250, 28, ZGROUP_vf154) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00440250;
    lab::MockVT vt;
    vt.set(9, (void*)&Slot9);
    alignas(16) uint8_t node[5][0x40];
    lab::Scene sc;
    sc.add(node, sizeof node);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, node, sizeof node);
        const uint32_t len = c.rng.below(6);                       // 0..5 nodes; 0 = a null `this`
        for (uint32_t k = 0; k < 5; ++k) {
            lab::putp(node[k], 0, vt.slot);
            lab::putp(node[k], 0x38, (k + 1 < len) ? (void*)node[k + 1] : nullptr);
        }
        void* head = (len == 0) ? nullptr : (void*)node[0];
        // a null `this` leaves the caller's EAX (undefined): compare the result only for a real chain
        lab::Both(c, sc, c.rng.u32(), [&] { const uint32_t r = original(head); return head ? r : 0u; },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZGROUP_vf154(head, nullptr); });
    }
}
