// Differential test: ZHM2NightvisionCamera_vf005 (0x004EF030) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h). Full EAX compared.
//   0x00435730  (this, stream) RET 4: random full EAX whose AL is 0 about a quarter of the time (the original then returns that EAX unchanged, all 32 bits)
//   stream slot 4 (vtable +0x10): (pointer, 4) RET 8, logs the pointer and the 4 bytes it points at (the three blocks of this)
//   0x00424310 (ECX = sys+0x98, this->0x197) -> a random full EAX (the original pushes it as the argument of 0x0042BDC0);  0x0042BDC0 (stream, id) RET 4 -> random full EAX, the result is (r & ~0xFF) | 1
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2NightvisionCamera_vf005.cpp"

namespace {
uint32_t __fastcall M435730(void* self, void*, void* stream) {
    lab::rec(0x00435730, self, stream);
    uint32_t r = lab::ret32();
    if ((lab::ret32() & 3) == 0) r &= 0xFFFFFF00u;                                    // AL == 0: the base class "failed"
    return r;
}
}

LAB_TEST(0x004EF030, 110, ZHM2NightvisionCamera_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EF030;
    lab::MockVT vtStream;
    vtStream.set(4, (void*)&lab::MockPtrBytesOut<4>::fn);
    lab::CallMocks cm;
    cm.mock(0x00435730, (void*)&M435730);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004EF039, 0x004EF08A, 0x004EF092});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1E0];
    alignas(16) uint8_t stream[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::putp(stream, 0, vtStream.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2NightvisionCamera_vf005(self, nullptr, stream); });
    }
}
