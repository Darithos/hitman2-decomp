// Differential test: FUN_00489a80 (0x00489A80, __thiscall, one stack argument = the stream, RET 4). Direct callees (all __thiscall, one stack argument, RET 4, ECX = stream): 0x0042BF00 (twice),
// 0x0042BD80 (twice, ushort values from the unaligned words at this+0x89 / +0x8B), 0x0042BDC0 (random full EAX: it returns its ECX in reality). Slot 4 of the stream is a NAKED pass-through (pops 8, logs its
// entry EAX = the 0x0042BDC0 result), so a missing EAX preload shows. EAX compared in full: (slot result & 0xFFFFFF00) | 1. No globals.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00489a80.cpp"

namespace {
uint32_t __cdecl f89_H4(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b) {
    lab::rec(4, ecxIn, a, b, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void f89_M4() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call f89_H4
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00489A80, 113, FUN_00489a80) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00489A80;
    lab::CallMocks cm;
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x00489A9A, 0x00489AA8, 0x00489AB9, 0x00489ACA, 0x00489AD8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT vt;
    vt.set(4, (void*)&f89_M4);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00489a80(self, nullptr, stream); });
    }
}
