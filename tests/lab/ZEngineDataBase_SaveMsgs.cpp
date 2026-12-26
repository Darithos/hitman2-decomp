// Differential test: ZEngineDataBase_SaveMsgs (0x00420B80) against the original code. The stream is a mock object (two alternating vtables) whose slot 2 (`call [eax+8]`, 1 stack argument = 4,
// RET 4) and the direct call 0x0042BF00 (__thiscall ECX = stream, 1 stack argument = the slot value, RET 4, mocked at its call site) are NAKED pass-throughs that log ECX and the argument and
// return, half of the time (every time in one case of five), their ENTRY EAX unchanged: the first call's entry EAX is the stream's vtable pointer, every later entry EAX is the previous result, so the reimplementation only
// matches when the whole EAX chain is preloaded like the original (the full 32-bit EAX is compared). The loop is single-stepped 0x402 times per traced case, so only the first 100 cases run
// the original under the tracer (c.traced is set to its limit afterwards); 3000 cases in all.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_SaveMsgs.cpp"

namespace {
bool g_allPass = false;                       // per case: every mock returns its entry EAX (then the final EAX is the stream's vtable pointer, i.e. the first preload)
uint32_t __cdecl HD(uint32_t id, void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(id, ecxv, a1);
    const uint32_t r = lab::ret32();
    return (g_allPass || (r & 1)) ? eaxIn : lab::ret32();
}
#define PT_MOCK1(NAME, ID) __declspec(naked) void NAME() { __asm push dword ptr [esp + 4] __asm push eax __asm push ecx __asm push ID __asm call HD __asm add esp, 16 __asm ret 4 }
PT_MOCK1(M42BF00, 0x0042BF00)
PT_MOCK1(MSlot2, 2)
} // namespace

LAB_TEST(0x00420B80, 54, ZEngineDataBase_SaveMsgs) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00420B80;
    lab::CallMocks cm;
    cm.mock(0x0042BF00, (void*)&M42BF00);
    cm.sites({0x00420BA5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(2, (void*)&MSlot2);
    vtB.set(2, (void*)&MSlot2);
    alignas(16) uint8_t self[0x1C60];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        if (i == 100) c.traced = 3000;                                      // stop tracing: the first cases already cover every instruction
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, (i & 1) ? vtA.slot : vtB.slot);
        g_allPass = (i % 5) == 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZEngineDataBase_SaveMsgs(self, nullptr, stream); });
    }
}
