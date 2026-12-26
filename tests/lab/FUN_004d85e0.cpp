// Differential test: FUN_004d85e0 (0x004D85E0, __thiscall, RET 4). The owner [this+0x6E] and its list object [owner+0x18] are mock objects with mock vtables:
//  * list slots 18 (begin: writes the whole 12-byte iterator behind its pointer argument) and 20 (next: writes the iterator, it[0] = 0 one time in four; its result equals the key one time in four so
//    the `cmp eax,edi` exit is driven); the iterator is a stack local, so the mocks log only whether the pointer is non-null (stack addresses differ between the two runs);
//  * owner slot 129: a NAKED pass-through that, like a callee that leaves EAX alone, sometimes returns its entry EAX / only AL replaced / all of EAX: the entry EAX (the owner pointer when the list is
//    null, else the last slot-20 result) is compared through the full EAX.
// The list pointer is null in a quarter of the cases. (The EAX the original enters slots 18 / 20 with is the address of the iterator local: not comparable between the two runs, the mocks write EAX fully.)
#include "lab.h"
#include "../../src/engine/FUN_004d85e0.cpp"

namespace {
uint32_t g_key = 0;
uint32_t __fastcall stf_85e0_S18(void* self, void*, uint32_t* it) {
    lab::rec(18, self, it != nullptr);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall stf_85e0_S20(void* self, void*, uint32_t* it) {
    lab::rec(20, self, it != nullptr);
    const uint32_t r = lab::ret32();
    it[0] = (r & 3) == 0 ? 0u : (lab::ret32() | 1u); it[1] = lab::ret32(); it[2] = lab::ret32();
    return ((r >> 8) & 3) == 0 ? g_key : lab::ret32();
}
uint32_t __cdecl stf_85e0_H129(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(129, ecxv, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void stf_85e0_M129() {      // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call stf_85e0_H129
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004D85E0, 103, FUN_004d85e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D85E0;
    lab::MockVT listVt, ownerVt;
    listVt.set(18, (void*)&stf_85e0_S18);
    listVt.set(20, (void*)&stf_85e0_S20);
    ownerVt.set(129, (void*)&stf_85e0_M129);
    alignas(16) uint8_t self[0x100], owner[0x40], list[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(list, sizeof list);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, list, sizeof list);
        lab::putp(list, 0, listVt.slot);
        lab::putp(owner, 0, ownerVt.slot);
        lab::putp(self, 0x6E, owner);
        if (c.rng.u32() % 4u == 0) lab::put32(owner, 0x18, 0u); else lab::putp(owner, 0x18, list);
        g_key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, g_key); }, [&] { return h2::impl::FUN_004d85e0(self, nullptr, g_key); });
    }
}
