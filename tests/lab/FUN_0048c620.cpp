// Differential test: FUN_0048c620 (0x0048C620) against the original code. __thiscall, RET 4 (the stream). The object's vtable slot 9 (byte offset 0x24, NO stack argument: the `push edi` before
// it is a register save) is a NAKED pass-through mock that sometimes returns its ENTRY EAX unchanged (= the vtable pointer) or only AL replaced; its result is the argument of 0x004FDA30 (mocked
// at 0x0048C630, ONE stack argument), so a missing EAX preload shows in the call log. Stream calls mocked at their sites: 0x0042BE20 (0x0048C642, 0x0048C650: stream >> byte, ONE stack argument =
// a pointer into the object) and 0x0042BDE0 (0x0048C65B, 0x0048C666: dword). The pointers are logged; the flags dword this+8 is compared in the post-state; EAX in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0048c620.cpp"

namespace {
uint32_t __cdecl F48C620_H(void* ecxv, uint32_t eaxIn) {
    lab::rec(9, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void F48C620_M() { __asm { push eax
                                             push ecx
                                             call F48C620_H
                                             add  esp, 8
                                             ret } }
} // namespace

LAB_TEST(0x0048C620, 82, FUN_0048c620) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0048C620;
    lab::CallMocks cm;
    cm.mock(0x004FDA30, (void*)&lab::MockU32<0x004FDA30, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x0048C630, 0x0048C642, 0x0048C650, 0x0048C65B, 0x0048C666});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&F48C620_M);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_0048c620(self, nullptr, stream); });
    }
}
