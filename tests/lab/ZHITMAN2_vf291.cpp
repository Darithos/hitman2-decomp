// Differential test: ZHITMAN2_vf291 (0x0051F620) against the original code. The only call, 0x00481BA0 (__thiscall, 5 stack dwords: a1 and the 16-byte record {a2..a5} passed by
// value, RET 20), is mocked by a NAKED mock with the real callee's behaviour on its early exit (`mov al,[esi+0x40d]`; ret): it sometimes returns WITHOUT writing EAX beyond AL, i.e.
// (EAX at entry & 0xFFFFFF00) | byte, otherwise a random value. The original enters it with EAX = a1; the mock logs ECX, EAX at entry and all 5 stack dwords, so a reimplementation
// that does not preload EAX = a1 fails on the log and on the result. The full EAX is compared. The post-state of `this` (byte +0x1175 and dword +0xD7A cleared, everything else -
// including the neighbouring bytes - untouched) is compared over the whole block. Not driven: the original's `this+0xD7A == its own stack slot` path (impossible for a heap object).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf291.cpp"

namespace {
uint32_t __cdecl H481BA0(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(0x00481BA0, ecxv, a[0], a[1], a[2], a[3], a[4], eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);        // byte at +0x40D set: only AL is written
    return lab::ret32();
}
__declspec(naked) void M481BA0() {                                           // __thiscall, five stack arguments, RET 0x14
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H481BA0
        add  esp, 12
        ret  0x14
    }
}
} // namespace

LAB_TEST(0x0051F620, 74, ZHITMAN2_vf291) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0051F620;
    lab::CallMocks cm;
    cm.mock(0x00481BA0, (void*)&M481BA0);
    cm.sites({0x0051F661});                                                           // the `call 0x00481ba0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (i & 1) { lab::put32(self, 0xD7A, 0); self[0x1175] = 0; }                 // already cleared: still no difference
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); },
                  [&] { return h2::impl::ZHITMAN2_vf291(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
