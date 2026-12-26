// Differential test: FUN_004a91a0 (0x004A91A0, vtable slot) against the original: `mov eax,[esp+8] ; push eax ; call 0x004A91B0 ; ret 8`. The callee (ZSoundSegmentVolume::GetValues, __thiscall, one stack argument, RET 4,
// ECX = this passed on) is mocked at its call site 0x004A91A5; the mock log shows `this` and that the SECOND argument (not the first) is forwarded. EAX = the mock's full random result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004a91a0.cpp"

LAB_TEST(0x004A91A0, 13, FUN_004a91a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A91A0;
    lab::CallMocks cm;
    cm.mock(0x004A91B0, (void*)&lab::MockU32<0x004A91B0, uint32_t>::fn);      // __thiscall, 1 stack argument (RET 4)
    cm.sites({0x004A91A5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_004a91a0(self, nullptr, a1, a2); });
    }
}
