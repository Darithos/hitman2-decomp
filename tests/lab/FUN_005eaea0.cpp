// Differential test: FUN_005eaea0 (0x005EAEA0, __thiscall, no argument, plain RET) against the original code: `push 0 ; push [0x006CD068] ; call [0x0063B074]` (the IAT slot of
// KERNEL32!WaitForSingleObject, __stdcall RET 8) then `neg eax ; sbb al,al ; inc al`.
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B074 (the lab's private copy of the image) with a __stdcall mock of
//   two arguments that logs both (the handle read from the global, and the timeout 0) and returns a scripted value (0, 0x102, 0xFFFFFFFF, 0x80000000, 1, random), and restores the slot afterwards.
//   That checks the global read, the arguments, the IAT slot and the NEG/SBB/INC arithmetic on the full EAX; it does NOT check what the real API does.
// The global 0x006CD068 (a HANDLE) is declared (randomised).
#include "lab.h"
#include "../../src/engine/FUN_005eaea0.cpp"

namespace {
uint32_t __stdcall MockApi(uint32_t h, uint32_t timeout) {
    lab::rec(0x0063B074u, nullptr, h, timeout);
    static const uint32_t k[] = {0u, 0u, 0x102u, 0xFFFFFFFFu, 0x80000000u, 1u, 0x100u, 0xFFFFFF00u};
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? lab::ret32() : k[(r >> 2) % (sizeof k / sizeof k[0])];
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005EAEA0, 21, FUN_005eaea0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EAEA0;
    IatPatch patch(0x0063B074, (void*)&MockApi);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.global(0x006CD068, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy); }, [&] { return h2::impl::FUN_005eaea0(dummy, nullptr); });
    }
}
