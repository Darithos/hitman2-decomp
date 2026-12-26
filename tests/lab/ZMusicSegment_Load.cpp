// Differential test: ZMusicSegment_Load (0x004A9AF0, __thiscall, stream argument, RET 4) against the original code. No globals.
// Mocked: 0x0042BDE0 (read int*: __thiscall, ONE stack arg = destination pointer, RET 4; sites 004A9B07, 004A9B12, 004A9B1D, 004A9B28, 004A9B44, 004A9B52, 004A9B60) and 0x0042BE20
// (read byte*: same shape; site 004A9B36). Each mock logs the stream and the destination pointer (a pointer into this block, equal in both runs), writes scripted bytes (4 / 1) through it
// and returns a random FULL EAX (the real ones return the stream). The flag dword this+8 is random (bit 0x40 cleared by the function). The original ends `mov al,1`: EAX =
// (last result & 0xFFFFFF00) | 1, compared in full; the written fields and the flag dword are compared in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZMusicSegment_Load.cpp"

namespace {
alignas(16) uint8_t t_self[0x100];
uint32_t __fastcall T_MR(void* self, void*, uint32_t p) {
    lab::rec(0x0042BDE0, self, p, lab::get32(t_self, 8));   // the flag dword must already be cleared
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall T_MB(void* self, void*, uint32_t p) {
    lab::rec(0x0042BE20, self, p);
    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p)) = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A9AF0, 124, ZMusicSegment_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004A9AF0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&T_MR);
    cm.mock(0x0042BE20, (void*)&T_MB);
    cm.sites({0x004A9B07, 0x004A9B12, 0x004A9B1D, 0x004A9B28, 0x004A9B36, 0x004A9B44, 0x004A9B52, 0x004A9B60});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t strm[0x20];
    lab::Scene sc;
    sc.add(t_self, sizeof t_self);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, t_self, sizeof t_self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(t_self, strm); }, [&] { return h2::impl::ZMusicSegment_Load(t_self, nullptr, strm); });
    }
}
