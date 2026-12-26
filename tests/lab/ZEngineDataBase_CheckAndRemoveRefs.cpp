// Differential test: ZEngineDataBase_CheckAndRemoveRefs (0x0041F280) against the original code. Global fixture: 0x006A8C58 (g_pSysMem) points at a mock block (two alternating mock vtables) whose slot 16
// (`mov eax,[ecx]; call [eax+0x...]`, __thiscall, no stack arguments, RET 0) is a NAKED pass-through that logs ECX and returns, half of the time, its ENTRY EAX unchanged (the vtable pointer).
// this->4 is zero (plain `ret`) or non-zero (tail `jmp` to 0x00404C80, mocked at the `jmp` site by a naked pass-through that logs ECX = this->4 and sometimes returns its entry EAX).
// The full 32-bit EAX is compared: it only matches when EAX is preloaded at both calls like the original.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_CheckAndRemoveRefs.cpp"

namespace {
uint32_t __cdecl HD(uint32_t id, void* ecxv, uint32_t eaxIn) {
    lab::rec(id, ecxv);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
#define PT_MOCK0(NAME, ID) __declspec(naked) void NAME() { __asm push eax __asm push ecx __asm push ID __asm call HD __asm add esp, 12 __asm ret }
PT_MOCK0(MSlot, 16)
PT_MOCK0(MTail, 0x00404C80)
} // namespace

LAB_TEST(0x0041F280, 28, ZEngineDataBase_CheckAndRemoveRefs) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041F280;
    lab::CallMocks cm;
    cm.mock(0x00404C80, (void*)&MTail);
    cm.sites({0x0041F296});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(16, (void*)&MSlot);
    vtB.set(16, (void*)&MSlot);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t mem[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mem, sizeof mem);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mem, sizeof mem);
        lab::putp(mem, 0, (i & 1) ? vtA.slot : vtB.slot);
        sc.globalPtr(0x006A8C58, mem, 0);
        if (c.rng.below(3) == 0) lab::put32(self, 4, 0);                 // this->4 == 0: the plain `ret` path
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_CheckAndRemoveRefs(self, nullptr); });
    }
}
