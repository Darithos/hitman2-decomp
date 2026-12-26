// Differential test: CIngameMenu_ShowConfirmationDialog (0x00544C30, RET 4). Virtual slot 33 of this (no stack argument) returns one of two GUI objects (MockPtr; both calls). The objects' vtable:
// slot 204 (+0x330, five stack arguments: the constant 1 and the 16-byte buffer {0 from 0x004BE970, this+0x6E, 10.0f, 0} by value; RET 0x14) = MockU32, and slot 183 (+0x2DC, one stack argument,
// this+0xAC) as a NAKED pass-through that logs the entry EAX (= the receiver) and returns it unchanged / AL replaced / random, so a missing EAX preload fails. The direct callee 0x004BE970
// (__thiscall RET 4, site 0x00544C51, ECX = a STACK buffer) is mocked by a function that logs only its argument (the stack address differs between runs) and does what the real one does: stores the argument
// at [ECX]. Full EAX compared; this+0x160 is the stored output.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CIngameMenu_ShowConfirmationDialog.cpp"

namespace {
uint32_t __fastcall soi_4c30_M970(uint32_t* self, void*, uint32_t a) {
    lab::rec(0x004BE970, nullptr, a);
    *self = a;
    return lab::ret32();
}
uint32_t __cdecl soi_4c30_H183(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(183, ecxIn, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void soi_4c30_M183() { __asm { push dword ptr [esp + 4]
                                                push ecx
                                                push eax
                                                call soi_4c30_H183
                                                add  esp, 12
                                                ret  4 } }
} // namespace

LAB_TEST(0x00544C30, 91, CIngameMenu_ShowConfirmationDialog) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00544C30;
    lab::CallMocks cm;
    cm.mock(0x004BE970, (void*)&soi_4c30_M970);
    cm.sites({0x00544C51});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(33, (void*)&lab::MockPtr<33>::fn);
    vtObj.set(204, (void*)&lab::MockU32<204, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtObj.set(183, (void*)&soi_4c30_M183);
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
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::CIngameMenu_ShowConfirmationDialog(self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
