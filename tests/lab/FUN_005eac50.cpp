// Differential test: FUN_005eac50 (0x005EAC50, TRUE REGISTER convention: ECX = a, EDX = b, no stack argument, plain RET) against the original code:
//   `mov dl,[edx] ; mov cl,[ecx] ; jmp 0x005B2340` -- only the LOW BYTES of ECX / EDX are replaced.
// The jump target 0x005B2340 (reads CL / DL, writes all of EAX with 0 / 1, plain RET) is mocked at the jmp site (0x005EAC54) as a __fastcall(ECX, EDX) mock that logs the FULL ECX and EDX
// (so the preserved upper bytes of the two pointers are compared too) and returns a random full EAX, which is the function's EAX (the real callee writes all of EAX on its only path).
// The original is entered with explicit ECX / EDX through a __fastcall pointer.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005eac50.cpp"

namespace {
uint32_t __fastcall M2340(uint32_t ecx, uint32_t edx) {
    lab::rec(0x005B2340, (void*)ecx, edx);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005EAC50, 9, FUN_005eac50) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x005EAC50;
    lab::CallMocks cm;
    cm.mock(0x005B2340, (void*)&M2340);
    cm.sites({0x005EAC54});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t ba[0x20], bb[0x20];
    lab::Scene sc;
    sc.add(ba, sizeof ba);
    sc.add(bb, sizeof bb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, ba, sizeof ba);
        lab::fill(c.rng, bb, sizeof bb);
        const uint32_t a = (uint32_t)(uintptr_t)(ba + c.rng.below(0x10)), b = (uint32_t)(uintptr_t)(bb + c.rng.below(0x10));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b); }, [&] { return h2::impl::FUN_005eac50(a, b); });
    }
}
