// Differential test: FUN_005ed010 (0x005ED010): h = CreateEventA(0,0,0,0) through the IAT slot 0x0063B078; [0x006CD068] = h; r1 = 0x005F99F0(this) (entered with EAX = h);
// if (AL of r1 == 0) EAX = r1 in full; else r2 = this.vf35() (entered with EAX = the vtable pointer) and EAX = (r2 & 0xFFFFFF00) | (AL(r2) != 0).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B078 with a __stdcall mock (four arguments, pops 16) that logs
//   all four (they must be zero) and returns a random full EAX, and restores the slot afterwards; the real CreateEventA is not exercised.
//  * 0x005F99F0 (__thiscall, no stack argument, plain RET) is mocked at its call site 0x005ED028 and slot 35 of `this` (the real targets write only AL: `mov al,1`, `setnz al`) is mocked, both
//    by NAKED EAX pass-throughs that log ECX and the entry EAX and return it unchanged, partially rewritten (AL zero or not) or fully rewritten: the full EAX is compared on all three paths
//    (callee failed, callee ok + vf35 zero, callee ok + vf35 non-zero). The handle global 0x006CD068 is declared (written; compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ed010.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r % 5) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        case 3: return (eaxIn & 0xFFFFFF00u) | 1u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H(uint32_t id, void* ecxv, uint32_t eaxIn) {
    lab::rec(id, ecxv, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M99F0() {                // __thiscall, no stack argument, plain RET
    __asm {
        push edx
        push eax
        push ecx
        push 0x005F99F0
        call H
        add  esp, 12
        pop  edx
        ret
    }
}
__declspec(naked) void M35() {                  // __thiscall, no stack argument, plain RET
    __asm {
        push edx
        push eax
        push ecx
        push 35
        call H
        add  esp, 12
        pop  edx
        ret
    }
}
uint32_t __stdcall MockApi(uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x0063B078u, nullptr, a, b, c2, d);
    return lab::ret32();
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x005ED010, 52, FUN_005ed010) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ED010;
    IatPatch patch(0x0063B078, (void*)&MockApi);
    lab::CallMocks cm;
    cm.mock(0x005F99F0, (void*)&M99F0);
    cm.sites({0x005ED028});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(35, (void*)&M35);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006CD068, 4);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005ed010(self, nullptr); });
    }
}
