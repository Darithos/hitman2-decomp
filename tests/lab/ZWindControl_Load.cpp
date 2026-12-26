// Differential test: ZWindControl_Load (0x004B18B0) against the original code. __thiscall, one stack argument (the stream), RET 4. The two direct callees are mocked (tests/lab/callmock.h):
//   0x0042C010  __thiscall(stream, value), RET 4, returns a random full EAX
//   0x0042BDE0  __thiscall(receiver, pointer into this), RET 4, returns a random full EAX (the real one returns its ECX; the random result is the NEXT call's receiver, compared via the ECX log)
// EAX = (result of the last call & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZWindControl_Load.cpp"

LAB_TEST(0x004B18B0, 82, ZWindControl_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B18B0;
    lab::CallMocks cm;
    cm.mock(0x0042C010, (void*)&lab::MockU32<0x0042C010, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.sites({0x004B18C7, 0x004B18D6, 0x004B18DD, 0x004B18EF, 0x004B18F6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWindControl_Load(self, nullptr, stream); });
    }
}
