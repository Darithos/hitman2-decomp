// Differential test: FUN_00411070 (0x00411070) against the original code. The object at this+4 has a NAKED vf7 mock (thiscall, RET 8) that logs the entry EAX (= the vtable pointer), ECX,
// the message and the VALUE behind the pointer (the same local is passed to both calls: the mock sometimes writes a dword into it, which the second call must see), and, like real
// callees, sometimes returns WITHOUT writing EAX / writes only AL / all of EAX. Full EAX (the second call's result) and the store of 0 at this+0x80 are compared.
#include "lab.h"
#include "../../src/engine/FUN_00411070.cpp"

namespace {
uint32_t __cdecl H7(uint32_t eaxIn, void* self, uint32_t msg, uint32_t* p) {
    lab::rec(7, self, msg, eaxIn, *p);
    if (lab::ret32() & 1) *p = lab::ret32();
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M7() { __asm { push dword ptr [esp + 8]
                                      push dword ptr [esp + 8]
                                      push ecx
                                      push eax
                                      call H7
                                      add  esp, 16
                                      ret  8 } }
} // namespace

LAB_TEST(0x00411070, 61, FUN_00411070) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00411070;
    lab::MockVT vt;
    vt.set(7, (void*)&M7);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 4, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00411070(self, nullptr); });
    }
}
