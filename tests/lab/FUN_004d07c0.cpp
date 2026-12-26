// Differential test: FUN_004d07c0 (0x004D07C0) against the original code. Slot 9 of this (no stack argument, plain RET like the real target 0x00422720) is a NAKED mock that logs ECX and the entry
// EAX (= the vtable pointer) and sometimes returns without writing EAX, sometimes only AL, sometimes all of EAX: the value reaches the next call as its second argument, so the preload shows in
// the log. 0x004CE330 (__thiscall, RET 8; ECX = this + 0x72) is mocked at its call site 0x004D07DA. Bit 6 of the dword at +8 is cleared (post-state); EAX = (callee & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d07c0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(void* self, uint32_t eaxIn) {
    lab::rec(9, self, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M9() {
    __asm {
        push eax
        push ecx
        call H
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004D07C0, 37, FUN_004d07c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D07C0;
    lab::CallMocks cm;
    cm.mock(0x004CE330, (void*)&lab::MockU32<0x004CE330, uint32_t, uint32_t>::fn);
    cm.sites({0x004D07DA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_004d07c0(self, nullptr, a1); });
    }
}
