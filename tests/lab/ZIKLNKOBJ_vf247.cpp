// Differential test: ZIKLNKOBJ_vf247 (0x00470830) against the original code. EAX can be the CALLER's EAX (no link list), so the original is called through lab::EaxThunk (random K per case)
// and K is passed as `entryEax`; the full EAX is compared (entryEax path, count == 0 -> 0, 0x00472270's result).
//   Some list mock methods swap this+0x1F1 to a second list object (same vtable) so every re-read of the field is observable.
//   The link list at this+0x1F1 (unaligned dword) is a mock object: vtable slots 5 (count, no args), 18 (begin(it): writes the whole 12-byte iterator buffer), 21 (next(it): logs the 12 bytes
//   it finds in the buffer, rewrites all of them, returns a pointer to a holder block whose dword is the element pointer). The element is a mock object with slot 1 (no args, scripted EAX that is
//   OR-ed into this+0x105). The call 0x00472270 (__thiscall, 1 stack arg) is mocked at its site 0x00470886. The null re-read of the list after the count would crash the original (page 0) and is not driven.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZIKLNKOBJ_vf247.cpp"

namespace {
void* g_self = nullptr;
uint8_t* g_lists[2] = {nullptr, nullptr};
// A mock method that may swap this+0x1F1 between the two list objects (same vtable): the original re-reads the field before every use, so a stale pointer in the reimplementation logs another `this`.
void maybeSwap() {
    if ((lab::ret32() & 3) != 0) return;
    const uint32_t cur = lab::get32(g_self, 0x1F1);
    if (cur == (uint32_t)(uintptr_t)g_lists[0]) lab::putp(g_self, 0x1F1, g_lists[1]);
    else if (cur == (uint32_t)(uintptr_t)g_lists[1]) lab::putp(g_self, 0x1F1, g_lists[0]);
}
uint32_t __fastcall S5(void* self, void*) {
    lab::rec(5u, self);
    const uint32_t r = lab::ret32();
    maybeSwap();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall S18(void* self, void*, void* it) {
    lab::rec(18u, self);
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    maybeSwap();
    return lab::ret32();
}
alignas(16) uint8_t g_hold[2][16];
uint32_t __fastcall S21(void* self, void*, void* it) {
    lab::rec(21u, self, lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    maybeSwap();
    return (uint32_t)(uintptr_t)g_hold[lab::ret32() & 1];
}
} // namespace

LAB_TEST(0x00470830, 97, ZIKLNKOBJ_vf247) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00470830);
    const Fn original = th.as<Fn>();
    lab::MockVT lvt, evt;
    lvt.set(5, (void*)&S5);
    lvt.set(18, (void*)&S18);
    lvt.set(21, (void*)&S21);
    evt.set(1, (void*)&lab::MockU32<1>::fn);
    lab::CallMocks cm;
    cm.mock(0x00472270, (void*)&lab::MockU32<0x00472270, uint32_t>::fn);
    cm.sites({0x00470886});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t list2[0x40];
    alignas(16) uint8_t elA[0x40], elB[0x40];
    alignas(16) uint8_t sub[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(list2, sizeof list2);
    sc.add(elA, sizeof elA);
    sc.add(elB, sizeof elB);
    sc.add(sub, sizeof sub);
    sc.add(g_hold[0], 16);
    sc.add(g_hold[1], 16);
    g_self = self;
    g_lists[0] = list;
    g_lists[1] = list2;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, list2, sizeof list2);
        lab::fill(c.rng, elA, sizeof elA);
        lab::fill(c.rng, elB, sizeof elB);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, g_hold[0], 16);
        lab::fill(c.rng, g_hold[1], 16);
        lab::putp(list, 0, lvt.slot);
        lab::putp(list2, 0, lvt.slot);
        lab::putp(elA, 0, evt.slot);
        lab::putp(elB, 0, evt.slot);
        lab::putp(g_hold[0], 0, elA);
        lab::putp(g_hold[1], 0, elB);
        lab::putp(self, 0x1F1, (c.rng.below(5) == 0) ? nullptr : (void*)list);       // no list: the entry EAX comes back
        lab::putp(self, 0x1F5, sub);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf247(self, k); });
    }
}
