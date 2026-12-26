// Differential test: CCutSequenceEvent_Load (0x00493F70, __thiscall, stream argument, RET 4) against the original code. Mocks: vtable slot 9 (0x24, no stack argument, RET 0; the real
// one is `lea eax,[ecx+0x34]`), slot 38 (0x98, one stack argument, RET 4) and the direct call 0x0042BDE0 (__thiscall on the stream, one stack argument, RET 4, returns ECX in the real
// code: here a random value whose bits 8..31 must come back in EAX with AL forced to 1).
// The original reads the vtable pointer ONCE (`mov edi,[esi]`) and uses it for both virtual calls: in a third of the cases the slot-9 mock replaces this's vtable pointer by a second
// vtable whose slot 38 is a different mock, so a reimplementation that re-reads the vtable between the calls logs a different slot. The flags dword at this+8 loses bit 6 before the
// first call (the slot-9 mock logs nothing about it, the post-state compare sees it).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceEvent_Load.cpp"

namespace {
lab::MockVT* g_vt2 = nullptr;
uint32_t __fastcall M9(void* self, void*) {
    lab::rec(9, self);
    const uint32_t r = lab::ret32();
    if ((r % 3) == 0 && g_vt2) lab::putp(self, 0, g_vt2->slot);               // swap the vtable pointer behind the original's back
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00493F70, 47, CCutSequenceEvent_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00493F70;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x00493F93});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, vt2;
    vt.set(9, (void*)&M9);
    vt.set(38, (void*)&lab::MockU32<38, uint32_t>::fn);
    vt2.set(9, (void*)&M9);
    vt2.set(38, (void*)&lab::MockU32<1038, uint32_t>::fn);
    g_vt2 = &vt2;
    alignas(16) uint8_t self[0x100], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        if (i % 9 == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CCutSequenceEvent_Load(self, nullptr, stream); });
    }
    g_vt2 = nullptr;
}
