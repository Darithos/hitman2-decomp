// Differential test: CLaserAlarm_Init (0x004FCC30) against the original code. The direct call 0x005C1530 (DBREAD::operator unsigned short: __thiscall on the stream, ECX = the SECOND stack
// argument, no stack argument of its own, plain RET) is mocked at its site 0x004FCC37 and returns a random FULL EAX: only its low word is stored at [this+0x72] (the neighbouring
// bytes are random and compared through the post-state), and the whole EAX comes back. The first argument is random and never read.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/CLaserAlarm_Init.cpp"

LAB_TEST(0x004FCC30, 20, CLaserAlarm_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FCC30;
    lab::CallMocks cm;
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.sites({0x004FCC37});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CLaserAlarm_Init(self, nullptr, a1, a2); });
    }
}
