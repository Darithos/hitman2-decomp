// Differential test: ZMusicSegment_Save (0x004A9B70, __thiscall, stream argument, RET 4) against the original code. No globals.
// Mocked: 0x0042BDC0 (write int: __thiscall, ONE stack arg = the value, RET 4; sites 004A9B87, 004A9B92, 004A9B9D, 004A9BA8, 004A9BC6, 004A9BD4, 004A9BE2) and 0x0042BE00 (write byte:
// same shape, the argument is the zero-extended byte at this+0x82; site 004A9BB8). Each logs the stream, the value and the flag dword this+8 (already cleared); in half of the cases a mock
// also overwrites a not yet written field (every value is read right before its own call). They return a random FULL EAX. EAX = (last result & 0xFFFFFF00) | 1 compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMusicSegment_Save.cpp"

namespace {
alignas(16) uint8_t t_self[0x100];
bool t_scribble = false;
void scribble() {
    if (!t_scribble) return;
    const uint32_t r = lab::ret32();
    static const unsigned off[8] = {0x72, 0x76, 0x7A, 0x7E, 0x82, 0x83, 0x87, 0x8B};
    if ((r & 1) == 0) lab::put32(t_self, off[(r >> 4) % 8], lab::ret32());
}
uint32_t __fastcall T_MI(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v, lab::get32(t_self, 8));
    scribble();
    return lab::ret32();
}
uint32_t __fastcall T_MB(void* self, void*, uint32_t v) {
    lab::rec(0x0042BE00, self, v, lab::get32(t_self, 8));
    scribble();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A9B70, 126, ZMusicSegment_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A9B70;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&T_MI);
    cm.mock(0x0042BE00, (void*)&T_MB);
    cm.sites({0x004A9B87, 0x004A9B92, 0x004A9B9D, 0x004A9BA8, 0x004A9BB8, 0x004A9BC6, 0x004A9BD4, 0x004A9BE2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t strm[0x20];
    lab::Scene sc;
    sc.add(t_self, sizeof t_self);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, t_self, sizeof t_self);
        lab::fill(c.rng, strm, sizeof strm);
        t_scribble = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(t_self, strm); }, [&] { return h2::impl::ZMusicSegment_Save(t_self, nullptr, strm); });
    }
}
