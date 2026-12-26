// Differential test: DeleteConsoleCommand (0x004E3E20) against the original code. Global fixtures: 0x006AECCC (use counter, read-modify-write), 0x006A8C64 (g_pSysInterface),
// 0x006AECC4 and 0x006AECC8 (object pointers, set to 0 by the function): the three pointers are Scene::globalPtr fixtures (mock objects with vtables, or null).
// The virtual methods are naked mocks that, like real callees may, sometimes return their ENTRY EAX unchanged (the reimplementation must preload EAX like the original).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ConstrainedParticleSystem_DeleteConsoleCommand.cpp"

namespace {
uint32_t __cdecl HDel(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t arg) {
    lab::rec(id, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MSys68() {                                  // __thiscall(ecx, 1 stack arg), RET 4: HDel(ecx, eax, 68, arg)
    __asm {
        push dword ptr [esp + 4]
        push 68
        push eax
        push ecx
        call HDel
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void MDtor0() {                                  // object slot 0: HDel(ecx, eax, 0, arg)
    __asm {
        push dword ptr [esp + 4]
        push 0
        push eax
        push ecx
        call HDel
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004E3E20, 118, ConstrainedParticleSystem_DeleteConsoleCommand) {
    typedef uint32_t(__fastcall * Fn)(void*);                      // `void __fastcall f(void)`: ECX unused; EAX compared (entry EAX through the thunk)
    lab::EaxThunk th(0x004E3E20);
    const Fn original = th.as<Fn>();
    lab::MockVT vtSys, vtObj;
    vtSys.set(68, (void*)&MSys68);
    vtObj.set(0, (void*)&MDtor0);
    alignas(16) uint8_t sysif[0x200];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::Scene sc;
    sc.add(sysif, sizeof sysif);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.global(0x006AECCC);                                         // the counter
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, sysif, sizeof sysif);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(sysif, 0, vtSys.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        sc.randomizeGlobals(c.rng);
        const uint32_t pick = c.rng.below(4);
        sc.setG<uint32_t>(0x006AECCC, pick < 2 ? 1u : pick == 2 ? 0u : c.rng.u32());   // 1 -> 0: the delete path; 0 wraps to 0xFFFFFFFF; others stay non-zero (or become 0 by chance)
        sc.globalPtr(0x006A8C64, c.rng.below(4) ? (void*)sysif : nullptr, 0);
        sc.globalPtr(0x006AECC4, c.rng.below(4) ? (void*)objA : nullptr, 0);
        sc.globalPtr(0x006AECC8, c.rng.below(4) ? (void*)objB : nullptr, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(nullptr); }, [&] { return h2::impl::ConstrainedParticleSystem_DeleteConsoleCommand(nullptr, k); });
    }
}
