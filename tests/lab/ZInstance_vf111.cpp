// Differential test: ZInstance_vf111 (0x00442370) against the original code. The direct call 0x0043F960(this, other) is mocked (it sometimes switches `other`'s vtable pointer, which the
// original reads only AFTER the call) and virtual method 115 of `other` (0x1CC) is mocked in two vtables. The vslot mock logs its argument (0x001000EA), sometimes rewrites other[+0x5C]
// (the original re-reads that field AFTER the virtual call) and returns a full EAX with random upper bits: AL is zero / one / random, and the original returns that EAX unchanged.
// Also runs with other == this.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZInstance_vf111.cpp"

namespace {
lab::MockVT* g_vtB = nullptr;

uint32_t __fastcall Mock_43F960(void* self, void*, uint32_t other) {
    lab::rec(0x0043F960, self, other);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0u && other) lab::putp(reinterpret_cast<void*>(static_cast<uintptr_t>(other)), 0, g_vtB->slot);   // switch other's vtable behind the caller's back
    return r;
}

template <unsigned TAG> uint32_t __fastcall V115(void* self, void*, uint32_t a) {
    lab::rec(TAG, self, a);
    const uint32_t k = lab::ret32();
    const uint32_t hi = lab::ret32() & 0xFFFFFF00u;
    if (k & 4u) lab::put32(self, 0x5C, lab::ret32());
    uint32_t al = 0;
    switch ((k >> 8) & 3u) {
        case 0: al = 0; break;
        case 1: al = 1; break;
        case 2: al = 0x80u; break;
        default: al = lab::ret32() & 0xFFu; break;
    }
    return hi | al;
}
} // namespace

LAB_TEST(0x00442370, 44, ZInstance_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00442370;
    lab::MockVT vtA, vtB;
    vtA.set(115, (void*)&V115<115>);
    vtB.set(115, (void*)&V115<0x1115>);
    g_vtB = &vtB;
    lab::CallMocks cm;
    cm.mock(0x0043F960, (void*)&Mock_43F960);
    cm.sites({0x00442379});                                                          // the `call 0x0043f960` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t other[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(other, 0, vtA.slot);
        void* o = (i % 16 == 0) ? static_cast<void*>(self) : static_cast<void*>(other);
        if (o == self) lab::putp(self, 0, vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o); }, [&] { return h2::impl::ZInstance_vf111(self, nullptr, o); });
    }
}
