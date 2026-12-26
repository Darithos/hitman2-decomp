// Differential test: ZAllocMany_vf106 (0x00460460) against the original code.
//   0x00460370  direct call, __thiscall(this, parent, 0, 0), RET 12: mocked; returns 0 about a quarter of the time, otherwise the address of the element block `elem`
//               (a pointer the original dereferences) -- EAX is compared in full, it is this value.
//   parent vtable: slot 155 (3 stack dwords)      elem vtable: slot 30 (2 stack dwords = a2, a3 of the original, in that order), slot 12 (no stack args), slot 74 (3 stack dwords)
// The slot-12 mock has side effects like a real method could: it rewrites the vtable pointer of `elem` (the original must re-read it before the slot-74 call) and the word
// at this+0x70 (the original must read it after slot 12); the word is zero-extended into the first argument of slot 74, the bytes above it are random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf106.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];
alignas(16) uint8_t g_elem[0x80];
lab::MockVT* g_altVt = nullptr;

uint32_t __fastcall ZAllocMany_vf106_M460370(void* self, void*, void* parent, uint32_t a, uint32_t b) {
    lab::rec(0x00460370, self, parent, a, b);
    return (lab::ret32() & 3) ? (uint32_t)(uintptr_t)g_elem : 0u;
}
void __fastcall ZAllocMany_vf106_Slot12(void* self, void*) {
    lab::rec(12, self);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(self, 0, g_altVt->slot);                                  // swap the vtable of elem: slot 74 of the new one logs a different id
    if (r & 2) lab::put32(g_self, 0x70, (lab::get32(g_self, 0x70) & 0xFFFF0000u) | (r >> 16));   // change the word at this+0x70
}
}

LAB_TEST(0x00460460, 93, ZAllocMany_vf106) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);   // RET 0x1C
    const Fn original = (Fn)0x00460460;
    lab::MockVT vtElem, vtAlt, vtParent;
    vtElem.set(30, (void*)&lab::MockVoid<30, uint32_t, uint32_t>::fn);
    vtElem.set(12, (void*)&ZAllocMany_vf106_Slot12);
    vtElem.set(74, (void*)&lab::MockVoid<74, uint32_t, uint32_t, uint32_t>::fn);
    vtAlt.set(30, (void*)&lab::MockVoid<30, uint32_t, uint32_t>::fn);
    vtAlt.set(12, (void*)&ZAllocMany_vf106_Slot12);
    vtAlt.set(74, (void*)&lab::MockVoid<0x4A0, uint32_t, uint32_t, uint32_t>::fn);
    vtParent.set(155, (void*)&lab::MockVoid<155, void*, uint32_t, uint32_t>::fn);
    g_altVt = &vtAlt;
    lab::CallMocks cm;
    cm.mock(0x00460370, (void*)&ZAllocMany_vf106_M460370);
    cm.sites({0x0046046E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t parent[0x80];
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_elem, sizeof g_elem);
    sc.add(parent, sizeof parent);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_elem, sizeof g_elem);
        lab::fill(c.rng, parent, sizeof parent);
        lab::putp(g_elem, 0, vtElem.slot);
        lab::putp(parent, 0, vtParent.slot);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32(), a7 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, parent, a2, a3, a4, a5, a6, a7); },
                  [&] { return h2::impl::ZAllocMany_vf106(g_self, nullptr, parent, a2, a3, a4, a5, a6, a7); });
    }
}
