// Differential test: FUN_00495c90 (0x00495C90, __thiscall, one argument, RET 4) against the original code. Direct callees are mocked: 0x00493F70 (the base loader: __thiscall, ECX = this, one
// stack argument = the stream, RET 4; the mock returns a full EAX whose low byte is zero a third of the time, non-zero otherwise, so both branches of `test al,al` are driven and a failure
// returns the callee's whole EAX) and 0x0042BDE0 (operator>>: ECX = the stream, one stack argument = the address this+0x7A, RET 4; random full EAX).
// EAX = r1 or (r2 & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00495c90.cpp"

namespace {
uint32_t __fastcall MLoad(void* self, void*, void* stream) {
    lab::rec(0x00493F70, self, stream);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32() % 3;
    return (k == 0) ? (r & 0xFFFFFF00u) : (k == 1 ? (r | 1u) : (r | 0x80u));
}
} // namespace

LAB_TEST(0x00495C90, 41, FUN_00495c90) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00495C90;
    lab::CallMocks cm;
    cm.mock(0x00493F70, (void*)&MLoad);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.sites({0x00495C99, 0x00495CAD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00495c90(self, nullptr, stream); });
    }
}
