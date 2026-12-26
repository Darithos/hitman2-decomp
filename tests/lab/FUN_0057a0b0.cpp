// Differential test: FUN_0057a0b0 (0x0057A0B0, __thiscall(a1, a2), RET 8, save of an object to a stream) against the original code. this = a 0x100-byte random block,
// a1 = a random block whose +0x15 dword is the stream (a random value: only logged), g_pSysInterface through lab::SysIf (the receiver of 0x00424310 is [sys+0x98]).
// All callees are __thiscall mocks that log ECX and their arguments: 0x005DE790 (2 args, RET 8), 0x00424310 (1 arg, RET 4), the operator<< family 0x0042BE00 /
// 0x0042BE80 / 0x0042BEC0 / 0x0042BDC0 (1 arg, RET 4). Every mock returns a random value, so a chained call that used the stream instead of the previous result,
// or a swapped argument, shows in the log. EAX = the last 0x0042BDC0 result (full).
// LIMIT: the real stream writes are not run.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0057a0b0.cpp"

LAB_TEST(0x0057A0B0, 340, FUN_0057a0b0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, uint32_t);
    const Fn original = (Fn)0x0057A0B0;
    lab::CallMocks cm;
    cm.mock(0x005DE790, (void*)&lab::MockU32<0x005DE790, uint32_t, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BEC0, (void*)&lab::MockU32<0x0042BEC0, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0057A0C0, 0x0057A0D8, 0x0057A0F2, 0x0057A117, 0x0057A11E, 0x0057A125, 0x0057A12C, 0x0057A133, 0x0057A13A, 0x0057A149, 0x0057A150, 0x0057A169,
              0x0057A170, 0x0057A177, 0x0057A182, 0x0057A18A, 0x0057A192, 0x0057A1A7, 0x0057A1AE, 0x0057A1C7, 0x0057A1CE, 0x0057A1EA, 0x0057A1F1, 0x0057A1F8});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) static uint8_t self[0x100], a1[0x20];
    static lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(a1, sizeof a1);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, a1, sizeof a1);
        sys.fill(c.rng);
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, a1, a2); }, [&] { return h2::impl::FUN_0057a0b0(self, nullptr, a1, a2); });
    }
}
