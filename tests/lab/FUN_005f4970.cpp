// Differential test: FUN_005f4970 (0x005F4970) against the original code (__thiscall, no argument, plain RET). obj = [this+0x63CA] is null (EAX = 0 exactly) or a mock COM object whose vtable
// slot 12 (Play; COM convention: ECX = the vtable pointer, four stack arguments obj, 0, 0, flags: RET 0x10) is a NAKED EAX pass-through mock: it logs ECX, all four arguments and its ENTRY EAX (the
// original enters with EAX = obj) and sometimes returns without writing EAX, sometimes writes only AL. The looping flag is driven through [this+0x67] (byte, non-zero -> 1) and the dword at
// [this+0x61] (== 3 -> 1; checked only when the byte is zero), with boundary values for both (0x00000003 and its neighbours at the unaligned offset).
#include "lab.h"
#include "../../src/engine/FUN_005f4970.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t slot, uint32_t eaxIn, void* ecx, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(slot, ecx, a1, a2, a3, a4);
    lab::g_env.log.push_back(eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M12() {                   // COM Play: ECX = vtable pointer, four stack arguments (RET 0x10)
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        push 12
        call H
        add  esp, 28
        ret  16
    }
}
} // namespace

LAB_TEST(0x005F4970, 49, FUN_005f4970) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F4970;
    lab::MockVT vt;
    vt.set(12, (void*)&M12);
    static uint8_t self[0x63F0];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    static const uint32_t cmp[] = {3u, 2u, 4u, 0u, 0x00000103u, 0x03000000u, 0x80000003u, 0xFFFFFFFFu};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x63CA, c.rng.below(5) == 0 ? nullptr : obj);
        self[0x67] = (c.rng.below(2) == 0) ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::put32(self, 0x61, cmp[c.rng.below(8)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f4970(self, nullptr); });
    }
}
