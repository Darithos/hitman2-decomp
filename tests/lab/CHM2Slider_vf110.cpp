// Differential test: CHM2Slider_vf110 (0x005344D0) against the original code. Lab v2: both direct calls are mocked: 0x004C3040 (base load, __thiscall, ECX = this, 1 stack arg, RET 4)
// and 0x00533CD0 (member-block load, __thiscall, ECX = this+0xE9, 1 stack arg, RET 4). The call log compares `this`/ECX and the stream argument of both calls and their order.
// EAX = the result of the LAST call (a full random 32-bit value from the second mock), compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Slider_vf110.cpp"

LAB_TEST(0x005344D0, 31, CHM2Slider_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005344D0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x004C3040, (void*)&lab::MockU32<0x004C3040, U>::fn);
    cm.mock(0x00533CD0, (void*)&lab::MockU32<0x00533CD0, U>::fn);
    cm.sites({0x005344D9, 0x005344E5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const U stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CHM2Slider_vf110(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
