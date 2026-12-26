// Differential test: ZMovementGuide_ClassInit2 (0x00459730, __thiscall, no stack argument, plain RET) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, a pointer)
// -> block whose +0x98 holds the engine block, whose +0xAD8 holds the object that is called through virtual slot 144 (+0x240) with TWO stack arguments (RET 8; the log shows 0x686074, 0).
// The slot is a NAKED mock that, like a real callee, sometimes returns WITHOUT writing EAX (the entry EAX is then the g_pSysInterface pointer, which the reimplementation must have
// preloaded), sometimes writes only AL, sometimes all of EAX; the entry EAX is logged. The result is stored at this+0x454 and returned.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZMovementGuide_ClassInit2.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                      // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);             // only AL written
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H2(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(slot, self, a, b, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M144() {                 // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        push 144
        call H2
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x00459730, 43, ZMovementGuide_ClassInit2) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00459730;
    alignas(16) uint8_t self[0x480];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(144, (void*)&M144);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(sys.engine, 0xAD8, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMovementGuide_ClassInit2(self, nullptr); });
    }
}
