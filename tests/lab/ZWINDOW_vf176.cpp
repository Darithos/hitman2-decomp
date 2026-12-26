// Differential test: ZWINDOW_vf176 (0x004C41B0) against the original code, with scripted parent chains that end at null or at `this`.
#include "lab.h"
#include "../../src/ui/ZWINDOW_vf176.cpp"

namespace {
void* g_r = nullptr;
// slot 181 of the object vf170 returns: the scripted start of the chain; slot 9 of a chain node: its link (kept at +0x38 by the test)
void* __fastcall Slot181(void* self, void*) { lab::rec(181, self); return g_r; }
void* __fastcall Slot9(void* self, void*) { lab::rec(9, self); return (void*)(uintptr_t)lab::get32(self, 0x38); }
} // namespace

LAB_TEST(0x004C41B0, 108, ZWINDOW_vf176) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C41B0;
    lab::MockVT vtThis, vtObj, vtNode;
    vtThis.set(170, (void*)&lab::MockPtr<170>::fn);
    vtThis.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtObj.set(181, (void*)&Slot181);
    vtObj.set(182, (void*)&lab::MockVoid<182, void*, uint32_t>::fn);
    vtNode.set(9, (void*)&Slot9);
    alignas(16) uint8_t self[0x40], obj[0x40], node[4][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(node, sizeof node);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, node, sizeof node);
        lab::putp(self, 0, vtThis.slot);
        lab::putp(obj, 0, vtObj.slot);
        const uint32_t len = 1 + c.rng.below(4);                   // a chain of 1..4 nodes ending at null or at `this`
        for (uint32_t k = 0; k < 4; ++k) {
            lab::putp(node[k], 0, vtNode.slot);
            lab::putp(node[k], 0x38, (k + 1 < len) ? (void*)node[k + 1] : (c.rng.below(3) == 0) ? (void*)self : nullptr);
        }
        const uint32_t m = c.rng.below(8);
        g_r = (m == 0) ? nullptr : (m == 1) ? (void*)self : (void*)node[0];
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZWINDOW_vf176(self, nullptr, a, b); });
    }
}
