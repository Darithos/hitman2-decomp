// Differential test: FUN_004800a0 (0x004800A0, __thiscall(this, 8 dwords), RET 0x20) against the original.
// Direct callees mocked (callmock.h), arities from their own RET n: 0x0046FF10 (RET 4), 0x0046FB50 (RET 12), 0x0046FC90 (RET 16) as logging __fastcall
// mocks (ECX = this+4 logged); 0x0046FBC0 (RET 8) and 0x0046FE20 (RET 4) as NAKED pass-through mocks logging ECX, entry EAX and their arguments and
// returning the entry EAX, the entry EAX with only AL replaced, or a random dword (0x0046FBC0) / the entry EAX with AL replaced (0x0046FE20, like the real
// callee). So a missing EAX preload of either call shows in the log or the result. Full EAX compared; args random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004800a0.cpp"

namespace {
uint32_t __cdecl t4800a0_SBC0(uint32_t eaxIn, uint32_t ecxIn, uint32_t a, uint32_t b) {
    lab::rec(0x0046FBC0u, (void*)(uintptr_t)ecxIn, eaxIn, a, b);
    switch (lab::ret32() % 3u) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t4800a0_MBC0() { __asm { push dword ptr [esp + 8]
                                                push dword ptr [esp + 8]
                                                push ecx
                                                push eax
                                                call t4800a0_SBC0
                                                add  esp, 16
                                                ret  8 } }
uint32_t __cdecl t4800a0_SE20(uint32_t eaxIn, uint32_t ecxIn, uint32_t a) {
    lab::rec(0x0046FE20u, (void*)(uintptr_t)ecxIn, eaxIn, a);
    return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
}
__declspec(naked) void t4800a0_ME20() { __asm { push dword ptr [esp + 4]
                                                push ecx
                                                push eax
                                                call t4800a0_SE20
                                                add  esp, 12
                                                ret  4 } }
} // namespace

LAB_TEST(0x004800A0, 101, FUN_004800a0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004800A0;
    lab::CallMocks cm;
    cm.mock(0x0046FF10, (void*)&lab::MockU32<0x0046FF10, uint32_t>::fn);
    cm.mock(0x0046FB50, (void*)&lab::MockU32<0x0046FB50, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x0046FC90, (void*)&lab::MockU32<0x0046FC90, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x0046FBC0, (void*)&t4800a0_MBC0);
    cm.mock(0x0046FE20, (void*)&t4800a0_ME20);
    cm.sites({0x004800AB, 0x004800BE, 0x004800E5, 0x004800F3, 0x004800FC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a[8];
        for (int k = 0; k < 8; ++k) a[k] = c.rng.u32();
        void* const edxv = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, edxv, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]); },
                  [&] { return h2::impl::FUN_004800a0(self, edxv, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]); });
    }
}
