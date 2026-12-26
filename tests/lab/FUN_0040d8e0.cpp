// Differential test: FUN_0040d8e0 (0x0040D8E0) against the original code. thiscall, no stack arguments; writes the vtable pointer, calls FUN_0040e8f0 (mocked at its call site 0x0040D8E9 by a
// NAKED pass-through: thiscall, no stack argument, logs ECX, returns its entry EAX unchanged / only AL / a full EAX, and sometimes changes this+8 to prove it is read AFTER the call), then
// deletes the object at this+8 through slot 0 (argument 1; naked pass-through mock, RET 4, same EAX behaviour). Entered through lab::EaxThunk with a random entry EAX; full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040d8e0.cpp"

namespace {
uint8_t* g_objA = nullptr;
uint8_t* g_objB = nullptr;
uint32_t __cdecl HDel(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0, self, a1);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MDel() {    // thiscall, one stack argument (RET 4); EAX = entry EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HDel
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl HE8F0(void* self, uint32_t eaxIn) {
    lab::rec(0x0040E8F0, self);
    const uint32_t m = lab::ret32();
    switch (m % 4) {                                   // the callee may change this+8 (the original reads it after the call)
        case 0: lab::put32(self, 8, 0); break;
        case 1: lab::putp(self, 8, g_objA); break;
        case 2: lab::putp(self, 8, g_objB); break;
        default: break;
    }
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void ME8F0() {    // thiscall, no stack argument (RET); EAX = entry EAX
    __asm {
        push eax
        push ecx
        call HE8F0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0040D8E0, 29, FUN_0040d8e0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0040D8E0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0040E8F0, (void*)&ME8F0);
    cm.sites({0x0040D8E9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&MDel);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t objA[0x20];
    alignas(16) uint8_t objB[0x20];
    g_objA = objA;
    g_objB = objB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        switch (c.rng.below(3)) {
            case 0: lab::put32(self, 8, 0); break;
            case 1: lab::putp(self, 8, objA); break;
            default: lab::putp(self, 8, objB); break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040d8e0(self, k); });
    }
}
