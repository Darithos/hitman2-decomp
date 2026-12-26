// Differential test: ZSoundAmbient_CanPlayInRoom (0x004AA9A0, __thiscall, one stack argument, RET 4) against the original code. g_pSysInterface is the lab's SysIf fixture;
// engine+0xAD8 is set equal to the argument in a quarter of the cases. this+0x86 and this+0x132 are two embedded list objects (dword 0 = a shared mock vtable): slot 5 (naked
// pass-through, no stack args: returns its entry EAX unchanged / zero / only AL written / random), slot 18 (1 arg, the buffer pointer, never logged by address), slot 20 (naked
// pass-through, 1 arg: writes the scripted `more` flag into the buffer and returns entry EAX / partial / full). 0x00424330 (GeomRefToPtr, RET 4) returns the argument `a` a third of
// the time. EAX is compared in full (AL set over the last EAX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSoundAmbient_CanPlayInRoom.cpp"

namespace {
lab::MockVT T4AA9A0_vt;
uint32_t T4AA9A0_a = 0;
uint32_t __cdecl T4AA9A0_H5(uint32_t eaxIn, void* ecxv) {
    lab::rec(5, ecxv);
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 3: return lab::ret32();
        default: return lab::ret32() & 0xFFu;
    }
}
__declspec(naked) void T4AA9A0_M5() {
    __asm {
        push ecx
        push eax
        call T4AA9A0_H5
        add  esp, 8
        ret
    }
}
void __fastcall T4AA9A0_M18(void* self, void*, uint32_t* buf) {
    lab::rec(18, self);
    buf[0] = lab::ret32();
}
uint32_t __cdecl T4AA9A0_H20(uint32_t eaxIn, void* ecxv, uint32_t* buf) {
    lab::rec(20, ecxv);
    const uint32_t ein = (eaxIn == (uint32_t)(uintptr_t)buf) ? 0x1A2B3C5Du : 0xBAD0BAD0u;   // the entry EAX must be &buf (a stack address: never returned as is)
    const uint32_t m = lab::ret32();
    buf[0] = (m & 3) == 0 ? 0u : lab::ret32() | 1u;
    switch ((m >> 4) % 3) {
        case 0: return ein;
        case 1: return (ein & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T4AA9A0_M20() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call T4AA9A0_H20
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall T4AA9A0_M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? T4AA9A0_a : lab::ret32();
}
} // namespace

LAB_TEST(0x004AA9A0, 277, ZSoundAmbient_CanPlayInRoom) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004AA9A0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&T4AA9A0_M424330);
    cm.sites({0x004AAA1E, 0x004AAA8D});
    if (!cm.ok()) c.fail("call mock setup failed");
    T4AA9A0_vt.set(5, (void*)&T4AA9A0_M5);
    T4AA9A0_vt.set(18, (void*)&T4AA9A0_M18);
    T4AA9A0_vt.set(20, (void*)&T4AA9A0_M20);
    alignas(16) uint8_t self[0x1C0];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0x86, T4AA9A0_vt.slot);
        lab::putp(self, 0x132, T4AA9A0_vt.slot);
        sys.fill(c.rng);
        const uint32_t a = c.rng.u32();
        T4AA9A0_a = a;
        if (c.rng.below(4) == 0) lab::put32(sys.engine, 0xAD8, a);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZSoundAmbient_CanPlayInRoom(self, nullptr, a); });
    }
}
