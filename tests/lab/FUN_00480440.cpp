// Differential test: FUN_00480440 (0x00480440, __thiscall, one stack argument, RET 4) against the original code. Two virtual calls through `this`:
//   slot 4 (call [vt+0x10], no stack argument, RET 0; its slot target 0x00480420 returns after `xor eax,eax` / `mov eax,..`) and slot 2 (call [vt+8], two stack arguments (a1, 0), RET 8).
// Both slots are NAKED pass-through mocks that log ECX, their stack arguments and their ENTRY EAX (slot 4: the vtable pointer, slot 2: a1) and return, like real callees, sometimes
// WITHOUT writing EAX, sometimes with only AL written, sometimes all of EAX; slot 4 returns exactly 0 in a good share of the cases (the `jz` path, EAX = 0). The vtable is a
// MockVT whose pointer is also changed between the two calls by the slot-4 mock in a quarter of the cases (the original re-reads it). Full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_00480440.cpp"

namespace {
uint8_t* g_self = nullptr;
lab::MockVT* g_vt2 = nullptr;
uint32_t __cdecl H4(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self, eaxIn);
    if (id == 4 && lab::ret32() % 4 == 0) lab::putp(g_self, 0, g_vt2->slot);   // the vtable pointer changes between the calls: slot 2 must be fetched from the NEW table
    switch (lab::ret32() % 6) {
        case 0: return eaxIn;                                                        // returns without writing EAX (a non-zero vtable pointer)
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                // only AL written
        case 2: return 0u;
        case 3: return 0u;
        case 4: return lab::ret32();
        default: return lab::ret32() & 0xFFFFFF00u;
    }
}
__declspec(naked) void M4() {           // __thiscall, no stack argument, plain RET (table 1)
    __asm {
        push eax
        push ecx
        push 4
        call H4
        add  esp, 12
        ret
    }
}
uint32_t __cdecl H2(uint32_t id, void* self, uint32_t eaxIn, const uint32_t* a, uint32_t edxIn) {
    lab::rec(id, self, a[0], a[1]);
    lab::g_env.log.push_back(eaxIn);
    lab::g_env.log.push_back(edxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M2() {           // __thiscall, two stack arguments, RET 8 (table 1)
    __asm {
        push edx
        lea  edx, [esp + 8]
        push edx
        push eax
        push ecx
        push 2
        call H2
        add  esp, 20
        ret  8
    }
}
__declspec(naked) void M2b() {          // the same for the table the vtable pointer is switched to
    __asm {
        push edx
        lea  edx, [esp + 8]
        push edx
        push eax
        push ecx
        push 22
        call H2
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x00480440, 30, FUN_00480440) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00480440;
    lab::MockVT vt, vt2;
    vt.set(4, (void*)&M4);
    vt.set(2, (void*)&M2);
    vt2.set(4, (void*)&M4);
    vt2.set(2, (void*)&M2b);
    g_vt2 = &vt2;
    alignas(16) uint8_t self[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00480440(self, nullptr, a1); });
    }
}
