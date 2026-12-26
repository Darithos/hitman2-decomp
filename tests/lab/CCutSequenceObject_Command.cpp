// Differential test: CCutSequenceObject_Command (0x00493DE0, __thiscall, RET 8) against the original code. Global fixture g_pSysInterface (+0x98 = the engine object, passed as ECX of the
// mocked 0x004206E0: __thiscall, 4 stack args, RET 0x10; its result is only used in AX). The mock returns a scripted id that equals the low word of `a` about half of the time; *p equals
// this+0x72 about half of the time (the p block is its own region). EAX = 0 compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CCutSequenceObject_Command.cpp"

namespace {
uint32_t cso_nextId = 0;
uint32_t __fastcall cso_M4206E0(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(0x004206E0, self, a1, a2, a3, a4);
    return cso_nextId;
}
} // namespace

LAB_TEST(0x00493DE0, 65, CCutSequenceObject_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t*);
    const Fn original = (Fn)0x00493DE0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&cso_M4206E0);
    cm.sites({0x00493DFF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t pblk[16];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pblk, sizeof pblk);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pblk, sizeof pblk);
        sys.fill(c.rng);
        const uint32_t a = c.rng.u32();
        cso_nextId = (c.rng.below(2) == 0) ? ((c.rng.u32() & 0xFFFF0000u) | (a & 0xFFFFu)) : c.rng.u32();
        if (c.rng.below(2) == 0) lab::put32(pblk, 4, lab::get32(self, 0x72));
        uint32_t* const p = reinterpret_cast<uint32_t*>(pblk + 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, p); }, [&] { return h2::impl::CCutSequenceObject_Command(self, nullptr, a, p); });
    }
}
