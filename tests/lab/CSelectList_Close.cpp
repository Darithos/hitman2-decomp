// Differential test: CSelectList_Close (0x00559E10, plain RET, thiscall without arguments). Virtual calls: slot 33 of this (returns the pointer of an engine mock object), slot 182 of that object
// (2 stack args), slot 50 of the object at this+0x6E (1 stack arg; only when the byte at this+0x125 is 0) and slot 54 of this (1 stack arg, NAKED pass-through mock: its entry EAX is the vtable
// pointer, the result is the entry EAX unchanged / with only AL replaced / random, so a missing preload fails). The byte at this+0x125 is zero about half of the time.
#include "lab.h"
#include "../../src/engine/CSelectList_Close.cpp"

namespace {
uint32_t __cdecl sc_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(54, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void sc_M54() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          call sc_H
                                          add  esp, 12
                                          ret  4 } }
} // namespace

LAB_TEST(0x00559E10, 83, CSelectList_Close) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00559E10;
    lab::MockVT vtSelf, vtEng, vtCtl;
    vtSelf.set(33, (void*)&lab::MockPtr<33>::fn);
    vtSelf.set(54, (void*)&sc_M54);
    vtEng.set(182, (void*)&lab::MockU32<182, uint32_t, uint32_t>::fn);
    vtCtl.set(50, (void*)&lab::MockU32<50, uint32_t>::fn);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t eng[0x40];
    alignas(16) uint8_t ctl[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(eng, sizeof eng);
    sc.add(ctl, sizeof ctl);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(eng);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, eng, sizeof eng);
        lab::fill(c.rng, ctl, sizeof ctl);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(eng, 0, vtEng.slot);
        lab::putp(ctl, 0, vtCtl.slot);
        lab::putp(self, 0x6E, ctl);
        if (c.rng.below(2)) self[0x125] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CSelectList_Close(self, nullptr); });
    }
}
