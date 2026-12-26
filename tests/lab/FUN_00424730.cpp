// Differential test: FUN_00424730 (0x00424730) against the original code (__thiscall, no argument, plain RET). g_pSysInterface (0x006A8C64) is tested for null (driven both ways); with a
// non-null system object: slot 68 (call [vt+0x110], ONE stack argument = this->0x14) then, if the field (RE-READ after the call) is non-null, slot 0 of that object (call [vt], argument 1). Both
// slots are NAKED mocks that log ECX, the argument and the entry EAX (= the receiver's vtable pointer) and return it unchanged / with AL replaced / random; the slot-68 mock sometimes changes
// this->0x14 (to null or to a second object) during the call. The original returns the CALLER's EAX when the global is null: called through lab::EaxThunk with the same K as `entryEax`.
// The full EAX is compared and this->0x14 must end 0.
#include "lab.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/FUN_00424730.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_obj2 = nullptr;
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H68(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(68, self, a, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: lab::put32(g_self, 0x14, 0); break;
        case 1: lab::putp(g_self, 0x14, g_obj2); break;
        default: break;
    }
    return PartialEax(eaxIn);
}
__declspec(naked) void M68() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H68
                                       add  esp, 12
                                       ret  4 } }
uint32_t __cdecl H0(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(0, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M0() { __asm { push dword ptr [esp + 4]
                                      push ecx
                                      push eax
                                      call H0
                                      add  esp, 12
                                      ret  4 } }
}

LAB_TEST(0x00424730, 47, FUN_00424730) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00424730);
    const Fn original = th.as<Fn>();
    lab::MockVT ovt;
    ovt.set(0, (void*)&M0);
    alignas(16) uint8_t self[0x40], obj[0x40], obj2[0x40];
    g_self = self; g_obj2 = obj2;
    lab::SysIf sys;
    sys.vt.set(68, (void*)&M68);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(obj2, sizeof obj2);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, obj2, sizeof obj2);
        sys.fill(c.rng);
        lab::putp(obj, 0, ovt.slot);
        lab::putp(obj2, 0, ovt.slot);
        lab::putp(self, 0x14, c.rng.below(4) == 0 ? nullptr : (void*)obj);
        if (c.rng.below(5) == 0) sc.globalPtr(0x006A8C64, nullptr, 0); else sc.globalPtr(0x006A8C64, sys.blk, sizeof sys.blk);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00424730(self, k); });
    }
}
