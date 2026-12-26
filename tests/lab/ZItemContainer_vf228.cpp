// Differential test: ZItemContainer_vf228 (0x00479AB0) against the original code. The direct calls 0x005B2B40 / 0x005B3060 and the target's virtual slot 8 are mocked.
// 0x005B2B40 returns zero about half of the time (EAX must then be exactly 0). The 0x005B3060 mock sometimes replaces the target's vtable pointer: the original
// loaded the vtable BEFORE that call and keeps it in EBX, so the slot-8 call must still go to the OLD vtable (the second vtable logs a different id).
//
// EAX at the slot-8 call (review fix): the original calls `[EBX+0x20]` with EAX = s, the result of 0x005B3060 (`PUSH EAX` of the same value is the second stack argument). Many
// real slot-8 methods return without writing EAX (a bare `ret`, 0x00403FE0) or write only AL, which hands the caller's EAX back. The slot-8 mocks are therefore NAKED pass-through
// stubs (the EAX at the call is handed to a handler): about one call in four they return WITHOUT touching EAX, one in four write only AL, the rest return a full scripted EAX.
// The full 32-bit EAX is compared, so a wrong EAX at the call is detected (mutation: preloading EAX with the string constant instead of s fails ~1000 cases). Note: a plain C++ call
// still passes with MSVC 19.36 /O2, because s is the previous call's result and the compiler pushes it straight from EAX; the thunk makes that independent of the code generator.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf228.cpp"

namespace {
uint8_t* g_target = nullptr;
lab::MockVT* g_vtB = nullptr;
uint32_t __fastcall M5B3060(void* self, void*) {                            // this = container + 0x8C
    lab::rec(0x005B3060, self);
    if (lab::ret32() & 1) lab::putp(g_target, 0, g_vtB->slot);
    return lab::ret32();
}

// slot 8 of the target (RET 8): args (0x006875CC, s). eaxIn = the EAX the caller had at the call.
uint32_t __cdecl H8(uint32_t slot, void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(slot, self, a[0], a[1]);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                                   // bare ret: the caller's EAX comes back
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // only AL written
    default: return lab::ret32();                                           // EAX fully written
    }
}
__declspec(naked) void M8A() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 8
        call H8
        add  esp, 16
        ret  8
    }
}
__declspec(naked) void M8B() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        push 0x1008
        call H8
        add  esp, 16
        ret  8
    }
}
}

LAB_TEST(0x00479AB0, 50, ZItemContainer_vf228) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00479AB0;
    lab::MockVT vtA, vtB;
    vtA.set(8, (void*)&M8A);                                                 // args: (0x006875CC, string result); naked EAX pass-through
    vtB.set(8, (void*)&M8B);                                                 // distinguishable if the wrong vtable is used
    alignas(16) uint8_t cont[0x100], target[0x40];
    g_target = target;
    g_vtB = &vtB;
    lab::CallMocks cm;
    cm.mock(0x005B2B40, (void*)&lab::MockZ<0x005B2B40>::fn);                 // __thiscall, no stack args, zero / non-zero
    cm.mock(0x005B3060, (void*)&M5B3060);                                    // __thiscall, no stack args
    cm.sites({0x00479AB9, 0x00479ACC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(cont, sizeof cont);
    sc.add(target, sizeof target);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, cont, sizeof cont);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(target, 0, vtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(cont, target); }, [&] { return h2::impl::ZItemContainer_vf228(cont, nullptr, target); });
    }
}
