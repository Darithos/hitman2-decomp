// Differential test: FUN_004d5cb0 (0x004D5CB0) against the original code. __thiscall, RET 8 (the first stack argument is unused, the second is the reader that receives two calls). Three
// direct calls mocked: 0x004D5EF0 (this, no stack argument), 0x005C10C0 (reader, 1 stack argument, RET 4), 0x005C1430 (reader, no stack argument; MockZ: zero about half of the time so the
// setnz byte goes both ways). EAX = the last call's result (full) and the byte at +0x76 are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d5cb0.cpp"

LAB_TEST(0x004D5CB0, 44, FUN_004d5cb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D5CB0;
    lab::CallMocks cm;
    cm.mock(0x004D5EF0, (void*)&lab::MockU32<0x004D5EF0>::fn);
    cm.mock(0x005C10C0, (void*)&lab::MockU32<0x005C10C0, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockZ<0x005C1430>::fn);
    cm.sites({0x004D5CB4, 0x004D5CC3, 0x004D5CCA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t reader[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reader, sizeof reader);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, reader); }, [&] { return h2::impl::FUN_004d5cb0(self, nullptr, a1, reader); });
    }
}
