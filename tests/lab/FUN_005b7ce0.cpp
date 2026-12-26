// Differential test: FUN_005b7ce0 (0x005B7CE0, __thiscall, one argument, RET 4) against the original code. Callees: 0x005A1407 (sprintf: __cdecl; mocked at its call site; it logs the buffer
// pointer (this+0x1007), the format address (0x00699AA8) and the argument, writes scripted bytes into the buffer and returns a random full EAX), then this.vf7 (call [vtable+0x1C], no argument): a
// NAKED EAX pass-through mock that logs ECX and its entry EAX (= the sprintf result) and returns it unchanged / with only AL replaced / random. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b7ce0.cpp"

namespace {
uint32_t __cdecl MSprintf(uint8_t* buf, const void* fmt, uint32_t a) {
    lab::rec(0x005A1407, nullptr, buf, fmt, a);
    for (int i = 0; i < 8; ++i) buf[i] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl M7_H(void* self, uint32_t eaxIn) {
    lab::rec(7, self);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M7() { __asm push eax __asm push ecx __asm call M7_H __asm add esp, 8 __asm ret }
} // namespace

LAB_TEST(0x005B7CE0, 39, FUN_005b7ce0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B7CE0;
    lab::CallMocks cm;
    cm.mock(0x005A1407, (void*)&MSprintf);
    cm.sites({0x005B7CF4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(7, (void*)&M7);
    alignas(16) uint8_t self[0x1100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005b7ce0(self, nullptr, a1); });
    }
}
