// Differential test: FUN_0041ba80 (0x0041BA80) against the original code: `push 0x006A8314; call [0x0063B0C8]; ret` (the IAT slot of KERNEL32!LeaveCriticalSection).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B0C8 (in the lab's private copy of the image) with a
//   __stdcall mock that logs the argument (must be the address of the global CRITICAL_SECTION 0x006A8314: the address, not a read of it) and returns a random full EAX, and restores
//   the slot afterwards. That checks: the right IAT slot, the argument pushed, the call (not a jump), and that the API's EAX is what the function returns. It does NOT check what the
//   real LeaveCriticalSection does. The global 0x006A8314 is only passed by address (no access): nothing to declare.
#include "lab.h"
#include "../../src/engine/FUN_0041ba80.cpp"

namespace {
uint32_t __stdcall MockApi(void* cs) {
    lab::rec(0x0063B0C8u, nullptr, cs);
    return lab::ret32();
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

LAB_TEST(0x0041BA80, 12, FUN_0041ba80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041BA80;
    IatPatch patch(0x0063B0C8, (void*)&MockApi);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dummy); }, [&] { return h2::impl::FUN_0041ba80(dummy, nullptr); });
    }
}
