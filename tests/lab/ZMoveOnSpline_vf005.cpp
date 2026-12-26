// Differential test: ZMoveOnSpline_vf005 (0x005920B0) against the original code. All 34 direct call sites are mocked (calls.txt); the stream's virtual slot 4 (call [edx+0x10], 2 stack
// args: pointer, 4) is a logging mock in a MockVT. Every mock logs ECX and its argument(s) and, a quarter of the time, scribbles a random dword at a random (unaligned) offset of this
// (0xC0..0x19B, or the pointer field 0x5C) so the original's read-each-field-right-before-its-call order is observable. The base writer 0x43F0B0 returns AL = 0 about a third of the time
// (random upper bits: the early path returns its whole EAX), else a non-zero AL. The final result (last 0x42BDC0 result with AL = 1) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZMoveOnSpline_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;
void scribble() {
    const uint32_t x = lab::ret32();
    if ((x & 3) == 0) {
        const uint32_t o = ((x >> 8) & 7) == 0 ? 0x5Cu : 0xC0u + ((x >> 12) % 0xDC);
        lab::put32(g_self, o, lab::ret32());
    }
}
template <uint32_t ADDR> uint32_t __fastcall M1(void* self, void*, uint32_t a) { lab::rec(ADDR, self, a); scribble(); return lab::ret32(); }
uint32_t __fastcall M_Base(void* self, void*, uint32_t s) {                      // 0x0043F0B0
    lab::rec(0x0043F0B0u, self, s);
    scribble();
    const uint32_t r = lab::ret32();
    const uint32_t m = lab::ret32() % 3;
    if (m == 0) return r & 0xFFFFFF00u;
    return (r & 0xFFFFFF00u) | ((r & 0xFF) ? (r & 0xFF) : 1u);
}
uint32_t __fastcall M_VW(void* self, void*, uint32_t p, uint32_t n) { lab::rec(0x1004u, self, p, n); scribble(); return lab::ret32(); }
}

LAB_TEST(0x005920B0, 505, ZMoveOnSpline_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005920B0;
    lab::CallMocks cm;
    cm.mock(0x0043F0B0, (void*)&M_Base);
    cm.mock(0x00596F40, (void*)&M1<0x00596F40>);
    cm.mock(0x0042BDC0, (void*)&M1<0x0042BDC0>);
    cm.mock(0x0042BE00, (void*)&M1<0x0042BE00>);
    cm.mock(0x0042BFF0, (void*)&M1<0x0042BFF0>);
    cm.mock(0x005CA9D0, (void*)&M1<0x005CA9D0>);
    cm.mock(0x0042C0B0, (void*)&M1<0x0042C0B0>);
    cm.mock(0x0042BE80, (void*)&M1<0x0042BE80>);
    cm.mock(0x0042BEC0, (void*)&M1<0x0042BEC0>);
    cm.sites({0x005920B9, 0x005920CB, 0x005920D9, 0x005920F7, 0x00592107, 0x00592117, 0x00592125, 0x00592133, 0x00592141, 0x0059214F, 0x0059215D, 0x0059216B,
              0x00592179, 0x00592185, 0x00592193, 0x005921A1, 0x005921AF, 0x005921BD, 0x005921CB, 0x005921D9, 0x005921E7, 0x005921F5, 0x00592203, 0x00592211,
              0x0059221F, 0x0059222D, 0x0059223B, 0x00592249, 0x00592257, 0x00592265, 0x00592273, 0x00592281, 0x0059228F, 0x0059229D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1A0];
    alignas(16) uint8_t out[0x20];
    lab::MockVT vt;
    vt.set(4, (void*)&M_VW);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    g_self = self;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(out, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::ZMoveOnSpline_vf005(self, nullptr, out); });
    }
}
