// Differential test: CElevatorIndicator_Save (0x004D3CE0) against the original code. __thiscall, RET 4; AL = 1, bits 8..31 = the EAX of the last call.
// Mocked callees (Lab v2): 0x0042BDC0 operator<<(int) __thiscall(stream, VALUE) RET 4, called 5 times (sites 004D3CF7 / D02 / D0D / D18 / D26);
// 0x0042BEC0 write-0x24-bytes __thiscall(stream, POINTER) RET 4 (site 004D3D34). Both log the stream and the argument and return a random full EAX, so bits 8..31 of the
// result are compared. The mock of 0x0042BDC0 sometimes overwrites one of the dwords not yet read (the original reads each field right before its call).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CElevatorIndicator_Save.cpp"

namespace {
uint8_t* g_self = nullptr;
bool g_scribble = false;
uint32_t __fastcall MockI(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v);
    if (g_scribble) {
        const uint32_t r = lab::ret32();
        static const unsigned off[5] = {0x72, 0x76, 0x7A, 0x7E, 0x82};
        if (r & 1) lab::put32(g_self, off[(r >> 4) % 5], lab::ret32());
    }
    return lab::ret32();
}
uint32_t __fastcall MockP(void* self, void*, uint32_t p) {
    lab::rec(0x0042BEC0, self, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D3CE0, 96, CElevatorIndicator_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D3CE0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&MockI);
    cm.mock(0x0042BEC0, (void*)&MockP);
    cm.sites({0x004D3CF7, 0x004D3D02, 0x004D3D0D, 0x004D3D18, 0x004D3D26, 0x004D3D34});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t strm[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        g_scribble = (i & 1) != 0;
        if ((i % 7) == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        if ((i % 11) == 0) lab::put32(self, 8, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); },
                  [&] { return h2::impl::CElevatorIndicator_Save(self, nullptr, strm); });
    }
}
