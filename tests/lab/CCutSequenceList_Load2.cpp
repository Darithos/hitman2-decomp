// Differential test: CCutSequenceList_Load2 (0x00493A70, __thiscall, no stack argument, plain RET) against the original code. Two virtual calls:
//  * slot 35 (0x8C) of this: no stack argument (RET 0). The mock logs ECX and, in about a third / half of the cases, rewrites the sub-object vtable pointer at this+0xD4 (to a second
//    vtable whose slot 13 is a different mock, logged as 1013) and the dword at this+0x114: the original reads both AFTER this call, so a reimplementation that reads earlier fails.
//  * slot 13 (0x34) of the sub-object at this+0xD4: one stack argument (the value from this+0x114), RET 4, a naked EAX pass-through that sometimes returns WITHOUT writing EAX
//    (the entry EAX = the argument comes back, and is stored at this+0x100 and returned), sometimes only AL, sometimes all of EAX. ECX = this+0xD4 is logged.
// The full EAX, this+0x100 (the callee's EAX) and this+0x114 (= -1) are compared.
#include "lab.h"
#include "../../src/game/CCutSequenceList_Load2.cpp"

namespace {
lab::MockVT* g_vtB = nullptr;
uint32_t __fastcall M35(void* self, void*) {
    lab::rec(35, self);
    const uint32_t r = lab::ret32();
    if ((r % 3) == 0 && g_vtB) lab::putp(self, 0xD4, g_vtB->slot);
    if ((r % 2) == 0) lab::put32(self, 0x114, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H13(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(13, self, eaxIn, a1);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H13b(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(1013, self, eaxIn, a1);
    return lab::ret32();
}
__declspec(naked) void M13() {              // __thiscall (one argument), RET 4: calls H13(ecx, eax, a1) and returns its result in EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H13
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void M13b() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H13b
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00493A70, 51, CCutSequenceList_Load2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00493A70;
    lab::MockVT vtSelf, vtA, vtB;
    vtSelf.set(35, (void*)&M35);
    vtA.set(13, (void*)&M13);
    vtB.set(13, (void*)&M13b);
    g_vtB = &vtB;
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0xD4, vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CCutSequenceList_Load2(self, nullptr); });
    }
    g_vtB = nullptr;
}
