// Differential test: FUN_005e75d0 (0x005E75D0, __thiscall, ONE stack argument a1, RET 4) against the original.
// this -> [this+0x84] = the list block (logged as ECX of 0x005E9260). Direct calls mocked:
//  * 0x005E9260 (site 0x005E75E0, __thiscall, RET 4, one argument): logs ECX and a1; returns 0 (a quarter of the time) or the record block `rec` (random bytes,
//    [rec+8] = the third argument of slot 17);
//  * 0x005DF570 (site 0x005E75EF, no argument, plain RET; it reads no register, so a __cdecl mock): logs and returns the factory block `fac`.
// Virtual mocks (one MockVT on `fac`, `obj1`, `obj2`): slot 17 (+0x44, pops 12) is a NAKED pass-through that logs ECX, its three arguments and its ENTRY EAX and
// returns that entry EAX (= fac: callee-EAX rule) / 0 / obj1 / obj2; slot 18 (+0x48, pops 8) logs ECX and its two arguments and returns random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e75d0.cpp"

namespace {
uint8_t* v5e7_rec = nullptr;
uint8_t* v5e7_fac = nullptr;
uint8_t* v5e7_o1 = nullptr;
uint8_t* v5e7_o2 = nullptr;
uint32_t __fastcall v5e7_M9260(void* self, void* /*edx*/, uint32_t a) {
    lab::rec(0x005E9260, self, a);
    return (lab::ret32() % 4 == 0) ? 0u : (uint32_t)(uintptr_t)v5e7_rec;
}
void* __cdecl v5e7_MF570() {
    lab::rec(0x005DF570, nullptr);
    return v5e7_fac;
}
uint32_t __cdecl v5e7_S17(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(17, ecxIn, a, b, c3, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return (uint32_t)(uintptr_t)v5e7_o1;
        default: return (uint32_t)(uintptr_t)v5e7_o2;
    }
}
__declspec(naked) void v5e7_M17() { __asm { push dword ptr [esp + 12]
                                            push dword ptr [esp + 12]
                                            push dword ptr [esp + 12]
                                            push ecx
                                            push eax
                                            call v5e7_S17
                                            add  esp, 20
                                            ret  12 } }
uint32_t __fastcall v5e7_M18(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    lab::rec(18, self, a, b);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E75D0, 78, FUN_005e75d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E75D0;
    lab::CallMocks cm;
    cm.mock(0x005E9260, (void*)&v5e7_M9260);
    cm.mock(0x005DF570, (void*)&v5e7_MF570);
    cm.sites({0x005E75E0, 0x005E75EF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(17, (void*)&v5e7_M17);
    vt.set(18, (void*)&v5e7_M18);
    alignas(16) uint8_t self[0x90], list[0x20], rec[0x20], fac[0x20], obj1[0x20], obj2[0x20];
    v5e7_rec = rec;
    v5e7_fac = fac;
    v5e7_o1 = obj1;
    v5e7_o2 = obj2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(rec, sizeof rec);
    sc.add(fac, sizeof fac);
    sc.add(obj1, sizeof obj1);
    sc.add(obj2, sizeof obj2);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, fac, sizeof fac);
        lab::fill(c.rng, obj1, sizeof obj1);
        lab::fill(c.rng, obj2, sizeof obj2);
        lab::putp(self, 0x84, list);
        lab::putp(fac, 0, vt.slot);
        lab::putp(obj1, 0, vt.slot);
        lab::putp(obj2, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005e75d0(self, nullptr, a1); });
    }
}
