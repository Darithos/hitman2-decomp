// Differential test: ZActionArbiter_vf139 (0x00461540) against the original code. Lab v2: the one direct callee 0x004029D0 is mocked. It is a __cdecl function with one stack
// argument (the pointer to free) that, in the game, can return without writing EAX (its CRT-free fallback): the mock is a naked __cdecl pass-through that gets the entry EAX and
// sometimes returns it unchanged, sometimes (entryEAX & 0xFFFFFF00) | 0x5A (AL only), otherwise a full random EAX. The original has EAX = the loaded pointer at that call, so the
// full-EAX comparison only passes if the reimplementation preloads EAX the same way. The unaligned dword at +0x111 is zero about a quarter of the time (the early `ret` with EAX = 0)
// and the free-ing path stores 0 there AFTER the call: the mock logs the dword as it is AT the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionArbiter_vf139.cpp"

namespace {
uint8_t* g_vf139Self = nullptr;
uint32_t __cdecl ZActionArbiter_vf139_H4029D0(uint32_t arg, uint32_t eaxIn) {
    lab::rec(0x004029D0, nullptr, arg);
    lab::g_env.log.push_back(lab::get32(g_vf139Self, 0x111));            // the field AT the call (still the pointer: the store of 0 comes after)
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                                             // the callee wrote nothing to EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | 0x5Au;                    // only AL written
        default: return lab::ret32();
    }
}
__declspec(naked) void ZActionArbiter_vf139_M4029D0() {                    // __cdecl, one stack argument at [esp+4], EAX = entry EAX
    __asm {
        push eax
        mov  edx, [esp + 8]
        push edx
        call ZActionArbiter_vf139_H4029D0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00461540, 34, ZActionArbiter_vf139) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00461540;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&ZActionArbiter_vf139_M4029D0);
    cm.sites({0x0046154E});                                               // the `call 0x004029d0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    g_vf139Self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        if ((k & 3) == 0) lab::put32(self, 0x111, 0);                     // no buffer: the early return
        else if ((k & 3) == 1) lab::put32(self, 0x111, 1u << (k >> 8 & 31));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionArbiter_vf139(self, nullptr); });
    }
}
