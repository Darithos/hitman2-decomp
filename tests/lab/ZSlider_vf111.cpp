// Differential test: ZSlider_vf111 (0x004C30E0) against the original code. The only call (0x004BF080, ZCONTROL base copy, __thiscall, ECX = this, 1 stack arg = src, RET 4) is mocked:
// it logs `this` and src, sometimes OVERWRITES src+0xAC (the original reads that field AFTER the call, so a version that read it before is caught) and returns a random EAX that the
// original discards (it returns the copied dword instead). src == this is driven too. EAX is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_vf111.cpp"

namespace {
uint32_t __fastcall M4BF080(void* self, void*, void* src) {
    lab::rec(0x004BF080, self, src);
    if (lab::ret32() & 1) lab::put32(src, 0xAC, lab::ret32());     // the base copy changes the source field during the call
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C30E0, 31, ZSlider_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C30E0;
    lab::CallMocks cm;
    cm.mock(0x004BF080, (void*)&M4BF080);
    cm.sites({0x004C30E9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t objA[0x100];
    alignas(16) uint8_t objB[0x100];
    lab::Scene sc;
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        void* self = objA;
        void* src = ((i & 7) == 7) ? (void*)objA : (void*)objB;      // sometimes the object copies from itself
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZSlider_vf111(self, nullptr, src); });
    }
}
