// Differential test: FUN_00584a70 (0x00584A70, RET 8) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> block whose +0x98 holds the engine object (sysif.h).
// Three direct callees are mocked (all __thiscall, ECX logged): 0x00588940 (a1, a2; RET 8) at 0x00584A7E, 0x00424310 (ECX = the engine object, one argument = [this+0x18]; RET 4, jmp thunk
// to 0x004283E0) at 0x00584A96, 0x0042BDC0 (ECX = [a1+0x15], one argument = the lookup result; RET 4, ends `mov eax,esi`) at 0x00584A9E. The result of the last call is the function's
// EAX (compared in full); the first call's result must be ignored. a1 is a mock block (the field at the odd offset 0x15 is random), so the receiver of the last call shows that it was read
// after the first call and from the right field.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00584a70.cpp"

LAB_TEST(0x00584A70, 56, FUN_00584a70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00584A70;
    lab::CallMocks cm;
    cm.mock(0x00588940, (void*)&lab::MockU32<0x00588940, void*, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x00584A7E, 0x00584A96, 0x00584A9E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t a1[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        sys.fill(c.rng);
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00584a70(self, nullptr, a1, a2); });
    }
}
