// Differential test: STimeSliceControl_SetStartTime (0x00598BA0, __thiscall, no argument, plain RET) against the original code. g_pSysInterface (0x006A8C64, pointer, sysif.h fixture) points
// at a block with a mock vtable; slot 75 (offset 0x12C) is a NAKED pass-through mock (thiscall, two stack arguments, RET 8) that logs ECX, its entry EAX (must be the vtable pointer) and
// both arguments (0x006965AC, 0x23), and returns the entry EAX unchanged / with only AL replaced / random. The result is stored at [this] and returned: both compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/STimeSliceControl_SetStartTime.cpp"

namespace {
uint32_t __cdecl H75(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(75u, ecxv, eaxIn, a, b);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M75() {                   // thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H75
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00598BA0, 28, STimeSliceControl_SetStartTime) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00598BA0;
    alignas(16) uint8_t self[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    sys.vt.set(75, (void*)&M75);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::STimeSliceControl_SetStartTime(self, nullptr); });
    }
}
