// Differential test: ZItemWeapon_vf208 (0x00476F20).
//   * `this` has a mock vtable: slot 203 returns the template object A (one of two); slot 192 returns the ammo object B: NULL on the first call about a third of the time (-1 path),
//     the second call (and a first call that was non-null) always returns a valid B (the original dereferences it);
//   * A's slot 205 and B's slot 192 are NAKED pass-through mocks (__thiscall RET 0) that log ECX and return one of: their ENTRY EAX unchanged, 0, a random value. The original's EAX at those
//     calls is A / B (`mov ecx,eax` keeps it), so a reimplementation that does not preload EAX like the original returns a different full EAX;
//   * the tail jump `jmp [edx+0x300]` is compared by EAX and by the log (ECX = B).
#include "lab.h"
#include "../../src/weapons/ZItemWeapon_vf208.cpp"

namespace {
int g_calls192 = 0;
void* g_B[2];
void* __fastcall Slot192Self(void* self, void*) {
    lab::rec(192u, self);
    ++g_calls192;
    const uint32_t r = lab::ret32();
    if (g_calls192 == 1 && (r % 3) == 0) return nullptr;
    return g_B[(r >> 4) & 1];
}
uint32_t __cdecl H205(void* self, uint32_t eaxIn) {
    lab::rec(205u, self);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return lab::ret32();
        default: return 0u;
    }
}
__declspec(naked) void M205() {
    __asm {
        push eax
        push ecx
        call H205
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H192B(void* self, uint32_t eaxIn) {
    lab::rec(0x1192u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M192B() {
    __asm {
        push eax
        push ecx
        call H192B
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00476F20, 65, ZItemWeapon_vf208) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00476F20;
    lab::MockVT vtSelf, vtA, vtB;
    vtSelf.set(203, (void*)&lab::MockPtr<203>::fn);
    vtSelf.set(192, (void*)&Slot192Self);
    vtA.set(205, (void*)&M205);
    vtB.set(192, (void*)&M192B);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[2][0x40];
    alignas(16) uint8_t objB[2][0x40];
    g_B[0] = objB[0];
    g_B[1] = objB[1];
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(objA[0]);
    lab::g_retPtrs.push_back(objA[1]);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 2; ++k) { sc.add(objA[k], sizeof objA[k]); sc.add(objB[k], sizeof objB[k]); }
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, objA[k], sizeof objA[k]);
            lab::fill(c.rng, objB[k], sizeof objB[k]);
            lab::putp(objA[k], 0, vtA.slot);
            lab::putp(objB[k], 0, vtB.slot);
        }
        lab::putp(self, 0, vtSelf.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { g_calls192 = 0; return original(self); }, [&] { g_calls192 = 0; return h2::impl::ZItemWeapon_vf208(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
