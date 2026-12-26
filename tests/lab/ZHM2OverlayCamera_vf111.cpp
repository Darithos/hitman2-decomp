// Differential test: ZHM2OverlayCamera_vf111 (0x004EF5A0) against the original code. Lab v2: the base copy 0x00430450 (__thiscall, one stack arg `other`, RET 4 through its tail jump) is
// mocked: it logs this and other, then scribbles the dwords +0x192 and +0x196 of both objects (so a value read BEFORE the call would differ) and returns a random full EAX (ignored).
// EAX is `other->0x192` read after the call: compared in full. About a quarter of the cases use a single buffer with this = other + 4 (the two fields partly overlap:
// this+0x192 == other+0x196), which only agrees if the reads/stores happen in the original's order (read a, store a, read b, store b).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2OverlayCamera_vf111.cpp"

namespace {
uint32_t __fastcall M430450(void* self, void*, void* other) {
    lab::rec(0x00430450, self, other);
    lab::g_env.log.push_back(lab::get32(other, 0x192));
    lab::g_env.log.push_back(lab::get32(other, 0x196));
    lab::put32(other, 0x192, lab::ret32());
    lab::put32(other, 0x196, lab::ret32());
    lab::put32(self, 0x192, lab::ret32());
    lab::put32(self, 0x196, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004EF5A0, 43, ZHM2OverlayCamera_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EF5A0;
    lab::CallMocks cm;
    cm.mock(0x00430450, (void*)&M430450);
    cm.sites({0x004EF5A9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t buf[2][0x1D0];
    lab::Scene sc;
    sc.add(buf[0], sizeof buf[0]);
    sc.add(buf[1], sizeof buf[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, buf[0], sizeof buf[0]);
        lab::fill(c.rng, buf[1], sizeof buf[1]);
        void* self = buf[0];
        void* other = buf[1];
        switch (c.rng.below(8)) {
            case 0: self = buf[0] + 4; other = buf[0]; break;         // this+0x192 == other+0x196
            case 1: self = buf[0]; other = buf[0] + 4; break;         // other+0x192 == this+0x196
            case 2: self = other = buf[0]; break;                     // the same object
            case 3: self = buf[1]; other = buf[0]; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZHM2OverlayCamera_vf111(self, nullptr, other); });
    }
}
