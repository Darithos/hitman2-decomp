// Differential test: ZLNKWHANDS_vf005 (0x00480790) against the original code. Direct callees mocked (tests/lab/callmock.h):
//   0x0046F770  __thiscall(this; stream), RET 4          0x0046FA00  __thiscall(this+0x293; stream, this), RET 8          0x0042BDC0  __thiscall(stream; int), RET 4 (result reaches EAX: random)
// Virtual calls: the sub-objects at +0x374 and +0x30C carry their own vtable pointer in their first dword (slot 0, two stack args); the stream's slot 4 takes (pointer, byte count). The stream
// slot-4 mock scribbles over the dword at +0x205 of the object, which the function reads LAST (`mov ecx,[edi+0x205]`) for the 0x0042BDC0 call, so a premature read shows in the log.
// The original ends `mov al,1` after the 0x0042BDC0 call: EAX = (that result & 0xFFFFFF00) | 1, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf005.cpp"

namespace {
uint8_t* g_owner = nullptr;
uint32_t __fastcall MockStreamWrite(void* self, void*, uint32_t ptr, uint32_t n) {
    lab::rec(4, self, ptr, n);
    lab::put32(g_owner, 0x205, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00480790, 160, ZLNKWHANDS_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00480790;
    typedef uint32_t U;
    lab::MockVT vtSub, vtStream;
    vtSub.set(0, (void*)&lab::MockU32<0, U, U>::fn);                                  // (stream, owner)
    vtStream.set(4, (void*)&MockStreamWrite);
    lab::CallMocks cm;
    cm.mock(0x0046F770, (void*)&lab::MockU32<0x0046F770, U>::fn);
    cm.mock(0x0046FA00, (void*)&lab::MockU32<0x0046FA00, U, U>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, U>::fn);
    cm.sites({0x00480799, 0x004807A6, 0x00480824});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x430];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    g_owner = self;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0x374, vtSub.slot);
        lab::putp(self, 0x30C, vtSub.slot);
        lab::putp(stream, 0, vtStream.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZLNKWHANDS_vf005(self, nullptr, stream); });
    }
}
