// Differential test: ZActor_vf387 (0x0046AC30) against the original code. Virtual call: slot 24 of the helper at g_pSysInterface+0x189C, a naked mock (2 stack args, RET 8) that logs ECX AND
// the EAX it was entered with, and sometimes returns that EAX unchanged or 0. Direct call 0x00471E40 mocked (3 stack args, ECX = this). Early exits driven: helper null, this+0x53B zero,
// slot 24 result zero; the first argument is not tested by the original (zero is driven too). Global fixture: 0x006A8C64 through tests/lab/sysif.h.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf387.cpp"

namespace {
uint32_t __cdecl H2(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a1, uint32_t a2) {
    lab::rec(id, ecxv, eaxIn, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                          // returns without writing EAX
    case 1: return 0;
    default: return lab::ret32();
    }
}
__declspec(naked) void M24() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push 24
        push eax
        push ecx
        call H2
        add esp, 20
        ret 8
    }
}
} // namespace

LAB_TEST(0x0046AC30, 75, ZActor_vf387) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046AC30;
    lab::CallMocks cm;
    cm.mock(0x00471E40, (void*)&lab::MockU32<0x00471E40, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0046AC6C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtHelper;
    vtHelper.set(24, (void*)&M24);
    alignas(16) uint8_t self[0x600];
    alignas(16) uint8_t helper[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(helper, sizeof helper);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, helper, sizeof helper);
        sys.fill(c.rng);
        lab::putp(helper, 0, vtHelper.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(6) ? (void*)helper : nullptr);
        if (c.rng.below(6) == 0) { const uint32_t z = 0; memcpy(self + 0x53B, &z, 4); }
        const uint32_t a1 = c.rng.below(6) ? c.rng.u32() : 0u;
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZActor_vf387(self, nullptr, a1, a2); });
    }
}
