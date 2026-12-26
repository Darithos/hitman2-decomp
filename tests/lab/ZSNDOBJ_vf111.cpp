// Differential test: ZSNDOBJ_vf111 (0x004549D0) against the original code. Mocks: the base copy 0x0043C870 (thiscall, one stack arg, site 0x004549D9), a1's slot 115 (+0x1CC, RET 4: a NAKED
// pass-through that returns its ENTRY EAX unchanged, or a random value with AL = 0 / 1 / other; the vtable of a1 is 256-byte aligned for half of the iterations so the pass-through result has
// AL = 0 and exit 1 returns the vtable pointer itself), and the TAIL target 0x00454300 (thiscall, one stack arg, RET 4, a `jmp` site 0x00454A17: a mock that logs ECX = this+0x18's value and the
// argument and returns a random EAX). g_pSysInterface is the SysIf fixture (dword +0x189C: zero or non-zero); this+0x18 is zero or a handle. The byte at +0x20 is copied (checked by the
// post-state compare of both objects). EAX is compared in full on all four exits.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSNDOBJ_vf111.cpp"

namespace {
uint32_t __cdecl HV(void* self, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return eaxIn;
        case 2: return lab::ret32() & 0xFFFFFF00u;
        case 3: return (lab::ret32() & 0xFFFFFF00u) | 1u;
        case 4: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M115() {
    __asm {
        push dword ptr [esp + 4]
        push 115
        push eax
        push ecx
        call HV
        add  esp, 16
        ret  4
    }
}
alignas(256) lab::MockVT g_vtA;
lab::MockVT g_vtB;
} // namespace

LAB_TEST(0x004549D0, 81, ZSNDOBJ_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004549D0;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, void*>::fn);
    cm.mock(0x00454300, (void*)&lab::MockU32<0x00454300, uint32_t>::fn);
    cm.sites({0x004549D9, 0x00454A17});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtA.set(115, (void*)&M115);
    g_vtB.set(115, (void*)&M115);
    alignas(16) uint8_t self[0x40], a1[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        sys.fill(c.rng);
        lab::putp(a1, 0, (i & 1) ? g_vtA.slot : g_vtB.slot);
        if (c.rng.below(4) == 0) lab::put32(sys.blk, 0x189C, 0);            // no sound system
        if (c.rng.below(4) == 0) lab::put32(self, 0x18, 0);                 // no sound handle on this
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZSNDOBJ_vf111(self, nullptr, a1); });
    }
}
