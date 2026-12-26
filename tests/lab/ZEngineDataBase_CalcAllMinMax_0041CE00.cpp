// Differential test: ZEngineDataBase_CalcAllMinMax_0041CE00 (0x0041CE00) against the original code. Global fixture 0x006A8C64 (g_pSysInterface, sysif.h): sys+0x98 is the engine block,
// engine+0xAD8 holds the target object (null a third of the time). this+0xBB3 (an UNALIGNED dword) is zero half of the time. The tail target (slot 167, RET 0) is a NAKED pass-through
// that returns its ENTRY EAX unchanged half of the time: the original's EAX at the jump is the SYSTEM-INTERFACE POINTER (`mov eax,[0x6A8C64]`), which the reimplementation must preload.
// The mock logs ECX and the EDX it was entered with (= the object's vtable pointer). Two different vtables alternate. The full 32-bit EAX is compared on every path.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_CalcAllMinMax_0041CE00.cpp"

namespace {
uint32_t __cdecl H(void* self, uint32_t eaxIn, uint32_t edxIn) {
    lab::rec(167u, self, edxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock167() {
    __asm {
        push edx
        push eax
        push ecx
        call H
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x0041CE00, 40, ZEngineDataBase_CalcAllMinMax_0041CE00) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041CE00;
    lab::MockVT ovtA, ovtB;
    ovtA.set(167, (void*)&Mock167);
    ovtB.set(167, (void*)&Mock167);
    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(objA, 0, ovtA.slot);
        lab::putp(objB, 0, ovtB.slot);
        const uint32_t pick = c.rng.below(3);
        lab::putp(sys.engine, 0xAD8, pick == 0 ? nullptr : ((pick == 1) ? (void*)objA : (void*)objB));
        if (c.rng.below(2)) lab::put32(self, 0xBB3, 0);
        else if (c.rng.below(4) == 0) lab::put32(self, 0xBB3, 1u << (c.rng.below(32)));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_CalcAllMinMax_0041CE00(self, nullptr); });
    }
}
