// Differential test: FUN_00429fd0 (0x00429FD0) against the original code. __stdcall, one stack argument (a dword pointer, RET 4); ECX is not an input (random ECX is passed on both sides through
// the __fastcall cast). The loop shifts p[1] into p[0] and advances until the NEXT dword has bit 0 set; EAX = the final pointer. The array's last dword always has bit 0 set (so the loop ends in
// the block); the start index is random (also directly before a set dword: a single iteration).
#include "lab.h"
#include "../../src/engine/FUN_00429fd0.cpp"

LAB_TEST(0x00429FD0, 23, FUN_00429fd0) {
    typedef uint32_t(__stdcall * Fn)(uint32_t*);
    const Fn original = (Fn)0x00429FD0;
    alignas(16) uint32_t arr[12];
    lab::Scene sc;
    sc.add(arr, sizeof arr);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arr, sizeof arr);
        const unsigned mode = c.rng.below(4);
        if (mode == 0) for (auto& v : arr) v &= ~1u;                    // long run of even dwords
        arr[11] |= 1u;
        const unsigned start = c.rng.below(11);
        if (c.rng.below(5) == 0 && start < 10) arr[start + 1] |= 1u;    // one iteration only
        uint32_t* const p = arr + start;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_00429fd0(nullptr, nullptr, p); });
    }
}
