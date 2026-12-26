// Differential test: CGfxHandlerHitman2_vf111 (0x00533BF0) against the original code. Lab v2: the base part 0x004BC130 (__thiscall, 1 stack arg, RET 4) is mocked.
// The mock logs this + the argument and rewrites dwords of BOTH objects, among them other->0xA0, about half of the time: the original reads other->0xA0 AFTER the call, so
// the value copied into this->0xA0 and returned in EAX must be the one the callee left. `this` and `other` are also allowed to be the same object.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CGfxHandlerHitman2_vf111.cpp"

namespace {
uint32_t __fastcall Mock4BC130(void* self, void*, void* other) {
    lab::rec(0x004BC130, self, other);
    lab::put32(self, 0x10, lab::ret32());
    lab::put32(self, 0x9C, lab::ret32());
    if (lab::ret32() & 1) lab::put32(other, 0xA0, lab::ret32());     // the callee changes the source dword
    lab::put32(other, 0x20, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00533BF0, 31, CGfxHandlerHitman2_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX = other->0xA0 as loaded after the call
    const Fn original = (Fn)0x00533BF0;
    lab::CallMocks cm;
    cm.mock(0x004BC130, (void*)&Mock4BC130);
    cm.sites({0x00533BF9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    alignas(16) uint8_t objA[0xB0], objB[0xB0];
    lab::Scene sc;
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        uint8_t* self = (i & 1) ? objA : objB;
        uint8_t* other = (i & 1) ? objB : objA;
        if ((i & 7) == 6) other = self;                              // same object
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::CGfxHandlerHitman2_vf111(self, nullptr, other); });
    }
}
