// Differential test: ZItemTemplate_vf179 (0x00473030) against the original code. The two direct calls of 0x005BBFA0 are mocked; the mock emulates what the real one does to
// sub->0x3C (new = (old & ~mask) | bits: first call sets 0x800000, the second restores the saved bit), so reading the flags at the wrong time shows up in the post-state.
// obj's slot 58 returns either NULL or the "state" object (own vtable with a mock for slot 20, which receives (0x20, a, zero-extended word at this->0x74)).
// The result of the last 0x005BBFA0 call is the EAX: compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplate_vf179.cpp"

namespace {
// 0x005BBFA0 (flags helper): __thiscall (ECX = the object whose flags at +0x3C change), (bitsToSet, bitsToClear)
uint32_t __fastcall Flags5BBFA0(void* self, void*, uint32_t set, uint32_t clr) {
    lab::rec(0x005BBFA0, self, set, clr);
    uint32_t f = lab::get32(self, 0x3C);
    if (lab::ret32() & 1) f = (f & ~clr) | set;               // emulate the real effect most of the time
    lab::put32(self, 0x3C, f);
    return lab::ret32();
}
// state->vf20(0x20, a, word)
void __fastcall Slot20(void* self, void*, uint32_t k, uint32_t a, uint32_t w) { lab::rec(20, self, k, a, w); }
} // namespace

LAB_TEST(0x00473030, 95, ZItemTemplate_vf179) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00473030;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&Flags5BBFA0);
    cm.sites({0x0047305E, 0x00473083});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtObj, vtState;
    vtObj.set(58, (void*)&lab::MockPtr<58, uint32_t>::fn);
    vtState.set(20, (void*)&Slot20);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t sub[0x60];
    alignas(16) uint8_t state[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(sub, sizeof sub);
    sc.add(state, sizeof state);
    lab::g_retPtrs = {nullptr, state, state};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, state, sizeof state);
        lab::putp(obj, 0, vtObj.slot);
        lab::putp(obj, 8, sub);
        lab::putp(state, 0, vtState.slot);
        if (c.rng.coin()) lab::put32(sub, 0x3C, lab::get32(sub, 0x3C) | 0x800000u); else lab::put32(sub, 0x3C, lab::get32(sub, 0x3C) & ~0x800000u);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, obj); }, [&] { return h2::impl::ZItemTemplate_vf179(self, nullptr, a, obj); });
    }
}
