// Differential test: ZMovementBase_Move (0x00458350, __thiscall, five stack arguments, RET 0x14) against the original code. Slot 16 is MockU32 with five stack args (RET 0x14); slot 18 is a NAKED
// pass-through mock with five stack args (RET 0x14) that logs ECX, the entry EAX (= the vtable pointer) and the five arguments and returns the entry EAX or a random value. EAX in full.
#include "lab.h"
#include "../../src/engine/ZMovementBase_Move.cpp"

namespace {
uint32_t __cdecl H18(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(18, self, eaxIn, a[0], a[1], a[2], a[3], a[4]);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M18() {               // __thiscall, 5 stack dwords, RET 0x14
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H18
        add  esp, 12
        ret  0x14
    }
}
} // namespace

LAB_TEST(0x00458350, 65, ZMovementBase_Move) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00458350;
    lab::MockVT vt;
    vt.set(16, (void*)&lab::MockU32<16, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(18, (void*)&M18);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t a[5];
        for (auto& v : a) v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a[0], a[1], a[2], a[3], a[4]); }, [&] { return h2::impl::ZMovementBase_Move(self, nullptr, a[0], a[1], a[2], a[3], a[4]); });
    }
}
