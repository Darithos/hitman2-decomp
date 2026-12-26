// Differential test: CCutSequenceObjects_LoadInit (0x00496C10, __thiscall, no stack argument, plain RET) against the original code. g_pSysInterface (0x006A8C64) is a declared pointer
// global. Direct callees (mocked, __thiscall): 0x00422270 (no stack argument, plain RET; returns the scene object, and in a third of the cases ALSO swaps the global to a second
// system-interface block: the original reads g_pSysInterface a second time AFTER this call for the argument of 0x00424310, so a single read fails), 0x00424310 (one stack argument,
// RET 4). The virtual call [scene vtable + 0x4C] takes two stack arguments (the ADDRESS 0x00688840 first, then the 0x00424310 result), RET 8, and is a naked EAX pass-through that
// sometimes returns WITHOUT writing EAX (the entry EAX = the 0x00424310 result comes back), sometimes only AL, sometimes all of EAX: the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceObjects_LoadInit.cpp"

namespace {
uint8_t* g_sysB = nullptr;
uint8_t* g_scene = nullptr;
uint32_t __fastcall M422270(void* self, void*) {
    lab::rec(0x00422270u, self);
    const uint32_t r = lab::ret32();
    if ((r % 3) == 0 && g_sysB) { const uint32_t p = (uint32_t)(uintptr_t)g_sysB; memcpy((void*)(uintptr_t)0x006A8C64, &p, 4); }
    return (uint32_t)(uintptr_t)g_scene;
}
uint32_t __cdecl H19(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(19, self, eaxIn, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M19() {              // __thiscall (a1, a2), RET 8: calls H19(ecx, eax, a1, a2) and returns its result in EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H19
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00496C10, 61, CCutSequenceObjects_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00496C10;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00496C20, 0x00496C39});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(19, (void*)&M19);
    alignas(16) uint8_t self[0x100], sysA[0x100], sysB[0x100], scene[0x40];
    g_sysB = sysB;
    g_scene = scene;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sysB, sizeof sysB);
    sc.add(scene, sizeof scene);
    sc.globalPtr(0x006A8C64, sysA, sizeof sysA);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sysA, sizeof sysA);
        lab::fill(c.rng, sysB, sizeof sysB);
        lab::fill(c.rng, scene, sizeof scene);
        lab::putp(scene, 0, vt.slot);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sysA);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CCutSequenceObjects_LoadInit(self, nullptr); });
    }
    g_sysB = nullptr;
    g_scene = nullptr;
}
