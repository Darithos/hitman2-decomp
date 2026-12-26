// Differential test: FUN_0052dc20 (0x0052DC20, RET 8) against the original code. g_pSysInterface (0x006A8C64, a pointer global read twice) is the ready-made lab::SysIf fixture; the engine object
// at sys+0x98 holds, at +0xAD8, a pointer to a mock object whose vtable slot 144 (0x240) takes two stack arguments (RET 8). That slot mock is a NAKED pass-through: it logs both
// arguments, ECX and its entry EAX (the original's EAX there is sys), and sometimes returns the entry EAX untouched, sometimes only AL, sometimes a full EAX; its result is the argument
// of the direct call 0x00424310 (mocked at 0x0052DC4F: __thiscall, ONE stack argument, ECX = [sys+0x98]), whose result is stored at this+0x80 and returned. The two stack arguments of the
// function itself are random and ignored.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0052dc20.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
uint32_t __cdecl H240(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(144, self, a, b, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M144() {                 // __thiscall, two stack arguments (RET 8); EAX = entry EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H240
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0052DC20, 62, FUN_0052dc20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0052DC20;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x0052DC4F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t obj[0x40];
    lab::MockVT ovt;
    ovt.set(144, (void*)&M144);
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, ovt.slot);
        lab::putp(sys.engine, 0xAD8, obj);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0052dc20(self, nullptr, a1, a2); });
    }
}
