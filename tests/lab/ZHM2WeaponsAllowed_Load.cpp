// Differential test: ZHM2WeaponsAllowed_Load (0x004D6BC0) against the original code. __thiscall, one stack argument (RET 4). The callee 0x0042C010 (one direct call, mocked at its call site
// 0x004D6BD1: __thiscall with ECX = the stream argument, one stack argument, RET 4, returns a random full EAX) receives [this+0x72]; [this+8] has bit 6 cleared. EAX =
// (the mock's result & 0xFFFFFF00) | 1 is compared in full (the mock's low byte is random, so a mine that keeps the call's AL fails).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHM2WeaponsAllowed_Load.cpp"

LAB_TEST(0x004D6BC0, 27, ZHM2WeaponsAllowed_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D6BC0;
    lab::CallMocks cm;
    cm.mock(0x0042C010, (void*)&lab::MockU32<0x0042C010, uint32_t>::fn);
    cm.sites({0x004D6BD1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if (i & 1) lab::put32(self, 8, (c.rng.u32() & 1) ? 0xFFFFFFFFu : 0x40u);          // bit 6 set / all set
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2WeaponsAllowed_Load(self, nullptr, stream); });
    }
}
