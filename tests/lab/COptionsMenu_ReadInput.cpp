// Differential test: COptionsMenu_ReadInput (0x0054F1E0, __thiscall, one stack argument, RET 4) against the original code. The DBREAD receiver is an opaque pointer here: 0x005C1430 (three
// call sites 0x0054F1EA / 0x0054F1F7 / 0x0054F204; __thiscall, no stack argument, plain RET, reads ECX, writes all of EAX) is mocked, logs ECX (= the receiver, the same all three times) and
// returns random values that must land in +0x9C, +0xA0, +0xA4 in order; the third one is the function's EAX (compared in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/COptionsMenu_ReadInput.cpp"

LAB_TEST(0x0054F1E0, 52, COptionsMenu_ReadInput) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0054F1E0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x0054F1EA, 0x0054F1F7, 0x0054F204});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t rd[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rd, sizeof rd);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rd, sizeof rd);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rd); }, [&] { return h2::impl::COptionsMenu_ReadInput(self, nullptr, rd); });
    }
}
