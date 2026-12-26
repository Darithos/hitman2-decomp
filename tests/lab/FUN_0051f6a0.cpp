// Differential test: FUN_0051f6a0 (0x0051F6A0) against the original code. The direct call 0x0046FE10 (`mov al,[ecx] ; ret`, receiver this+0x293) is replaced by a NAKED mock that logs ECX and its entry
// EAX (must be the caller's K) and returns (entry EAX & 0xFFFFFF00) | scripted AL, zero about half of the time. The non-zero path calls slot 291 (+0x48C, FIVE stack dwords 0,0,0,0,-1, RET 0x14),
// a NAKED mock that logs its entry EAX (must be 0) and the five arguments, and sometimes returns the entry EAX unchanged, sometimes writes only AL, sometimes a full EAX. The original is entered
// through lab::EaxThunk with a random K that is also passed as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0051f6a0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H46FE10(uint32_t eaxIn, void* self) {
    lab::rec(0x0046FE10, self, eaxIn);
    const uint32_t x = lab::ret32();
    return (eaxIn & 0xFFFFFF00u) | ((x & 1) ? 0u : (1u + ((x >> 8) % 255u)));      // AL = 0 half of the time
}
__declspec(naked) void M46FE10() { __asm { push ecx
                                           push eax
                                           call H46FE10
                                           add  esp, 8
                                           ret } }
uint32_t __cdecl H5(uint32_t id, uint32_t eaxIn, void* self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(id, self, a0, a1, a2, a3, a4, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M291() { __asm { push dword ptr [esp + 20]
                                        push dword ptr [esp + 20]
                                        push dword ptr [esp + 20]
                                        push dword ptr [esp + 20]
                                        push dword ptr [esp + 20]
                                        push ecx
                                        push eax
                                        push 291
                                        call H5
                                        add  esp, 32
                                        ret  20 } }
} // namespace

LAB_TEST(0x0051F6A0, 63, FUN_0051f6a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0051F6A0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(291, (void*)&M291);
    lab::CallMocks cm;
    cm.mock(0x0046FE10, (void*)&M46FE10);
    cm.sites({0x0051F6AC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051f6a0(self, k); });
    }
}
