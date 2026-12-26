// Differential test: ZLNKWHANDS_vf328 (0x00481400) against the original code, with a mock vtable for slots 324 and 325. The full EAX (the result of vf325) is compared.
// The real implementations of these slots can return without writing all of EAX, and the original enters them with a known EAX: vf324 with the vtable pointer
// (`MOV EAX,[ESI]`), vf325 with the result of vf324. Both mocks are naked pass-throughs that see the entry EAX: in about half of the cases they return
// (entry EAX & 0xFFFFFF00) | AL, else a full random EAX. Only a reimplementation that enters both calls with the original's EAX (naked thunk) gets the upper 24 bits right.
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf328.cpp"

namespace {
uint32_t __cdecl H324(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b) {
    lab::rec(324, ecxv, a, b);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);          // only AL written: the upper 24 bits are the entry EAX
    return lab::ret32();
}
uint32_t __cdecl H325(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b) {
    lab::rec(325, ecxv, a, b);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
    return lab::ret32();
}
__declspec(naked) void M324() {                                                // __thiscall, two stack arguments, RET 8: H324(eax, ecx, a, b)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H324
        add  esp, 16
        ret  8
    }
}
__declspec(naked) void M325() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call H325
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00481400, 31, ZLNKWHANDS_vf328) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = the result of vf325(0, 0)
    const Fn original = (Fn)0x00481400;
    lab::MockVT vt;
    vt.set(324, (void*)&M324);
    vt.set(325, (void*)&M325);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf328(self, nullptr); });
    }
}
