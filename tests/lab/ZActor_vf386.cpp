// Differential test: ZActor_vf386 (0x0046ABD0) against the original code. Virtual calls are naked mocks that log ECX AND the EAX they were entered with and that sometimes return their entry
// EAX unchanged: slot 24 of the helper at g_pSysInterface+0x189C (2 stack args, RET 8; also returns 0 sometimes) and slot 9 of this (NO stack args, plain RET: the six dwords the original
// pushed for 0x00441320 stay on the stack for that call, whose mock pops them). Direct call 0x00441320 mocked (ECX = vf9's result, six stack args). Early exits driven: helper null,
// this+0x53B zero, argument zero, slot 24 result zero. Global fixture: 0x006A8C64 through tests/lab/sysif.h.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf386.cpp"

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
uint32_t __cdecl H0(void* ecxv, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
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
__declspec(naked) void M9() {
    __asm {
        push 9
        push eax
        push ecx
        call H0
        add esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x0046ABD0, 88, ZActor_vf386) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0046ABD0;
    lab::CallMocks cm;
    cm.mock(0x00441320, (void*)&lab::MockU32<0x00441320, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0046AC19});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtHelper;
    vtSelf.set(9, (void*)&M9);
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
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(helper, 0, vtHelper.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(6) ? (void*)helper : nullptr);
        if (c.rng.below(6) == 0) { const uint32_t z = 0; memcpy(self + 0x53B, &z, 4); }
        const uint32_t arg = c.rng.below(6) ? c.rng.u32() | 1u : 0u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZActor_vf386(self, nullptr, arg); });
    }
}
