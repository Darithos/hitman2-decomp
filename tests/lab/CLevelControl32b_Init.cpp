// Differential test: CLevelControl32b_Init (0x004FC7F0) against the original code. Both direct calls are mocked at their sites: 0x00506220 (CLevelControl::Init, __thiscall, TWO stack
// arguments, RET 8; logs ECX and both arguments in order) and 0x005C1430 (DBREAD::operator unsigned int, __thiscall on the stream: ECX = the second argument, no stack argument;
// returns a random full EAX, which is stored at the odd offset +0x261 and returned). The stored dword is compared through the post-state; EAX in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CLevelControl32b_Init.cpp"

LAB_TEST(0x004FC7F0, 37, CLevelControl32b_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FC7F0;
    lab::CallMocks cm;
    cm.mock(0x00506220, (void*)&lab::MockU32<0x00506220, uint32_t, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.sites({0x004FC7FE, 0x004FC805});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x280];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CLevelControl32b_Init(self, nullptr, a1, a2); });
    }
}
