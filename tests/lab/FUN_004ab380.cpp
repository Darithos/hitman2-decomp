// Differential test: FUN_004ab380 (0x004AB380, __thiscall, one stack argument = the ZSaveGame stream, RET 4) against the original code. The stream operators are __thiscall on the stream with one stack argument (a dword / zero-extended byte VALUE), RET 4, random full EAX (the mock logs the stream and the value). The upper 24 bits of the LAST result reach EAX (mov al,1); the post-state includes the cleared bit 6 of this+8.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004ab380.cpp"


LAB_TEST(0x004AB380, 230, FUN_004ab380) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004AB380;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004AB397, 0x004AB3A2, 0x004AB3AD, 0x004AB3B8, 0x004AB3C6, 0x004AB3D4, 0x004AB3E2, 0x004AB3F0, 0x004AB3FE, 0x004AB40C, 0x004AB41A, 0x004AB428, 0x004AB43A, 0x004AB448, 0x004AB45A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004ab380(self, nullptr, stream); });
    }
}
