// Differential test: ZLINEOBJ_vf151 (0x004C0C20) against the original code. Lab v2: both callees are mocked (tests/lab/callmock.h):
//   0x004BB350  ZCHAROBJ base method, __thiscall, no stack args: random EAX, and it sometimes rewrites the pointer at this+0x128 (to 0 or to a new non-null value): the original reads the
//               pointer AFTER the call, so a cached copy shows up in the log / post-state
//   0x004029D0  cdecl free-style routine, one stack argument: a __cdecl mock that logs the pointer and returns a random FULL EAX; that value is the function's result when the pointer is non-null
// The full 32-bit EAX is compared (0 on the null path).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLINEOBJ_vf151.cpp"

namespace {
uint32_t __fastcall M4BB350(void* self, void*) {
    lab::rec(0x004BB350, self);
    const uint32_t k = lab::ret32();
    if ((k % 4) == 0) lab::put32(self, 0x128, 0u);
    else if ((k % 4) == 1) lab::put32(self, 0x128, lab::ret32() | 1u);
    return lab::ret32();
}
uint32_t __cdecl M4029D0(uint32_t p) {
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C0C20, 39, ZLINEOBJ_vf151) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C0C20;
    lab::CallMocks cm;
    cm.mock(0x004BB350, (void*)&M4BB350);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x004C0C23, 0x004C0C33});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x128, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLINEOBJ_vf151(self, nullptr); });
    }
}
