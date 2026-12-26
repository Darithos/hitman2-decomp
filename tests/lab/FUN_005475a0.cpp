// Differential test: FUN_005475a0 (0x005475A0) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> block whose +0x98 holds the engine object (tests/lab/sysif.h).
// Direct callees mocked (all __thiscall, RET 4, mocks log ECX + the argument):
//   0x00424310  GeomPtrToRef(engine, ptr)        ECX = engine object, result = random full EAX; it SOMETIMES rewrites a dword of `this` / the global pointer of the engine
//               (the original reads each field right before its own lookup, so an early or late read shows up in the log)
//   0x0042BDC0  operator<<(int)  ECX = stream    returns a random full EAX (the real one writes all of EAX: mov eax,esi); the original's EAX is (this result & ~0xFF) | 1
//   0x0042BE00  operator<<(bool) ECX = stream    the pushed value is the zero-extended byte
//   0x0042BEC0  operator<<(float*) ECX = stream  logs the pointer and the 0x24 bytes behind it (what the stream writes)
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005475a0.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];
bool g_scribble = false;

uint32_t __fastcall MockId(void* self, void*, uint32_t p) {
    lab::rec(0x00424310, self, p);
    if (g_scribble) {
        const uint32_t r = lab::ret32();
        if ((r & 7) < 3) lab::put32(g_self, 0x20 + ((r >> 4) % 0x78), lab::ret32());      // any dword of the id area (also the unaligned ones)
    }
    return lab::ret32();
}
uint32_t __fastcall MockF(void* self, void*, uint32_t p) {
    lab::rec(0x0042BEC0, self, p);
    for (int k = 0; k < 0x24; ++k) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p))[k]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005475A0, 263, FUN_005475a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005475A0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&MockId);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BEC0, (void*)&MockF);
    cm.sites({0x005475B6, 0x005475C2, 0x005475D6, 0x005475DE, 0x005475F3, 0x005475FB, 0x00547606, 0x00547613, 0x00547620, 0x0054762D, 0x00547647, 0x0054764F,
              0x00547669, 0x00547671, 0x00547691, 0x00547699});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        g_scribble = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, stream); }, [&] { return h2::impl::FUN_005475a0(g_self, nullptr, stream); });
    }
}
