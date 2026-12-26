// Differential test: ZPlayer_vf083 (0x0045C3D0) against the original code. Lab v2: the direct call 0x00480710 (__thiscall, no stack args) is mocked; the array entries are objects whose
// vtable slot 0 is a mock (no stack args) that logs the object and sometimes REWRITES the entry count (0..12, so the loop stays finite) and an entry: the original re-reads the count
// after every call (and returns the last value read) and reads each entry right before its call. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf083.cpp"

namespace {
uint8_t* g_self = nullptr;                                                    // the block both sides work on
uint8_t* g_objs[4] = {};                                                      // the objects the entries can point at

void Shuffle(uint32_t k) {                                                    // rewrite the count and/or one entry (never beyond 12 entries / the 0xA40 block)
    if (k & 1) lab::put32(g_self, 0x9B5, lab::ret32() % 13u);
    if (k & 2) {
        const uint32_t idx = 1 + lab::ret32() % 14u;
        const uint32_t w = lab::ret32() % 5u;
        lab::put32(g_self, 0x9B5 + 4 * idx, w == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_objs[w - 1])));
    }
}
uint32_t __fastcall Slot0(void* obj, void*) {
    lab::rec(0, obj);
    const uint32_t k = lab::ret32();
    Shuffle(k >> 4);
    return k;                                                                 // junk in EAX: must not matter
}
uint32_t __fastcall M480710(void* self, void*) {
    lab::rec(0x00480710, self);
    Shuffle(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0045C3D0, 60, ZPlayer_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045C3D0;
    lab::MockVT vt;
    vt.set(0, (void*)&Slot0);
    lab::CallMocks cm;
    cm.mock(0x00480710, (void*)&M480710);
    cm.sites({0x0045C3D4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA40];
    alignas(16) uint8_t objs[4][0x20];
    g_self = self;
    for (int k = 0; k < 4; ++k) g_objs[k] = objs[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : objs) sc.add(o, sizeof o);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        const uint32_t n = (c.rng.below(8) == 0) ? 0u : 1u + c.rng.below(12);   // entry count: 0 .. 12
        lab::put32(self, 0x9B5, n);
        for (uint32_t e = 1; e <= 14; ++e) {                                    // entry e sits at 0x9B5 + 4*e: null about one time in five
            const uint32_t w = c.rng.below(5);
            lab::put32(self, 0x9B5 + 4 * e, w == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(objs[w - 1])));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf083(self, nullptr); });
    }
}
