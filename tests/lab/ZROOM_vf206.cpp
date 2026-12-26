// Differential test: ZROOM_vf206 (0x0044EF30) against the original code, called through lab::EaxThunk so the caller's EAX at entry is chosen per case (the original returns it
// untouched when this->0x97 is null). The full 32-bit EAX is compared on every path. Mocks (lab v2):
//   child (the object at this->0x97): vtable slot 15 (1 arg; sometimes swaps this->0x97 to another VALID child), slot 5 (no args; zero about 3/4 of the time; sometimes zeroes or swaps
//     this->0x97, so the re-reads after it are checked), slot 0 (1 arg: the destructor with delete flag 1)
//   rooms: slot 115 (1 arg; AL scripted, upper bits junk; sometimes rewrites this->0x97 so the re-read after the call is checked), slot 9 (no args; returns the next room of an acyclic chain
//     stored in the test field at +0xB0, so `this` really changes between the iterations of the last loop)
//   direct calls: 0x00429240 (__thiscall, no args, full EAX tested; returns 0 for a null `this` so the walk over the +0x60 chain never dereferences null) and
//     0x005BBFA0 (__thiscall(this->0x08, 0, 0x400000), RET 8).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZROOM_vf206.cpp"

namespace {
uint8_t* g_room0 = nullptr;
uint8_t* g_child[3];

void swapChild(uint32_t r) { lab::putp(g_room0, 0x97, g_child[r % 3]); }

uint32_t __fastcall Slot15(void* self, void*, uint32_t a) {
    lab::rec(15, self, a);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0) swapChild(r >> 8);                                             // never to null: the original has no null test before slot 5
    return lab::ret32();
}
uint32_t __fastcall Slot5(void* self, void*) {
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    switch ((r >> 8) & 7u) {
        case 0: lab::put32(g_room0, 0x97, 0); break;                                   // child vanished: the second null test takes the branch
        case 1: swapChild(r >> 12); break;
        default: break;
    }
    return ((r >> 4) & 3u) == 0 ? (r | 4u) : 0u;                                      // non-zero about 1/4 of the time
}
uint32_t __fastcall Slot115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    const uint32_t r = lab::ret32();
    if ((r & 0x30000u) == 0) lab::put32(self, 0x97, lab::ret32() | 0x100u);           // the field the original reads right after this call
    switch (r & 3u) {
        case 0:  return r & 0xFFFFFF00u;                                              // AL == 0
        case 1:  return (r & 0xFFFFFF00u) | 1u;
        default: return (r & 0xFFFFFF00u) | (r >> 24) | 0x10u;                       // AL != 0
    }
}
uint32_t __fastcall Slot9(void* self, void*) {
    lab::rec(9, self);
    (void)lab::ret32();
    return lab::get32(self, 0xB0);
}
uint32_t __fastcall Mock429240(void* self, void*) {
    lab::rec(0x00429240, self);
    const uint32_t r = lab::ret32();
    if (self == nullptr) return 0;
    return (r % 3 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x0044EF30, 174, ZROOM_vf206) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0044EF30);
    const Fn original = th.as<Fn>();
    lab::MockVT roomVt, childVt;
    roomVt.set(115, (void*)&Slot115);
    roomVt.set(9, (void*)&Slot9);
    childVt.set(15, (void*)&Slot15);
    childVt.set(5, (void*)&Slot5);
    childVt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00429240, (void*)&Mock429240);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0044EF7A, 0x0044EF91, 0x0044EFC7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t room[4][0xC0], owner[4][0x40], child[3][0x40], node[6][0x70];
    g_room0 = room[0];
    for (int k = 0; k < 3; ++k) g_child[k] = child[k];
    lab::Scene sc;
    for (auto& b : room) sc.add(b, sizeof b);
    for (auto& b : owner) sc.add(b, sizeof b);
    for (auto& b : child) sc.add(b, sizeof b);
    for (auto& b : node) sc.add(b, sizeof b);
    for (int i = 0; i < 8000; ++i) {
        for (auto& b : room) lab::fill(c.rng, b, sizeof b);
        for (auto& b : owner) lab::fill(c.rng, b, sizeof b);
        for (auto& b : child) lab::fill(c.rng, b, sizeof b);
        for (auto& b : node) lab::fill(c.rng, b, sizeof b);
        for (int k = 0; k < 4; ++k) {
            lab::putp(room[k], 0, roomVt.slot);
            lab::putp(room[k], 0x8, owner[k]);
            lab::put32(room[k], 0xB0, k < 3 && c.rng.below(5) != 0 ? (uint32_t)(uintptr_t)room[k + 1] : 0u);   // acyclic chain of `this` objects
            if (k > 0 && c.rng.below(3) != 0) lab::put32(room[k], 0x97, 0);                                   // later rooms: usually no child, so the loop goes on
        }
        for (int k = 0; k < 3; ++k) lab::putp(child[k], 0, childVt.slot);
        for (int k = 0; k < 6; ++k) {                                                                          // acyclic +0x60 chain of nodes, flags with / without 0x400000
            lab::put32(node[k], 0x60, k < 5 && c.rng.below(6) != 0 ? (uint32_t)(uintptr_t)node[k + 1] : 0u);
            if (c.rng.below(3) == 0) lab::put32(node[k], 0x3C, lab::get32(node[k], 0x3C) | 0x400000u);
            else if (c.rng.below(2) == 0) lab::put32(node[k], 0x3C, lab::get32(node[k], 0x3C) & ~0x400000u);
        }
        lab::put32(room[0], 0x97, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)child[c.rng.below(3)]);
        lab::put32(room[0], 0x50, c.rng.below(8) == 0 ? 0u : (uint32_t)(uintptr_t)node[c.rng.below(6)]);
        const uint32_t a1 = c.rng.u32();
        const uint32_t k = c.rng.u32();                                                                        // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(room[0], a1); }, [&] { return h2::impl::ZROOM_vf206(room[0], k, a1); });
    }
}
