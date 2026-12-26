// Differential test: ZWinGfxHandler_vf111 (0x004BC130) against the original code. Lab v2: the base part 0x0042F6E0 (a `jmp 0x0043F960` thunk: __thiscall, 1 stack arg, RET 4) is mocked.
// The mock logs this + the argument and rewrites dwords of BOTH objects, among them other->0x60..0x9C, about half of the time: the original reads every source dword AFTER the call, so
// the values copied into this and the one returned in EAX (other->0x9C) must be the ones the callee left. `this` and `other` are also allowed to be the same object.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZWinGfxHandler_vf111.cpp"

namespace {
uint32_t __fastcall MockZWGH_42F6E0(void* self, void*, void* other) {
    lab::rec(0x0042F6E0, self, other);
    lab::put32(self, 0x10, lab::ret32());
    lab::put32(self, 0x70, lab::ret32());
    if (lab::ret32() & 1) {                                           // the callee changes the source dwords
        lab::put32(other, 0x60, lab::ret32());
        lab::put32(other, 0x78, lab::ret32());
        lab::put32(other, 0x9C, lab::ret32());
    }
    lab::put32(other, 0x20, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BC130, 163, ZWinGfxHandler_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX = other->0x9C as loaded after the call
    const Fn original = (Fn)0x004BC130;
    lab::CallMocks cm;
    cm.mock(0x0042F6E0, (void*)&MockZWGH_42F6E0);
    cm.sites({0x004BC139});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZWinGfxHandler_vf111(self, nullptr, other); });
    }
}
