// Differential test: FUN_004cf320 (0x004CF320, __thiscall, one stack argument `obj`, RET 4) against the original code. Calls:
//  * virtual slot 115 (+0x1CC) of `obj` (one stack argument 0x002003E8, RET 4): a NAKED pass-through that logs its entry EAX (= the vtable pointer) and the argument and returns the entry EAX unchanged /
//    with a scripted AL (zero about a third of the time, so both branches of `test al,al` run) and random upper bits;
//  * 0x004D0670 (__thiscall on this, three stack arguments (obj, [this+0x4E], 0), RET 12; site 0x004CF359): a NAKED pass-through that logs ECX, the arguments and its entry EAX (= the virtual call's result)
//    and returns the entry EAX unchanged / with only AL replaced (zero about a third of the time) / random.
// [this+0x4E] is zero a quarter of the time (the first early exit). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cf320.cpp"

namespace {
uint32_t __cdecl H115(uint32_t eaxIn, void* ecxv, uint32_t a) {
    lab::rec(115, ecxv, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn;
        case 1: return lab::ret32() & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M115() {           // __thiscall, one stack argument, RET 4; EAX passes through
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H115
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H4D0670(uint32_t eaxIn, void* ecxv, uint32_t s0, uint32_t s1, uint32_t s2) {
    lab::rec(0x004D0670, ecxv, s0, s1, s2, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M4D0670() {        // __thiscall, three stack arguments, RET 12; EAX passes through
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call H4D0670
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x004CF320, 72, FUN_004cf320) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004CF320;
    lab::CallMocks cm;
    cm.mock(0x004D0670, (void*)&M4D0670);
    cm.sites({0x004CF359});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        if (i % 4 == 0) { lab::put32(self, 0x4E, 0); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::FUN_004cf320(self, nullptr, obj); });
    }
}
