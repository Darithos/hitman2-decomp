// Differential test: FUN_005f7580 (0x005F7580) against the original code (__thiscall, no stack argument, plain RET): iterates the embedded list object O = this+0x1212 (slots 18 begin, 20 step) and
// calls this->vf13(entry, 0, 0, 0) per entry, then returns this->vf14() (EAX at that call = the last vf20 result).
//  * slot 18 mock (O): writes three scripted dwords into the iterator, logs only O (the iterator address is a stack address);
//  * slot 20 mock (O): logs O, whether the entry EAX equals the iterator pointer argument (the original's `lea eax,[esp+8]`), the iterator dwords; rewrites it[0] (zero a third of the time: ends
//    the loop), returns an entry block (never the entry EAX: that is a stack address);
//  * slot 13 mock (this, four stack arguments, result ignored): MockU32; slot 14 mock (this): NAKED pass-through, logs ECX, EAX, EDX and returns EAX / AL-patched / random.
// The unreachable O == 0 path (this == 0xFFFFEDEE) is not driven (cov_waiver in the source header).
#include "lab.h"
#include "../../src/engine/FUN_005f7580.cpp"

namespace {
alignas(16) uint8_t g_s7580_node[4][0x10];

uint32_t __fastcall S7580_M18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl S7580_H20(void* ecxv, uint32_t eaxIn, uint32_t* it) {
    lab::rec(20, ecxv, (uint32_t)(eaxIn == (uint32_t)(uintptr_t)it), it[0], it[1], it[2]);
    const uint32_t r = lab::ret32();
    it[0] = (r % 3 == 0) ? 0u : (lab::ret32() | 1u);
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    return (uint32_t)(uintptr_t)g_s7580_node[(r >> 8) & 3];
}
__declspec(naked) void S7580_M20() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call S7580_H20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl S7580_H14(void* ecxv, uint32_t eaxIn, uint32_t edxIn) {
    lab::rec(14, ecxv, eaxIn, edxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void S7580_M14() {
    __asm {
        push edx
        push eax
        push ecx
        call S7580_H14
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x005F7580, 96, FUN_005f7580) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F7580;
    lab::MockVT vt1, vt2;
    vt1.set(13, (void*)&lab::MockU32<13, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vt1.set(14, (void*)&S7580_M14);
    vt2.set(18, (void*)&S7580_M18);
    vt2.set(20, (void*)&S7580_M20);
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : g_s7580_node) sc.add(n, sizeof n);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : g_s7580_node) lab::fill(c.rng, n, sizeof n);
        lab::putp(self, 0, vt1.slot);
        lab::putp(self, 0x1212, vt2.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f7580(self, nullptr); });
    }
}
