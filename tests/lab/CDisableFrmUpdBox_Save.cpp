// Differential test: CDisableFrmUpdBox_Save (0x005031F0, thiscall, RET 4) against the original code. 0x0042BE00 (stream.write byte: thiscall on the stream, one stack argument, RET 4, returns the
// stream in full) is mocked at its call site 0x00503203; it logs ECX (the stream) and the byte value. The flags dword this+8 (bit 6 cleared) and EAX ((result & ~0xFF) | 1) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CDisableFrmUpdBox_Save.cpp"

LAB_TEST(0x005031F0, 29, CDisableFrmUpdBox_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005031F0;
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.sites({0x00503203});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CDisableFrmUpdBox_Save(self, nullptr, stream); });
    }
}
