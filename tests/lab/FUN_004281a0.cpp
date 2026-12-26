// Differential test: FUN_004281a0 (0x004281A0) against the original code (__thiscall, three stack arguments, RET 0xC). Two direct callees:
//   0x005BF820  register convention (ECX, EDX inputs, no stack argument, full EAX): mock logs ECX and EDX and returns a random full EAX; it also sometimes changes this->0x1C (the original
//               re-reads the field AFTER the call, for the ECX of the next call).
//   0x00428850  __thiscall, RET 0x10 = four stack arguments (a1, a2, a3, r1): NAKED EAX pass-through mock (the real callee does not write the full EAX on every path): logs ECX, the four
//               arguments and the entry EAX (= r1) and returns it unchanged / with only AL replaced / random. The full EAX is compared.
// a2->0x54 is null (the 0x200002 constant path) or points at a record whose +0xC points at a block read as an unaligned dword at +0x23.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004281a0.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M5BF820(uint32_t ecxv, uint32_t edxv) {
    lab::rec(0x005BF820, (void*)(uintptr_t)ecxv, edxv);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(g_self, 0x1C, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H8850(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(0x00428850, ecxv, a[0], a[1], a[2], a[3], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M8850() { __asm { lea  edx, [esp + 4]
                                         push edx
                                         push eax
                                         push ecx
                                         call H8850
                                         add  esp, 12
                                         ret  10h } }
}

LAB_TEST(0x004281A0, 61, FUN_004281a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*, uint32_t);
    const Fn original = (Fn)0x004281A0;
    lab::CallMocks cm;
    cm.mock(0x005BF820, (void*)&M5BF820);
    cm.mock(0x00428850, (void*)&M8850);
    cm.sites({0x004281BF, 0x004281D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], rec[0x80], w[0x40], q[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sc.add(w, sizeof w);
    sc.add(q, sizeof q);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, w, sizeof w);
        lab::fill(c.rng, q, sizeof q);
        lab::putp(rec, 0x54, c.rng.below(3) == 0 ? nullptr : (void*)w);
        lab::putp(w, 0xC, q);
        const uint32_t a1 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, rec, a3); }, [&] { return h2::impl::FUN_004281a0(self, nullptr, a1, rec, a3); });
    }
}
