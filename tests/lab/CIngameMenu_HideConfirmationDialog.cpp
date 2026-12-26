// Differential test: CIngameMenu_HideConfirmationDialog (0x00544C90, plain RET). Virtual slot 33 of this (no stack argument) returns one of two GUI objects (MockPtr; both calls). The objects' vtable:
// slot 205 (+0x334, three stack arguments: the constant 1 and the 8-byte buffer {0 from 0x004BE970, this+0x6E} by value; RET 0xC) = MockU32, and slot 185 (+0x2E4, no stack argument) as a NAKED
// pass-through that logs the entry EAX (= the receiver) and returns it unchanged / AL replaced / random, so a missing EAX preload fails. The direct callee 0x004BE970 (__thiscall RET 4, site 0x00544CAA,
// ECX = a STACK buffer) is mocked by a function that logs only its argument (the stack address differs between runs) and stores the argument at [ECX] like the real one. Full EAX compared;
// this+0x160 (set to 0xFFFFFFFF) is the stored output.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CIngameMenu_HideConfirmationDialog.cpp"

namespace {
uint32_t __fastcall soi_4c90_M970(uint32_t* self, void*, uint32_t a) {
    lab::rec(0x004BE970, nullptr, a);
    *self = a;
    return lab::ret32();
}
uint32_t __cdecl soi_4c90_H185(uint32_t eaxIn, void* ecxIn) {
    lab::rec(185, ecxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void soi_4c90_M185() { __asm { push ecx
                                                push eax
                                                call soi_4c90_H185
                                                add  esp, 8
                                                ret } }
} // namespace

LAB_TEST(0x00544C90, 75, CIngameMenu_HideConfirmationDialog) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00544C90;
    lab::CallMocks cm;
    cm.mock(0x004BE970, (void*)&soi_4c90_M970);
    cm.sites({0x00544CAA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(33, (void*)&lab::MockPtr<33>::fn);
    vtObj.set(205, (void*)&lab::MockU32<205, uint32_t, uint32_t, uint32_t>::fn);
    vtObj.set(185, (void*)&soi_4c90_M185);
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    lab::g_retPtrs = {objA, objB};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CIngameMenu_HideConfirmationDialog(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
