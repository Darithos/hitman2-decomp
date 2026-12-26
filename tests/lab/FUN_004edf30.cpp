// Differential test: FUN_004edf30 (0x004EDF30) against the original code. __thiscall, no stack argument, plain RET; EAX = the full EAX of the slot-41 call on [this+0x6E] (entered with EAX = 0).
// Direct calls mocked (all with own mocks that never log stack addresses): 0x004EE080 (RET 8; writes a dword through the 2nd arg, result low byte random, 0x004EDF43), 0x004F4C40 (RET 8, 0x004EDF54),
// 0x004EA5F0 (RET 8; logs the 12 bytes behind the 2nd arg, 0x004EDF9B), 0x005C2BE0 (plain RET; like the real one it returns EAX = 0 and writes 36 bytes at ECX, 0x004EDFA8).
// Virtual: slot 44 on `this` (2 args, writes 12 bytes through the pointer), slot 41 on the child object [this+0x6E] (NAKED pass-through: entry EAX / AL only / random).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004edf30.cpp"

namespace {
uint32_t __fastcall d_M4EE080(void* self, void*, uint32_t d, uint32_t* out) {
    lab::rec(0x004EE080, self, d);
    *out = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall d_M4F4C40(void* self, void*, uint32_t d, uint32_t v) {
    lab::rec(0x004F4C40, self, d, v);
    return lab::ret32();
}
uint32_t __fastcall d_M4EA5F0(void* self, void*, uint32_t d, const uint32_t* p) {
    lab::rec(0x004EA5F0, self, d, p[0], p[1], p[2]);
    return lab::ret32();
}
uint32_t __fastcall d_M5C2BE0(void* ecxv, void*) {
    lab::rec(0x005C2BE0, ecxv);
    for (int k = 0; k < 36; k += 4) lab::put32(ecxv, k, lab::ret32());
    return 0u;
}
uint32_t __fastcall d_S44(void* self, void*, uint32_t* p, uint32_t k) {
    lab::rec(44, self, k);
    p[0] = lab::ret32(); p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl d_H41(uint32_t eaxIn, void* ecxv, uint32_t a) {
    lab::rec(41, ecxv, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void d_M41() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call d_H41
                                         add  esp, 12
                                         ret  4 } }
} // namespace

LAB_TEST(0x004EDF30, 143, FUN_004edf30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EDF30;
    lab::CallMocks cm;
    cm.mock(0x004EE080, (void*)&d_M4EE080);
    cm.mock(0x004F4C40, (void*)&d_M4F4C40);
    cm.mock(0x004EA5F0, (void*)&d_M4EA5F0);
    cm.mock(0x005C2BE0, (void*)&d_M5C2BE0);
    cm.sites({0x004EDF43, 0x004EDF54, 0x004EDF9B, 0x004EDFA8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300], child[0x40];
    lab::MockVT vt, cvt;
    vt.set(44, (void*)&d_S44);
    cvt.set(41, (void*)&d_M41);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x6E, child);
        lab::putp(child, 0, cvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004edf30(self, nullptr); });
    }
}
