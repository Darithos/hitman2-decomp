// Differential test: ZMoveOnSpline_vf199 (0x005934D0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf). The object at this+0xE2 has a mock vtable: slot 5 (no args)
// returns the count n (<= 0 in 1/3 of the cases incl. INT_MIN, else 1, small, large up to INT_MAX), slot 12 (RET 4, argument = the remainder) is a naked EAX pass-through that sometimes returns
// without writing EAX / writes only AL, so the full EAX proves the preload of ECX/EAX like the original. The system object's vtable slot 72 (2 stack args: the ADDRESS of the .data global 0x006963CC
// and 0x35F) returns a random signed value (incl. INT_MIN, -1) and, half of the time, re-points this+0xE2 at a second object so the re-read after the call is observable.
#include "lab.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf199.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_obj2 = nullptr;
uint32_t __fastcall Slot5(void* self, void*) {
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    switch (r % 8) {
        case 0: return 0u;
        case 1: return 0x80000000u;                         // INT_MIN
        case 2: return 0xFFFFFFFFu;                         // -1
        case 3: return 1u;
        case 4: return 0x7FFFFFFFu;
        case 5: return 2u + (lab::ret32() & 7u);
        case 6: return 0x80000000u | lab::ret32();          // negative
        default: return 1u + (lab::ret32() & 0xFFFFu);
    }
}
uint32_t __fastcall Slot72(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(72, self, a, b);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(g_self, 0xE2, g_obj2);
    switch ((r >> 1) % 6) {
        case 0: return 0x80000000u;
        case 1: return 0xFFFFFFFFu;
        case 2: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl HV12(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(12, ecxv, arg, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX: the original's EAX = the receiver's vtable pointer
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void MV12() {                                                 // __thiscall(ecx, 1 stack arg), RET 4: HV12(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HV12
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005934D0, 68, ZMoveOnSpline_vf199) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005934D0;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj1[0x40];
    alignas(16) uint8_t obj2[0x40];
    g_self = self;
    g_obj2 = obj2;
    lab::MockVT vt1, vt2;
    vt1.set(5, (void*)&Slot5);
    vt1.set(12, (void*)&MV12);
    vt2.set(5, (void*)&Slot5);
    vt2.set(12, (void*)&MV12);
    lab::SysIf sys;
    sys.vt.set(72, (void*)&Slot72);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj1, sizeof obj1);
    sc.add(obj2, sizeof obj2);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj1, sizeof obj1);
        lab::fill(c.rng, obj2, sizeof obj2);
        sys.fill(c.rng);
        lab::putp(obj1, 0, vt1.slot);
        lab::putp(obj2, 0, vt2.slot);
        lab::putp(self, 0xE2, obj1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMoveOnSpline_vf199(self, nullptr); });
    }
}
