// Differential test: CMissingControllerDialog_Load (0x00545420, RET 4). Direct callees mocked: 0x0054C8E0 (site 0x00545429, __thiscall RET 4; full random EAX with AL 0 or 1, so the early exit is driven),
// 0x00544D10 (0x00545439, no stack argument), 0x0042BDE0 (0x00545447, __thiscall RET 4, ECX = the stream, returns a full random EAX). The stream's slot 6 (+0x18, two stack arguments: this+0xA6 and 1) is a
// NAKED pass-through that logs the entry EAX (= the 0x0042BDE0 result) and returns it unchanged / AL replaced / random, so a missing preload fails. The early exit returns the 0x0054C8E0 EAX in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CMissingControllerDialog_Load.cpp"

namespace {
uint32_t __cdecl soi_5420_H6(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b) {
    lab::rec(6, ecxIn, eaxIn, a, b);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void soi_5420_M6() { __asm { push dword ptr [esp + 8]
                                              push dword ptr [esp + 8]
                                              push ecx
                                              push eax
                                              call soi_5420_H6
                                              add  esp, 16
                                              ret  8 } }
} // namespace

LAB_TEST(0x00545420, 67, CMissingControllerDialog_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00545420;
    lab::CallMocks cm;
    cm.mock(0x0054C8E0, (void*)&lab::MockBool<0x0054C8E0, uint32_t>::fn);
    cm.mock(0x00544D10, (void*)&lab::MockU32<0x00544D10>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x00545429, 0x00545439, 0x00545447});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(6, (void*)&soi_5420_M6);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CMissingControllerDialog_Load(self, nullptr, stream); });
    }
}
