// Differential test: FUN_00401000 (0x00401000) against the original code: SetErrorMode(1) ; FUN_00401040 / FUN_00401120 decide ; SetErrorMode(0) ; `mov al,1` or `xor al,al`.
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B140 (KERNEL32!SetErrorMode, in the lab's private copy of the image) with a
//   __stdcall mock that logs its argument and returns a random FULL EAX, and restores the slot afterwards: the final EAX is then (API result & 0xFFFFFF00) | AL and is compared in full.
//   The two direct callees (0x00401040 at 0x0040100B / 0x0040101D, 0x00401120 at 0x00401014) are mocked at their call sites with plain __cdecl no-argument mocks (neither reads ECX) that return a random EAX whose
//   AL is zero about half of the time (so the dead-in-the-real-exe loop path 401014..401022 is driven: every instruction executes, including the loop back).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00401000.cpp"

namespace {
uint32_t AlRandom() {
    const uint32_t r = lab::ret32();
    return (r & 1u) ? ((r & 0xFFFFFF00u) | (((r >> 1) & 0xFFu) | 1u)) : (r & 0xFFFFFF00u);   // AL zero or non-zero, upper bits random
}
uint32_t __stdcall MockApi(uint32_t mode) {
    lab::rec(0x0063B140u, nullptr, mode);
    return lab::ret32();
}
uint32_t __cdecl M401040() { lab::rec(0x00401040, nullptr); return AlRandom(); }
uint32_t __cdecl M401120() { lab::rec(0x00401120, nullptr); return AlRandom(); }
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

LAB_TEST(0x00401000, 54, FUN_00401000) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00401000;
    IatPatch patch(0x0063B140, (void*)&MockApi);
    lab::CallMocks cm;
    cm.mock(0x00401040, (void*)&M401040);
    cm.mock(0x00401120, (void*)&M401120);
    cm.sites({0x0040100B, 0x00401014, 0x0040101D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00401000(); });
    }
}
