// Differential test: FUN_004d5e80 (0x004D5E80) against the original code. __thiscall, RET 4. The flag word at +8 loses bit 0x40 (random dword: checked), then two direct calls on the writer
// argument are mocked: 0x0042BFF0 (writer, dword from +0x72) and 0x0042BE00 (writer, byte from +0x76 zero-extended); both are __thiscall with one stack argument (RET 4) and write all of EAX
// (`mov eax,esi`), so MockU32. EAX = (second result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d5e80.cpp"

LAB_TEST(0x004D5E80, 48, FUN_004d5e80) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D5E80;
    lab::CallMocks cm;
    cm.mock(0x0042BFF0, (void*)&lab::MockU32<0x0042BFF0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x004D5E97, 0x004D5EA4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t writer[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(writer, sizeof writer);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, writer, sizeof writer);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, writer); }, [&] { return h2::impl::FUN_004d5e80(self, nullptr, writer); });
    }
}
