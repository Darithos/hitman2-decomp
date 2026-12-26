// Differential test: ZScrollArea_vf082 (0x004C1B30) against the original code. The FULL EAX is compared.
//
// Lab v2: the direct call 0x004BF0B0 (__thiscall, no stack args, plain RET) is mocked. It logs `this`, scribbles over this+0xA4 and, half of the time, SWITCHES the object's vtable
// pointer between two mock vtables A and B (the original re-reads the vtable AFTER that call: a version that used a stale vtable calls the wrong table, which shows in the log
// (slot 48 of table A logs tag 48, of table B tag 0x48B) and in the returned EAX). Its result is overwritten by the original (`mov eax,[esi]`).
//
// Slot 48 (RET 4: argument 1) is a naked EAX pass-through mock. Like the real virtual methods it sometimes returns WITHOUT writing EAX (then the EAX it was called with
// comes back: in the original that is the vtable pointer, `mov eax,[esi]`), sometimes writes only AL, sometimes a full EAX. The result is only right when the reimplementation
// preloads EAX like the original (naked thunk ZScrollArea_vf082_CallThisEax1).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollArea_vf082.cpp"

namespace {
lab::MockVT g_vtA, g_vtB;

uint32_t __cdecl H48(void* self, uint32_t eaxIn, uint32_t a1, uint32_t tag) {
    lab::rec(tag, self, a1);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M48A() {             // __thiscall (a1), RET 4: calls H48(ecx, eax, a1, 48) and returns its result in EAX
    __asm {
        push 48
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H48
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M48B() {
    __asm {
        push 0x48B
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H48
        add  esp, 16
        ret  4
    }
}
uint32_t __fastcall M4BF0B0(void* self, void*) {
    lab::rec(0x004BF0B0, self);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(self, 0, (r & 2) ? static_cast<const void*>(g_vtA.slot) : static_cast<const void*>(g_vtB.slot));
    lab::put32(self, 0xA4, lab::ret32());
    return lab::ret32();                                                       // overwritten by the original
}
} // namespace

LAB_TEST(0x004C1B30, 22, ZScrollArea_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C1B30;
    g_vtA.set(48, (void*)&M48A);
    g_vtB.set(48, (void*)&M48B);
    lab::CallMocks cm;
    cm.mock(0x004BF0B0, (void*)&M4BF0B0);
    cm.sites({0x004C1B33});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x100];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::putp(self, 0, (c.rng.u32() & 1) ? static_cast<const void*>(g_vtA.slot) : static_cast<const void*>(g_vtB.slot));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZScrollArea_vf082(self, nullptr); });
    }
}
