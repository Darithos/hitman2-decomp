// Differential test: ZScrollArea_vf005 (0x004C19E0) against the original code. All direct calls are mocked (tests/lab/callmock.h):
//   0x004BF0E0  ZCONTROL base write, __thiscall(this, stream), RET 4: AL == 0 about a third of the time, RANDOM upper 24 bits either way
//   0x00424310  GeomPtrToRef, __thiscall(helper, value), RET 4: logs the helper object (= [g_pSysInterface+0x98]) and the value, random full EAX. In half of the cases the mock
//               RE-POINTS g_pSysInterface at a second system-interface fixture, so the second `mov ecx,[0x6A8C64]` of the original must read the new object (a single read would not)
//   0x0042BDC0  stream << int, 0x0042BE00 stream << bool: log stream + value, random full EAX (the last 0x0042BE00 result supplies bits 8..31 on the success path)
//   stream vtable slot 4 (`call [edx+0x10]`, write(ptr, 8)): MockPtrBytesOut, logs pointer + the 8 bytes behind it
// The re-pointed global is put back by Scene::restore between the two runs, and the test re-declares it every case. EAX is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZScrollArea_vf005.cpp"

namespace {
uint32_t __fastcall M4BF0E0(void* self, void*, void* stream) {
    lab::rec(0x004BF0E0, self, stream);
    uint32_t r = lab::ret32();
    switch ((r >> 8) % 3) {
        case 0:  r &= 0xFFFFFF00u; break;                  // AL == 0
        default: if ((r & 0xFF) == 0) r |= 0x21u; break;   // AL != 0
    }
    return r;
}
uint8_t* g_alt = nullptr;
bool g_flip = false;
uint32_t __fastcall M424310(void* self, void*, uint32_t v) {
    lab::rec(0x00424310, self, v);
    const uint32_t r = lab::ret32();
    if (g_flip) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_alt);
    return r;
}
} // namespace

LAB_TEST(0x004C19E0, 153, ZScrollArea_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C19E0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x004BF0E0, (void*)&M4BF0E0);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, U>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, U>::fn);
    cm.sites({0x004C19E9, 0x004C1A0A, 0x004C1A12, 0x004C1A29, 0x004C1A31, 0x004C1A3F, 0x004C1A5D, 0x004C1A6D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT svt;
    svt.set(4, (void*)&lab::MockPtrBytesOut<4>::fn);
    lab::SysIf sys, sys2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    g_alt = sys2.blk;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, svt.slot);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);
        g_flip = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZScrollArea_vf005(self, nullptr, stream); });
    }
    g_flip = false;
}
