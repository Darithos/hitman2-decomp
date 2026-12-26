// Differential test: CMAINCAMERACONTROL_Save (0x004C6600, __thiscall, one argument = the save stream, RET 4) against the original code. this->8 &= ~0x40; 17 direct calls on the stream
// (0x0042BDC0 dword, 0x0042BE00 byte, 0x0042BD80 word, 0x0042BFF0 reftab; each __thiscall, one stack argument, RET 4, mocked at their sites with full random EAX) and one virtual call
// [stream vtable + 0x10] (slot 4, ptr + 16, RET 8, mocked and logged with the 16 bytes behind the pointer). The function ends with `mov al,1` over the last call's EAX (compared in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CMAINCAMERACONTROL_Save.cpp"

LAB_TEST(0x004C6600, 298, CMAINCAMERACONTROL_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C6600;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, void*>::fn);
    cm.sites({0x004C6617, 0x004C6624, 0x004C6631, 0x004C664C, 0x004C665C, 0x004C666A, 0x004C6678, 0x004C6686, 0x004C6697,
              0x004C66A8, 0x004C66B9, 0x004C66CA, 0x004C66D8, 0x004C66E6, 0x004C66F4, 0x004C6702, 0x004C6710, 0x004C671E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t stream[0x20];
    lab::MockVT vt;
    vt.set(4, (void*)&lab::MockPtrBytesOut<4>::fn);
    lab::putp(stream, 0, vt.slot);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream + 4, sizeof stream - 4);
        if (c.rng.below(3) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CMAINCAMERACONTROL_Save(self, nullptr, stream); });
    }
}
