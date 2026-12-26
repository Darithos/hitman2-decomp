// Differential test: FUN_005558b0 (0x005558B0, `mov eax,[ecx+8] ; push eax ; call 0x004029D0 ; pop ecx ; ret`) against the original code. 0x004029D0 (__cdecl, one argument) is a NAKED EAX pass-through
// mock: it logs the argument AND the EAX it was entered with (must be the pointer itself), then returns that EAX unchanged, with only AL replaced, or a random EAX. Full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005558b0.cpp"

namespace {
uint32_t MDel_H(uint32_t eaxIn, void* p) {
    lab::rec(0x004029D0, p);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MDel() { __asm push dword ptr [esp + 4] __asm push eax __asm call MDel_H __asm add esp, 8 __asm ret }
} // namespace

LAB_TEST(0x005558B0, 11, FUN_005558b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005558B0;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&MDel);
    cm.sites({0x005558B4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], blk[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0); else lab::putp(self, 8, blk);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005558b0(self, nullptr); });
    }
}
