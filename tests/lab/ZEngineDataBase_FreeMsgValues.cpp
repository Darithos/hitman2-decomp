// Differential test: ZEngineDataBase_FreeMsgValues (0x00420B20) against the original code. The 0x402 slots at this+0xC37 are non-zero about half of the time (the direct call 0x004141A0 is mocked
// at its call site: a NAKED pass-through, __thiscall RET 4, logging ECX = the value of the global 0x006A8C64 and the slot value, returning its ENTRY EAX (= the slot value) half of the time);
// this->0x1C3F is zero or a mock object whose slot 1 (destructor, argument 1, RET 4) is a naked pass-through returning its entry EAX (= the vtable pointer) half of the time. The full EAX is
// compared, so the reimplementation only matches when it keeps the last EAX like the original in every combination (last slot zero / non-zero, object present / absent).
// Global: 0x006A8C64 is declared as a random 4-byte global (the original only passes its value on). The loop makes each traced case ~100000 single steps (the mocks run traced too), so only the
// first 120 cases run the original under the tracer (coverage) and the remaining ones (3000 in all) run it untraced: c.traced is set to its limit afterwards.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_FreeMsgValues.cpp"

namespace {
uint32_t __cdecl HD(uint32_t id, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(id, ecxv, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
#define PT_MOCK1(NAME, ID) __declspec(naked) void NAME() { __asm push dword ptr [esp + 4] __asm push eax __asm push ecx __asm push ID __asm call HD __asm add esp, 16 __asm ret 4 }
PT_MOCK1(M4141A0, 0x004141A0)
PT_MOCK1(MDtor, 1)
} // namespace

LAB_TEST(0x00420B20, 87, ZEngineDataBase_FreeMsgValues) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00420B20;
    lab::CallMocks cm;
    cm.mock(0x004141A0, (void*)&M4141A0);
    cm.sites({0x00420B3D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(1, (void*)&MDtor);
    vtB.set(1, (void*)&MDtor);
    alignas(16) uint8_t self[0x1C60];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.global(0x006A8C64);
    for (int i = 0; i < 3000; ++i) {
        if (i == 120) c.traced = 3000;                                      // stop tracing: the first cases already cover every instruction
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, (i & 1) ? vtA.slot : vtB.slot);
        sc.randomizeGlobals(c.rng);
        const uint32_t mode = c.rng.below(4);                              // density of non-zero slots
        for (uint32_t k = 0; k < 0x402; ++k)
            if (c.rng.below(4) < (mode == 0 ? 0u : mode == 3 ? 4u : 2u)) lab::put32(self, 0xC37 + 4 * k, 0);
        if (i & 4) lab::put32(self, 0xC37 + 4 * 0x401, 0);                 // last slot zero: EAX is that plain load
        else if (i & 8) lab::put32(self, 0xC37 + 4 * 0x401, c.rng.u32() | 1u);   // last slot non-zero: EAX is the 0x004141A0 result
        if (c.rng.below(3) == 0) lab::put32(self, 0x1C3F, 0); else lab::putp(self, 0x1C3F, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_FreeMsgValues(self, nullptr); });
    }
}
