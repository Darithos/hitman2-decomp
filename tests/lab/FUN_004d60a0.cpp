// Differential test: FUN_004d60a0 (0x004D60A0) against the original code. __thiscall, RET 4; AL = 1, bits 8..31 = the EAX of the last call.
// Mocked callees (Lab v2): 0x004D5E80 __thiscall(this, stream) RET 4 (site 004D60AD; random EAX, which the original overwrites at once); 0x0042BDC0 write-dword-value
// __thiscall(stream, VALUE) RET 4 (sites 004D60B8, 004D60D7); 0x0042BE00 write-byte-value __thiscall(stream, VALUE) RET 4 (site 004D60C8). All log the receiver and the argument.
// The mock of 0x004D5E80 and of the first 0x0042BDC0 sometimes overwrite this+0x7F (read after the byte call) / this+0x83 / this+0x7B, so a reordered or hoisted read shows up.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d60a0.cpp"

namespace {
uint8_t* g_self = nullptr;
bool g_scribble = false;
void scribble() {
    if (!g_scribble) return;
    const uint32_t r = lab::ret32();
    static const unsigned off[3] = {0x7B, 0x7F, 0x83};
    if (r & 1) lab::put32(g_self, off[(r >> 4) % 3], lab::ret32());
}
uint32_t __fastcall MockA(void* self, void*, uint32_t s) { lab::rec(0x004D5E80, self, s); scribble(); return lab::ret32(); }
uint32_t __fastcall MockD(void* self, void*, uint32_t v) { lab::rec(0x0042BDC0, self, v); scribble(); return lab::ret32(); }
uint32_t __fastcall MockB(void* self, void*, uint32_t v) { lab::rec(0x0042BE00, self, v); scribble(); return lab::ret32(); }
} // namespace

LAB_TEST(0x004D60A0, 67, FUN_004d60a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D60A0;
    lab::CallMocks cm;
    cm.mock(0x004D5E80, (void*)&MockA);
    cm.mock(0x0042BDC0, (void*)&MockD);
    cm.mock(0x0042BE00, (void*)&MockB);
    cm.sites({0x004D60AD, 0x004D60B8, 0x004D60C8, 0x004D60D7});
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
        if ((i % 5) == 0) self[0x83] = 0;
        if ((i % 5) == 1) self[0x83] = 0xFF;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); },
                  [&] { return h2::impl::FUN_004d60a0(self, nullptr, strm); });
    }
}
