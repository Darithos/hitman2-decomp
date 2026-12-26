// Differential test: FUN_00588940 (0x00588940, RET 8) against the original code. Three direct calls are mocked (sites 0x0058894E, 0x00588966, 0x0058896E), all __thiscall:
//  * 0x0058A350 (RET 8: this, a1, a2): logs ECX and both arguments, then OVERWRITES [this+0x14] and the odd-offset dword [a1+0x15] with random values (about half of the time), so the
//    reimplementation must read both AFTER the call;
//  * 0x00424310 GeomPtrToRef (RET 4): ECX = [sys+0x98] (g_pSysInterface fixture lab::SysIf), argument = [this+0x14] as re-read; returns a random reference;
//  * 0x0042BDC0 operator<< (RET 4): ECX = [a1+0x15] as re-read, argument = the reference; its result is the function's EAX (the real one writes all of EAX: `mov eax,esi`).
// a1 is a block with random bytes at the odd offset 0x15 (an unaligned dword); EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00588940.cpp"

namespace {
uint32_t __fastcall F8940_Base(void* self, void*, void* a1, uint32_t a2) {
    lab::rec(0x0058A350, self, a1, a2);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(self, 0x14, lab::ret32());
    if (r & 2) lab::put32(a1, 0x15, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x00588940, 56, FUN_00588940) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00588940;
    lab::CallMocks cm;
    cm.mock(0x0058A350, (void*)&F8940_Base);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0058894E, 0x00588966, 0x0058896E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t a1[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00588940(self, nullptr, a1, a2); });
    }
}
