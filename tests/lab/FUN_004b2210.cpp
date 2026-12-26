// Differential test: FUN_004b2210 (0x004B2210) against the original code. tbl = [this+0x92] (a mock REFTAB object with a mock vtable); r = tbl.vf1(a1); *r = a2; return r.
// Slot 1 is a NAKED EAX pass-through mock (RET 4, the arity of REFTAB slot 1 = 0x005ADEC0) that logs its ECX, its argument and its entry EAX (= the vtable pointer) and returns either
// its entry EAX (a "callee that never writes EAX": r then is the vtable pointer, and the store lands in vt.slot[0], which is part of the Scene) or a pointer to one of two entry blocks.
// A missing EAX preload in the reimplementation shows as a different return value / store target. The mock is entered with the vtable pointer in EAX, so this also proves the thunk.
#include "lab.h"
#include "../../src/engine/FUN_004b2210.cpp"

namespace {
uint8_t* g_ent[2] = {nullptr, nullptr};
uint32_t __cdecl H1(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(1, self, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn;
        case 1: return (uint32_t)(uintptr_t)g_ent[0];
        case 2: return (uint32_t)(uintptr_t)g_ent[1];
        default: return (uint32_t)(uintptr_t)(g_ent[1] + 8);
    }
}
__declspec(naked) void M1() {                    // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H1
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B2210, 25, FUN_004b2210) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B2210;
    lab::MockVT vt;
    vt.set(1, (void*)&M1);
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t tbl[0x20];
    alignas(16) uint8_t ent0[0x20];
    alignas(16) uint8_t ent1[0x20];
    g_ent[0] = ent0;
    g_ent[1] = ent1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tbl, sizeof tbl);
    sc.add(ent0, sizeof ent0);
    sc.add(ent1, sizeof ent1);
    sc.add(&vt, sizeof vt);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::fill(c.rng, ent0, sizeof ent0);
        lab::fill(c.rng, ent1, sizeof ent1);
        lab::putp(tbl, 0, vt.slot);
        lab::putp(self, 0x92, tbl);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_004b2210(self, nullptr, a1, a2); });
    }
}
