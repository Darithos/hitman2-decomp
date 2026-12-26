// Differential test: FUN_004d23b0 (0x004D23B0, __thiscall, RET 4). The embedded list at this+0x1EA has a mock vtable (written into the object by the test): slot 18 (begin) and slot 20 (next) write
// the whole 12-byte iterator behind their pointer argument (it[0] = 0 one time in three); they are NAKED pass-throughs (the original enters them with EAX = the vtable pointer / &it): the slot 20
// mock sometimes returns its entry EAX unchanged / only AL replaced / all of EAX, so the full EAX is compared (the pass-through of &it, a stack address, is excluded: it differs between the two
// runs, so on the first slot-20 call the mock writes EAX fully). The owner [this+0x6E] has a mock vtable with slot 71 (three stack arguments, RET 12). [this+0x2A4] is zero a quarter of the time.
// The `this+0x1EA == 0` path is dead (needs this == 0xFFFFFE16) and is not driven.
#include "lab.h"
#include "../../src/engine/FUN_004d23b0.cpp"

namespace {
uint32_t __cdecl stf_23b0_H18(void* ecxv, uint32_t eaxIn, uint32_t* it) {
    lab::rec(18, ecxv, eaxIn, it != nullptr);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl stf_23b0_H20(void* ecxv, uint32_t eaxIn, uint32_t* it) {
    const bool stackEax = (eaxIn == reinterpret_cast<uint32_t>(it));
    lab::rec(20, ecxv, stackEax ? 0xFFFFFFFFu : eaxIn, it != nullptr);
    const uint32_t r = lab::ret32();
    it[0] = (r & 3) == 0 ? 0u : (lab::ret32() | 1u); it[1] = lab::ret32(); it[2] = lab::ret32();
    if (stackEax) return lab::ret32();
    switch ((r >> 8) % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void stf_23b0_M18() {      // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call stf_23b0_H18
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void stf_23b0_M20() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call stf_23b0_H20
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004D23B0, 120, FUN_004d23b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D23B0;
    lab::MockVT listVt, ownerVt;
    listVt.set(18, (void*)&stf_23b0_M18);
    listVt.set(20, (void*)&stf_23b0_M20);
    ownerVt.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x2C0], owner[0x40], word[8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(word, sizeof word);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, word, sizeof word);
        lab::putp(self, 0x1EA, listVt.slot);                    // the embedded list object's vtable
        lab::putp(owner, 0, ownerVt.slot);
        lab::putp(self, 0x6E, owner);
        if (c.rng.u32() % 4u == 0) lab::put32(self, 0x2A4, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, word); }, [&] { return h2::impl::FUN_004d23b0(self, nullptr, word); });
    }
}
