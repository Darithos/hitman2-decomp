// Differential test: FUN_00530910 (0x00530910, __thiscall, stream argument, RET 4) against the original. Mocked: 0x0054C7E0 (__thiscall RET 4; AL zero in about a quarter of the
// cases: the early exit), 0x0042BE00 / 0x0042BDC0 (__thiscall RET 4: log ECX and the value; return a scripted value, which is the ECX of the next chained 0x0042BE00 call),
// 0x00424310 (__thiscall on [g_pSysInterface+0x98], RET 4), stream slot 4 (+0x10, two arguments: logs the pointer as an offset into `this`, the count and a hash of the bytes).
// EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00530910.cpp"

namespace {
uint8_t* T530910_self = nullptr;
uint32_t __fastcall T530910_M7E0(void* ecx, void*, uint32_t s) {
    lab::rec(0x0054C7E0, ecx, s);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? (r & 0xFFFFFF00u) : r;
}
uint32_t __fastcall T530910_S4(void* self, void*, const uint8_t* p, uint32_t n) {
    uint32_t h = 2166136261u;
    for (uint32_t k = 0; k < n; ++k) h = (h ^ p[k]) * 16777619u;
    lab::rec(4, self, (uint32_t)(p - T530910_self), n, h);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00530910, 579, FUN_00530910) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00530910;
    lab::CallMocks cm;
    cm.mock(0x0054C7E0, (void*)&T530910_M7E0);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00530919, 0x00530944, 0x0053094B, 0x00530952, 0x0053096A, 0x00530972, 0x00530989, 0x00530991, 0x0053099F, 0x005309AD, 0x005309BB, 0x005309C9,
              0x005309D7, 0x005309E5, 0x005309F3, 0x00530A05, 0x00530A13, 0x00530A21, 0x00530A2F, 0x00530A3D, 0x00530A4D, 0x00530A5D, 0x00530A6D, 0x00530A95,
              0x00530A9D, 0x00530B19, 0x00530B27, 0x00530B35, 0x00530B47});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtS;
    vtS.set(4, (void*)&T530910_S4);
    alignas(16) uint8_t self[0x700];
    alignas(16) uint8_t strm[0x20];
    T530910_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        sys.fill(c.rng);
        lab::putp(strm, 0, vtS.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::FUN_00530910(self, nullptr, strm); });
    }
}
