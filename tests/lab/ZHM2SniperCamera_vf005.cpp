// Differential test: ZHM2SniperCamera_vf005 (0x004F3CC0) against the original code. Lab v2: all direct calls are mocked (tests/lab/callmock.h), all __thiscall RET 4:
//   0x00435730  (this, stream): random full EAX whose AL is 0 about a quarter of the time (the early exit returns that EAX unchanged, all 32 bits)
//   0x0042BE80 / 0x0042BDC0 / 0x0042BE00 / 0x0042BEC0 (stream, value|pointer): log `this` and the argument, return a random full EAX (the chained calls take the first one's
//               result as `this`; the final EAX is (result of the last 0x0042BE80 & 0xFFFFFF00) | 1 and is compared in full)
//   0x00424310  (helper, ref): returns a random value that the original pushes for the next stream call
//   0x005CA9D0  (this+0x1C7, stream): logged, result ignored
// Global fixture: 0x006A8C64 (g_pSysInterface) -> mock block (lab::SysIf) whose +0x98 holds the helper object pointer (only passed on).
// The leftover-argument trick of the original (two pushes, the callee pops one, the second call consumes the other) is visible in the log: every call records its argument.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2SniperCamera_vf005.cpp"

namespace {
uint32_t __fastcall M435730(void* self, void*, uint32_t stream) {
    lab::rec(0x00435730, self, stream);
    uint32_t r = lab::ret32();
    if ((lab::ret32() & 3) == 0) r &= 0xFFFFFF00u;                                    // AL == 0: the base class "failed"
    return r;
}
} // namespace

LAB_TEST(0x004F3CC0, 338, ZHM2SniperCamera_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F3CC0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00435730, (void*)&M435730);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, U>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, U>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, U>::fn);
    cm.mock(0x0042BEC0, (void*)&lab::MockU32<0x0042BEC0, U>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, U>::fn);
    cm.mock(0x005CA9D0, (void*)&lab::MockU32<0x005CA9D0, U>::fn);
    cm.sites({0x004F3CC9, 0x004F3CE7, 0x004F3CEE, 0x004F3D03, 0x004F3D0A, 0x004F3D1F, 0x004F3D26, 0x004F3D38, 0x004F3D4A, 0x004F3D5A, 0x004F3D72,
              0x004F3D7A, 0x004F3D88, 0x004F3D96, 0x004F3DA2, 0x004F3DB0, 0x004F3DBE, 0x004F3DCC, 0x004F3DDA, 0x004F3DEA, 0x004F3DF8, 0x004F3E06});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x260];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const st = (c.rng.u32() & 3) ? (void*)(uintptr_t)(0x30000000u + (c.rng.u32() & 0xFFFFFFu)) : (void*)(uintptr_t)c.rng.u32();   // only passed on, never dereferenced
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); }, [&] { return h2::impl::ZHM2SniperCamera_vf005(self, nullptr, st); });
    }
}
