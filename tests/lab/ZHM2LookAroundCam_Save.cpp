// Differential test: ZHM2LookAroundCam_Save (0x004EE7F0; thiscall, one stack argument, RET 4) against the original. Direct callees only, all __thiscall with one stack argument (RET 4):
// 0x004EAB30 (base save; ECX = this, argument = the stream), 0x0042BDC0 (>>(int) value), 0x0042BE00 (>>(bool): the zero-extended byte), 0x0042BE80 (the address of a field). The mocks log ECX
// and the argument, return a random full EAX, and in half of the cases rewrite a random field of the object (a hoisted read shows up in the log). The original ends `mov al,1`: full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZHM2LookAroundCam_Save.cpp"

namespace {
alignas(16) uint8_t g_self_4ee7f0[0x240];
bool g_scribble_4ee7f0 = false;
void scribble_4ee7f0() {
    if (!g_scribble_4ee7f0) return;
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(g_self_4ee7f0, 0x1A0 + ((r >> 4) % 0x88), lab::ret32());
}
uint32_t __fastcall MBase_4ee7f0(void* self, void*, uint32_t v) { lab::rec(0x004EAB30, self, v); scribble_4ee7f0(); return lab::ret32(); }
uint32_t __fastcall MI_4ee7f0(void* self, void*, uint32_t v) { lab::rec(0x0042BDC0, self, v); scribble_4ee7f0(); return lab::ret32(); }
uint32_t __fastcall MB_4ee7f0(void* self, void*, uint32_t v) { lab::rec(0x0042BE00, self, v); scribble_4ee7f0(); return lab::ret32(); }
uint32_t __fastcall MP_4ee7f0(void* self, void*, uint32_t v) { lab::rec(0x0042BE80, self, v); scribble_4ee7f0(); return lab::ret32(); }
} // namespace

LAB_TEST(0x004EE7F0, 389, ZHM2LookAroundCam_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EE7F0;
    alignas(16) uint8_t stream[0x20];
    lab::CallMocks cm;
    cm.mock(0x004EAB30, (void*)&MBase_4ee7f0);
    cm.mock(0x0042BDC0, (void*)&MI_4ee7f0);
    cm.mock(0x0042BE00, (void*)&MB_4ee7f0);
    cm.mock(0x0042BE80, (void*)&MP_4ee7f0);
    cm.sites({0x004EE7F9, 0x004EE807, 0x004EE815, 0x004EE825, 0x004EE835, 0x004EE845, 0x004EE855, 0x004EE865, 0x004EE873, 0x004EE881, 0x004EE88F, 0x004EE89D, 0x004EE8AB,
              0x004EE8B9, 0x004EE8C7, 0x004EE8D7, 0x004EE8E5, 0x004EE8F3, 0x004EE901, 0x004EE90F, 0x004EE91D, 0x004EE92B, 0x004EE93B, 0x004EE94B, 0x004EE95B, 0x004EE969});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    sc.add(g_self_4ee7f0, sizeof g_self_4ee7f0);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self_4ee7f0, sizeof g_self_4ee7f0);
        lab::fill(c.rng, stream, sizeof stream);
        g_scribble_4ee7f0 = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_4ee7f0, stream); }, [&] { return h2::impl::ZHM2LookAroundCam_Save(g_self_4ee7f0, nullptr, stream); });
    }
}
