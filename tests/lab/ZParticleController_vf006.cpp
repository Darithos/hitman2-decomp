// Differential test: ZParticleController_vf006 (0x00446A00) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object whose +0x14 receives the result).
// `this` is a 0x28500-byte block (the original reads this+0x2841C and writes through this+0x28018 .. this+0x28418). Direct calls mocked: 0x0043BC30 (1 arg), 0x00424310 (1 arg, full random EAX: the
// upper 24 bits of the function's result), 0x0042BDE0 (operator>>: 1 pointer arg, logs the pointer; it writes a dword through it - the FIRST call is the leading dword, the SECOND call writes the COUNT
// (0 in a quarter of the cases, else 1..120, so the pair loop runs 0..120 times and never leaves the block), later calls write random dwords). The stream object has a mock vtable (slot 6 with 2 args:
// pointer value and size); the 0x0042BDE0 mock switches the stream's vtable pointer to a second table (log ids +1000) at random: the original reads s->0 after 0x0043BC30 for the first slot-6 call and
// AGAIN after the loop for the second one.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZParticleController_vf006.cpp"

namespace {
uint8_t* g_stream = nullptr;
lab::MockVT* g_vtB = nullptr;
int g_n = 0;
uint32_t __fastcall M42BDE0(void* self, void*, uint8_t* p) {
    lab::rec(0x0042BDE0, self, p);
    const uint32_t x = lab::ret32();
    uint32_t v = lab::ret32();
    if (g_n == 1) v = (x & 3) == 0 ? 0u : 1u + v % 120u;           // the count
    if (g_n >= 2 && (x & 8)) lab::putp(g_stream, 0, g_vtB->slot);
    ++g_n;
    lab::put32(p, 0, v);
    return (uint32_t)(uintptr_t)self;
}
}

LAB_TEST(0x00446A00, 172, ZParticleController_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00446A00;
    static uint8_t self[0x28500];
    alignas(16) uint8_t strm[0x40];
    g_stream = strm;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&lab::MockU32<0x0043BC30, void*>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, const void*>::fn);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.sites({0x00446A0A, 0x00446A28, 0x00446A34, 0x00446A56, 0x00446A5E, 0x00446A90});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(6, (void*)&lab::MockU32<6, uint32_t, uint32_t>::fn);
    vtB.set(6, (void*)&lab::MockU32<1006, uint32_t, uint32_t>::fn);
    g_vtB = &vtB;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    memset(self, 0, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, 0x100);
        lab::fill(c.rng, self + 0x28000, 0x500);
        lab::fill(c.rng, strm, sizeof strm);
        sys.fill(c.rng);
        lab::putp(strm, 0, vtA.slot);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_n = 0; return original(self, strm); },
                  [&] { g_n = 0; return h2::impl::ZParticleController_vf006(self, nullptr, strm); });
    }
    g_stream = nullptr;
}
