// Differential test: FUN_0047cf90 (0x0047CF90, __thiscall, no argument, plain RET): `push ecx ; mov ecx,[ecx+0x6c] ; call 0x00613880 ; ret`. 0x00613880 (RET 4, one stack argument = this) is
// mocked: it logs ECX (= [this+0x6C], a random value) and its argument and returns a random EAX, which must come back as EAX in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0047cf90.cpp"

LAB_TEST(0x0047CF90, 10, FUN_0047cf90) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047CF90;
    lab::CallMocks cm;
    cm.mock(0x00613880, (void*)&lab::MockU32<0x00613880, void*>::fn);
    cm.sites({0x0047CF94});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0047cf90(self, nullptr); });
    }
}
