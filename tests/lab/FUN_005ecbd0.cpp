// Differential test: FUN_005ecbd0 (0x005ECBD0): this+0x805D = min(a1, [this.vf41()+0xC4]) (signed), EAX = the stored value.
// Slot 41 of `this` is a NAKED pass-through mock (no stack argument, plain RET, as the real targets 0x005F13C0 / 0x005F1420 / 0x005F2270 / 0x005F3B50) that logs ECX and the entry EAX and
// returns the ENTRY EAX (= the vtable pointer, which is a valid readable block: the mock vtable itself) or one of two test objects: a reimplementation that does not enter the callee
// with EAX = [this] shows in the log and in the dereferenced value. The argument is driven onto the limit, limit+-1, negative and random values; both compare branches run.
#include "lab.h"
#include "../../src/engine/FUN_005ecbd0.cpp"

namespace {
uint8_t* g_objA = nullptr;
uint8_t* g_objB = nullptr;
uint32_t __cdecl H41(void* ecxv, uint32_t eaxIn) {
    lab::rec(41, ecxv, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (uint32_t)(uintptr_t)g_objA;
        default: return (uint32_t)(uintptr_t)g_objB;
    }
}
__declspec(naked) void M41() {                  // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call H41
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005ECBD0, 47, FUN_005ecbd0) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x005ECBD0;
    lab::MockVT vt;
    vt.set(41, (void*)&M41);
    static uint8_t self[0x8100];
    alignas(16) uint8_t objA[0x100];
    alignas(16) uint8_t objB[0x100];
    g_objA = objA;
    g_objB = objB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, 0x80);
        lab::fill(c.rng, self + 0x8040, 0x40);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(self, 0, vt.slot);
        const int32_t lim[3] = {(int32_t)lab::get32(objA, 0xC4), (int32_t)lab::get32(objB, 0xC4), (int32_t)(uintptr_t)vt.slot[49]};
        int32_t a = (int32_t)c.rng.u32();
        switch (c.rng.below(6)) {
            case 0: a = lim[c.rng.below(3)]; break;
            case 1: a = lim[c.rng.below(3)] + 1; break;
            case 2: a = lim[c.rng.below(3)] - 1; break;
            case 3: a = -(int32_t)c.rng.below(100); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005ecbd0(self, nullptr, a); });
    }
}
