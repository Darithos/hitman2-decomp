// Differential test: FUN_005b3a20 (0x005B3A20, __thiscall + one unused stack argument, RET 4) against the original code. `this` (block `self`, +0x104 = B) -> B has a mock vtable whose slot 4
// (0x10) is a NAKED pass-through returning EAX unchanged (the vtable pointer: callee-EAX preload), the iterator object `itObj`, or 0; the vtable pointer of B is itself laid out so that it can
// be used as an object (its dword 0 points at the iterator vtable), so the "callee left EAX untouched" outcome is drivable without a wild jump. The iterator vtable has slots 18 and 20
// (one out-pointer argument, the mocks write all 12 bytes; slot 20 writes buf[0] = 0 one time in four). Returns 0 on every path.
#include "lab.h"
#include "../../src/engine/FUN_005b3a20.cpp"

namespace {
void* g_itObj = nullptr;
uint32_t __cdecl MH4(uint32_t eaxIn, void* ecxIn) {
    lab::rec(4, ecxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (uint32_t)(uintptr_t)g_itObj;
        default: return 0u;
    }
}
__declspec(naked) void MockB4() { __asm { push ecx
                                          push eax
                                          call MH4
                                          add  esp, 8
                                          ret } }
uint32_t __fastcall M48(void* self, void*, uint32_t* out) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) out[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M50(void* self, void*, uint32_t* out) {
    lab::rec(20, self);
    const uint32_t r = lab::ret32();
    out[0] = (r % 4 == 0) ? 0u : (r | 1u);
    out[1] = lab::ret32();
    out[2] = lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x005B3A20, 80, FUN_005b3a20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B3A20;
    alignas(16) uint8_t self[0x110];
    alignas(16) uint8_t bObj[0x20];
    alignas(16) uint8_t itObj[0x20];
    lab::MockVT vtB, vtIt;
    vtIt.set(18, (void*)&M48);
    vtIt.set(20, (void*)&M50);
    vtB.set(4, (void*)&MockB4);
    vtB.slot[0] = vtIt.slot;                       // the vtable of B, taken as an object, has the iterator vtable at its dword 0
    g_itObj = itObj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(bObj, sizeof bObj);
    sc.add(itObj, sizeof itObj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, bObj, sizeof bObj);
        lab::fill(c.rng, itObj, sizeof itObj);
        lab::putp(bObj, 0, vtB.slot);
        lab::putp(itObj, 0, vtIt.slot);
        lab::putp(self, 0x104, bObj);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005b3a20(self, nullptr, arg); });
    }
}
