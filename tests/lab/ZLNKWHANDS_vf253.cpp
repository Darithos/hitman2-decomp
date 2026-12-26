// Differential test: ZLNKWHANDS_vf253 (0x00480960) against the original code. FULL EAX compared.
//   * 0x00471820 (__thiscall, no stack args, plain RET) is mocked; its result is dead.
//   * slot 288 (the real target 0x00481CA0, no stack args) is a NAKED EAX-dependent mock: it sometimes returns its entry EAX untouched (= the vtable pointer the original loaded with
//     `mov eax,[esi]`), sometimes replaces only AL or only AX, sometimes writes a full random EAX. The partial cases are right only if the reimplementation preloads EAX like the original.
//   * 0x0046FB30 (the two sub-object calls) runs FOR REAL: it begins with the real 0x0046FE10 (`mov al,[ecx]`), returns the entry EAX with AL = 0 when that byte is 0, and otherwise calls
//     0x0046FE40 -- the only inner call that is mocked (site 0x0046FB43), again with a naked EAX-dependent mock (RET 4). So the whole EAX chain slot 288 -> 0x0046FB30 -> 0x0046FB30 is checked
//     against the real callee code, not against my reading of it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf253.cpp"

namespace {
uint32_t mix(uint32_t eaxIn) {                      // what a callee that may leave EAX alone does
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);          // only AX written (FNSTSW AX style)
        default: return lab::ret32();                                             // a full write
    }
}
uint32_t __cdecl H288(void* self, uint32_t eaxIn) {
    lab::rec(288, self);
    return mix(eaxIn);
}
__declspec(naked) void M288() {             // __thiscall, no stack arguments (plain RET): H288(ecx, eax)
    __asm {
        push eax
        push ecx
        call H288
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H46FE40(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x0046FE40, self, a1);
    return mix(eaxIn);
}
__declspec(naked) void M46FE40() {          // __thiscall, one stack argument (RET 4): H46FE40(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H46FE40
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00480960, 44, ZLNKWHANDS_vf253) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00480960;
    typedef uint32_t U;
    lab::MockVT vt;
    vt.set(288, (void*)&M288);
    lab::CallMocks cm;
    cm.mock(0x00471820, (void*)&lab::MockU32<0x00471820>::fn);
    cm.mock(0x0046FE40, (void*)&M46FE40);
    cm.sites({0x00480963, 0x0046FB43});                                               // 0x0046FB43 = the `call 0x0046FE40` inside the real 0x0046FB30
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t m = c.rng.u32();
        if (m & 1) self[0x310] = 0;                                                   // the flag bytes tested by the real 0x0046FB30 (via 0x0046FE10)
        if (m & 2) self[0x378] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf253(self, nullptr); });
    }
}
