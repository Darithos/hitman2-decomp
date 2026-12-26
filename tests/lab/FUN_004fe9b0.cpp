// Differential test: FUN_004fe9b0 (0x004FE9B0) against the original code. __thiscall, no stack argument, plain RET. Global 0x006A8C64 (g_pSysInterface, pointer: lab::SysIf) -> +0x98 = the engine
// object (ECX of the first call). 0x00424310 (GeomPtrToRef: __thiscall, ONE stack argument, RET 4) is mocked and logs ECX = the engine object and the geom pointer read from this+0x6E; its result is
// scripted. 0x004FE9F0 (ECX and EDX are inputs, SIX stack arguments, RET 0x18) is mocked and logs ECX, EDX and all six arguments, which include the leftover 0x64 / 0x0A pushed before the first
// call, the zero-extended word at this+0x7E and the dword at this+0x85. EAX = the second mock's result, compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004fe9b0.cpp"

namespace {
uint32_t __fastcall M4FE9F0(void* ecxv, uint32_t edx, uint32_t a, uint32_t b, uint32_t c2, uint32_t d, uint32_t e, uint32_t f) {
    lab::rec(0x004FE9F0, ecxv, edx, a, b, c2, d, e, f);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004FE9B0, 59, FUN_004fe9b0) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x004FE9B0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004FE9F0, (void*)&M4FE9F0);
    cm.sites({0x004FE9CE, 0x004FE9E3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004fe9b0(self, nullptr); });
    }
}
