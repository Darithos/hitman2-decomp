// Differential test: ZGeomBuffer_MarkRunTime (0x00427EF0) against the original code. The allocator front end 0x004DFA10 (__cdecl, one stack argument) is mocked by a NAKED mock that, like the real
// one may, sometimes returns its ENTRY EAX unchanged (= the requested size: the original's EAX at the call): the full EAX, the stored pointer at +0x5D and the whole object are compared. The
// count at +0x20 is driven through the divide-by-constant corner values (0, 111, 112, 113, 0xFFFFFFFF ...) and random values; the base at +0x61 is random (unaligned reads/writes).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGeomBuffer_MarkRunTime.cpp"

namespace {
uint32_t __cdecl H4DFA10(uint32_t arg, uint32_t eaxIn) {
    lab::rec(0x004DFA10, nullptr, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                   // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M4DFA10() {                             // __cdecl, 1 stack arg: H4DFA10(arg, eax)
    __asm {
        push eax
        push dword ptr [esp + 8]
        call H4DFA10
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00427EF0, 54, ZGeomBuffer_MarkRunTime) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00427EF0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.sites({0x00427F19});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kN[] = {0u, 1u, 111u, 112u, 113u, 224u, 447u, 448u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0xFFFFFFFEu, 7u, 0x24924925u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(2) == 0) lab::put32(self, 0x20, kN[c.rng.below(sizeof kN / sizeof kN[0])]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGeomBuffer_MarkRunTime(self, nullptr); });
    }
}
