// Differential test: FUN_00528bb0 (0x00528BB0, Save method, thiscall RET 4) against the original code. Global g_pSysInterface (0x006A8C64) is a pointer fixture (lab::SysIf: the engine object at
// +0x98). Direct callees mocked: 0x00424310 (__thiscall, ECX = engine object, one stack argument = [this+4]; real target RET 4) and two calls of 0x0042BDC0 (__thiscall, ECX = the stream,
// one stack argument; real RET 4). The member [this+0x14] is re-read after the first stream call: the mock for 0x0042BDC0 writes into [this+0x14] on its first call only through the
// scripted `poke` (a mock that changes memory), so a reimplementation that read the member too early fails. EAX = (r2 & 0xFFFFFF00) | 1 compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00528bb0.cpp"

namespace {
uint8_t* g_self = nullptr;
bool g_poke = false;
int g_stream = 0;
uint32_t __fastcall MStream(void* stream, void*, uint32_t v) {          // 0x0042BDC0: logs ECX (the stream) and the value; the first call may change [this+0x14]
    lab::rec(0x0042BDC0, stream, v);
    if (g_stream++ == 0 && g_poke) lab::put32(g_self, 0x14, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00528BB0, 55, FUN_00528bb0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00528BB0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&MStream);
    cm.sites({0x00528BC4, 0x00528BD0, 0x00528BDB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    g_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        g_poke = (i % 2) == 1;
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        // the pokes of the two runs must be identical: the stream counter restarts per run
        lab::Both(c, sc, c.rng.u32(), [&] { g_stream = 0; return original(self, stream); }, [&] { g_stream = 0; return h2::impl::FUN_00528bb0(self, nullptr, stream); });
    }
}
