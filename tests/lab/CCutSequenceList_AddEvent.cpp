// Differential test: CCutSequenceList_AddEvent (0x004909F0, __thiscall, event pointer, RET 4) against the original code. Two virtual calls:
//  * slot 33 (0x84) of the EVENT: __thiscall with NO stack argument (plain RET, the real one is GetFrameNr `mov eax,[ecx+0x72] ; ret`): returns an int from a list of boundary values
//    (0, +-1, INT_MIN, INT_MAX, 2^24+1 and other values a float cannot hold exactly, random), logs ECX. The `push 0` the original issues before it is the third argument of the NEXT call.
//  * slot 32 (0x80) of the sub-object at this+0xD4: __thiscall with THREE stack arguments (event, float key, 0), RET 12, a naked EAX pass-through that sometimes returns without
//    writing EAX (the entry EAX = the slot-33 result comes back), sometimes only AL, sometimes all of EAX. It logs ECX = this+0xD4, the entry EAX and the three arguments (the float
//    as its bit pattern), so the (float)(int) conversion, the `0`, the receiver and the EAX preload are all compared.
// The original reads the sub-object's vtable pointer BEFORE the slot-33 call: in a third of the cases the slot-33 mock replaces [this+0xD4] by a second vtable whose slot 32 is a
// different mock (logged as 1032), so a reimplementation that reads it after the call fails. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/CCutSequenceList_AddEvent.cpp"

namespace {
uint8_t* g_list = nullptr;
lab::MockVT* g_vtB = nullptr;
uint32_t __fastcall M33(void* self, void*) {
    lab::rec(33, self);
    const uint32_t r = lab::ret32();
    if ((r % 3) == 0 && g_list && g_vtB) lab::putp(g_list, 0xD4, g_vtB->slot);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0x01000001u, 0x7FFFFF81u, 0xFEFFFFFFu, 0x00FFFFFFu, 0x01000003u};
    const uint32_t k = lab::ret32();
    return (k % 4 == 0) ? lab::ret32() : special[(k >> 2) % (sizeof special / sizeof special[0])];
}
uint32_t __cdecl H32(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(32, self, eaxIn, a1, a2, a3);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H32b(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(1032, self, eaxIn, a1, a2, a3);
    return lab::ret32();
}
__declspec(naked) void M32() {              // __thiscall (a1, a2, a3), RET 12: calls H32(ecx, eax, a1, a2, a3) and returns its result in EAX
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H32
        add  esp, 20
        ret  12
    }
}
__declspec(naked) void M32b() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H32b
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x004909F0, 58, CCutSequenceList_AddEvent) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004909F0;
    lab::MockVT vtEv, vtA, vtB;
    vtEv.set(33, (void*)&M33);
    vtA.set(32, (void*)&M32);
    vtB.set(32, (void*)&M32b);
    g_vtB = &vtB;
    alignas(16) uint8_t self[0x180], ev[0x40];
    g_list = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ev, sizeof ev);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ev, sizeof ev);
        lab::putp(self, 0xD4, vtA.slot);
        lab::putp(ev, 0, vtEv.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ev); }, [&] { return h2::impl::CCutSequenceList_AddEvent(self, nullptr, ev); });
    }
    g_list = nullptr;
    g_vtB = nullptr;
}
