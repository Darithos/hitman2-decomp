// Differential test: FUN_00401120 (0x00401120) against the original code: `push 5 ; push 0x680674 ; push 0x68064C ; push 0 ; call [0x0063B278] (USER32!MessageBoxA) ; cmp eax,2 ; setnz al ; ret`.
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B278 (in the lab's private copy of the image) with a __stdcall mock that logs
//   the four arguments (hWnd 0, the ADDRESSES of the two .data strings, type 5) and returns a full random EAX (sometimes exactly 2, sometimes 0x..02 with other upper bits, sometimes 0/1), and restores
//   the slot afterwards. That checks the right slot, the arguments and their order, the call, and that ONLY AL is replaced (EAX bits 8..31 = the API's). The real MessageBoxA is not exercised.
//   The two string globals are only passed by address: nothing to declare.
#include "lab.h"
#include "../../src/engine/FUN_00401120.cpp"

namespace {
uint32_t __stdcall MockApi(uint32_t hwnd, const void* text, const void* caption, uint32_t type) {
    lab::rec(0x0063B278u, nullptr, hwnd, text, caption, type);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 2u;                                   // IDCANCEL: AL = 0, upper bits 0
        case 1: return (lab::ret32() & 0xFFFFFF00u) | 2u;    // low byte 2, upper bits random (AL must come out 0)
        case 2: return lab::ret32();                         // anything
        default: return lab::ret32() & 3u;                   // 0..3
    }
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

LAB_TEST(0x00401120, 27, FUN_00401120) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00401120;
    IatPatch patch(0x0063B278, (void*)&MockApi);
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00401120(); });
    }
}
