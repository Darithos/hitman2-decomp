// Differential test: FUN_004b62a0 (0x004B62A0) against the original code. flag = low byte of the stack argument; if (flag) this.vf22(0x10); this[0xBC] = flag.
// The original is called through lab::EaxThunk with a random K: flag == 0 returns K (the upper bytes of the stack argument are random, only its low byte counts). Slot 22 is a NAKED
// EAX pass-through mock (RET 4, the arity of slot 22 of the MatPosAnim vtable 0x0064EBA0 = 0x0042C2B0) that logs its ECX, its argument and its entry EAX (= the vtable pointer) and returns it unchanged / with
// only AL replaced / random; full EAX compared, and the store of the flag byte is compared through the block.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004b62a0.cpp"

namespace {
uint32_t __cdecl H22(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(22, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M22() {                   // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H22
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B62A0, 30, FUN_004b62a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004B62A0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(22, (void*)&M22);
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t flag = c.rng.u32();
        switch (i % 4) {
            case 0: flag &= 0xFFFFFF00u; break;          // low byte 0 (upper bytes junk): no call
            case 1: flag = 1; break;
            case 2: flag = (flag & 0xFFFFFF00u) | 0x80u; break;
            default: break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::FUN_004b62a0(self, k, flag); });
    }
}
