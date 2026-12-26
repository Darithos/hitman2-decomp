// Differential test: FUN_005fbd90 (0x005FBD90) against the original code (__thiscall, two stack arguments, RET 8). Slot 0 of the argument object (__stdcall QueryInterface: THREE stack
// arguments, RET 0xC; ECX = the vtable pointer is left over and logged) is a __fastcall mock that logs ECX and the arguments, writes a scripted pointer into the out dword (this+4: part of
// the compared block) and returns a scripted HRESULT (negative about half of the time). Slot 4 of `this` (no stack argument, plain RET) is mocked too. The flag is a BYTE: its low byte is
// driven to 0 with random upper bytes, and to non-zero.
#include "lab.h"
#include "../../src/engine/FUN_005fbd90.cpp"

namespace {
uint32_t __fastcall MQI(void* ecx, void* /*edx*/, void* a1, const void* iid, void* ppv) {
    lab::rec(0, ecx, a1, iid, ppv);
    lab::put32(ppv, 0, lab::ret32());
    const uint32_t hr = lab::ret32();
    return (hr & 1) ? (hr | 0x80000000u) : (hr & 0x7FFFFFFFu);
}
} // namespace

LAB_TEST(0x005FBD90, 55, FUN_005fbd90) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005FBD90;
    lab::MockVT vtA, vtS;
    vtA.set(0, (void*)&MQI);
    vtS.set(4, (void*)&lab::MockU32<4>::fn);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t a1[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::putp(self, 0, vtS.slot);
        lab::putp(a1, 0, vtA.slot);
        uint32_t flag = c.rng.u32();
        switch (i % 3) {
            case 0: flag &= 0xFFFFFF00u; break;          // AL = 0, upper bytes random: not called
            case 1: flag = (flag & 0xFFFFFF00u) | 1u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, flag); }, [&] { return h2::impl::FUN_005fbd90(self, nullptr, a1, flag); });
    }
}
