// Differential test: ZProjectMarks_RemoveActive (0x0044D360) against the original code. The active list at this+0x48 (count at +0x30) receives the argument; the tail-jump target 0x0044D0F0
// (__thiscall, RET 4) is mocked at the `jmp` site (0x0044D376) and logs ECX and the argument; its full EAX is compared. In a sixth of the cases the array is placed so that arr[count] IS the
// count field (arr = this + 0x30 - 4*count): the original stores first and then `inc dword [this+0x30]` re-reads the stored value.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZProjectMarks_RemoveActive.cpp"

LAB_TEST(0x0044D360, 27, ZProjectMarks_RemoveActive) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044D360;
    lab::CallMocks cm;
    cm.mock(0x0044D0F0, (void*)&lab::MockU32<0x0044D0F0, uint32_t>::fn);
    cm.sites({0x0044D376});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], arr[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        const uint32_t idx = c.rng.below(0x10);
        lab::put32(self, 0x30, idx);
        if (c.rng.below(6) == 0 && idx <= 0x0C) lab::putp(self, 0x48, self + 0x30 - 4 * idx);   // arr[idx] aliases the count field
        else lab::putp(self, 0x48, arr);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZProjectMarks_RemoveActive(self, nullptr, a); });
    }
}
