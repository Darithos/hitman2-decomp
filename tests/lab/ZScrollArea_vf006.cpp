// Differential test: ZScrollArea_vf006 (0x004C1A80) against the original code. All direct calls are mocked (tests/lab/callmock.h):
//   0x004BF1F0  ZCONTROL base read, __thiscall(this, stream), RET 4: AL == 0 about a third of the time, RANDOM upper 24 bits either way
//   0x0042BDE0  stream >> int*, __thiscall(stream, ptr), RET 4: writes a random dword through the pointer (the callee's job). The first two pointers are the original's own stack
//               argument slot, which cannot be equal in both runs: those are logged as 0 (the value written reaches 0x00424330 and the log shows it), pointers into `this` are logged.
//   0x00424330  GeomRefToPtr, __thiscall(helper, value), RET 4: logs the helper (= [g_pSysInterface+0x98]) and the value, random full EAX (stored into this+0xA4/0xA8). In half of the
//               cases the mock RE-POINTS g_pSysInterface at a second fixture, so the second global read of the original must see the new object (a single read would not)
//   0x0042BE20  stream >> bool*, like 0x0042BDE0, random full EAX (supplies bits 8..31 of the result on the success path)
//   stream vtable slot 6 (`call [edx+0x18]`, read(ptr, 8)): MockBytesIn, fills 8 bytes of this+0xB0 and logs the pointer
// The re-pointed global is put back by Scene::restore between the two runs and re-declared every case. EAX is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZScrollArea_vf006.cpp"

namespace {
uint32_t __fastcall M4BF1F0(void* self, void*, void* stream) {
    lab::rec(0x004BF1F0, self, stream);
    uint32_t r = lab::ret32();
    switch ((r >> 8) % 3) {
        case 0:  r &= 0xFFFFFF00u; break;                  // AL == 0
        default: if ((r & 0xFF) == 0) r |= 0x21u; break;   // AL != 0
    }
    return r;
}
uint8_t* g_self = nullptr;
uint8_t* g_alt = nullptr;
bool g_flip = false;
uint32_t __fastcall MRead(void* stream, void*, void* p, uint32_t slot, uint32_t n) {
    const bool inSelf = (uint8_t*)p >= g_self && (uint8_t*)p < g_self + 0x120;
    lab::rec(slot, stream, inSelf ? (uint32_t)(uintptr_t)p : 0u);
    for (uint32_t i = 0; i < n; i += 4) { const uint32_t v = lab::ret32(); memcpy((uint8_t*)p + i, &v, n - i < 4 ? n - i : 4); }
    return lab::ret32();
}
uint32_t __fastcall M42BDE0(void* stream, void*, void* p) { return MRead(stream, nullptr, p, 0x0042BDE0, 4); }
uint32_t __fastcall M42BE20(void* stream, void*, void* p) { return MRead(stream, nullptr, p, 0x0042BE20, 1); }
uint32_t __fastcall M424330(void* self, void*, uint32_t v) {
    lab::rec(0x00424330, self, v);
    const uint32_t r = lab::ret32();
    if (g_flip) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_alt);
    return r;
}
} // namespace

LAB_TEST(0x004C1A80, 168, ZScrollArea_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C1A80;
    lab::CallMocks cm;
    cm.mock(0x004BF1F0, (void*)&M4BF1F0);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.sites({0x004C1A89, 0x004C1A9E, 0x004C1AB4, 0x004C1AC6, 0x004C1ADC, 0x004C1AF0, 0x004C1B0E, 0x004C1B1C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t stream[0x40];
    lab::MockVT svt;
    svt.set(6, (void*)&lab::MockBytesIn<6>::fn);
    lab::SysIf sys, sys2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    g_self = self;
    g_alt = sys2.blk;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, svt.slot);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);
        g_flip = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZScrollArea_vf006(self, nullptr, stream); });
    }
    g_flip = false;
}
