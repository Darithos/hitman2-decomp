// Differential test: ZFollowGeom_Load (0x0049BC10) against the original code. __thiscall(this, stream), RET 4. Virtual slot 9 of this (no stack argument, RET 0) is a NAKED EAX
// pass-through (logs ECX and its entry EAX = the vtable pointer; sometimes returns that EAX unchanged, sometimes writes only AL, sometimes a full random EAX): its result is the argument of
// the next call, so a reimplementation that did not enter it with EAX = vtable pointer logs a different argument. Direct calls mocked: 0x0049BBF0 (__thiscall, RET 4, logs ECX + argument) and
// 0x0042BEA0 (stream operator>>: __thiscall, RET 4, logs ECX = the stream and the pointer this+0x76; random full EAX). The flag dword at this+8 (bit 6 cleared) is compared as post-state and
// the full EAX = (callee EAX & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZFollowGeom_Load.cpp"

namespace {
uint32_t __cdecl H9(void* self, uint32_t eaxIn) {
    lab::rec(9, self, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M9() {               // __thiscall, no stack argument (RET 0)
    __asm {
        push eax
        push ecx
        call H9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0049BC10, 44, ZFollowGeom_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0049BC10;
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    lab::CallMocks cm;
    cm.mock(0x0049BBF0, (void*)&lab::MockU32<0x0049BBF0, uint32_t>::fn);
    cm.mock(0x0042BEA0, (void*)&lab::MockU32<0x0042BEA0, uint32_t>::fn);
    cm.sites({0x0049BC24, 0x0049BC31});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        void* const stream = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));      // only passed on (ECX of the mock)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZFollowGeom_Load(self, nullptr, stream); });
    }
}
