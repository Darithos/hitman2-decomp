// Differential test: ZMovementGuide_GetAnims (0x0045B020, __thiscall, no stack argument, plain RET) against the original code. The base lookup 0x00458F70 (__thiscall, no stack argument,
// plain RET) is mocked and, in about half of the cases, SWAPS this's vtable pointer to a second vtable (proving that the original reads the vtable AFTER that call: the log shows which
// vtable's slot 22 ran). Slot 22 (+0x58, ONE stack argument, RET 4, the log shows 0x686088) is a NAKED mock that sometimes returns WITHOUT writing EAX (entry EAX = the vtable pointer,
// which the reimplementation must have preloaded), sometimes writes only AL, sometimes all of EAX. The result is stored at this+0x470 and returned.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMovementGuide_GetAnims.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                      // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);             // only AL written
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M22a() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        push 22
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
__declspec(naked) void M22b() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        push 1022
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
lab::MockVT* g_vtB = nullptr;
uint32_t __fastcall M458F70(void* self, void*) {
    lab::rec(0x00458F70, self);
    if (lab::ret32() & 1) lab::putp(self, 0, g_vtB->slot);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0045B020, 28, ZMovementGuide_GetAnims) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045B020;
    lab::MockVT vtA, vtB;
    vtA.set(22, (void*)&M22a);
    vtB.set(22, (void*)&M22b);
    g_vtB = &vtB;
    lab::CallMocks cm;
    cm.mock(0x00458F70, (void*)&M458F70);
    cm.sites({0x0045B023});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x480];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMovementGuide_GetAnims(self, nullptr); });
    }
}
