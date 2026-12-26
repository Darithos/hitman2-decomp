// Differential test: FUN_004248a0 (0x004248A0) against the original code: __thiscall, one stack argument (a stream object, RET 4). Tag [this+0x10] == 0x40000000: direct calls 0x00424810 (mocked at 0x004248B2,
// __thiscall, 1 argument) and 0x00424860 (mocked at 0x004248CE, __thiscall, 1 argument, writes all of EAX), plus virtual slot 20 (0x50) of the stream (3 arguments, RET 12) whose result is discarded; otherwise
// slot 20 is the tail call whose EAX is the function's EAX AND is entered with the CALLER's EAX (original called through lab::EaxThunk with K, reimplementation given K as entryEax). The slot-20 mock is
// NAKED: logs ECX, the three arguments and its entry EAX, returns the entry EAX / AL-replaced / random. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004248a0.cpp"

namespace {
uint32_t __cdecl M20H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t cc) {
    lab::rec(20, self, a, b, cc, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M20() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push ecx
                                       push eax
                                       call M20H
                                       add  esp, 20
                                       ret  12 } }
} // namespace

LAB_TEST(0x004248A0, 75, FUN_004248a0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004248A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424810, (void*)&lab::MockU32<0x00424810, uint32_t>::fn);
    cm.mock(0x00424860, (void*)&lab::MockU32<0x00424860, uint32_t>::fn);
    cm.sites({0x004248B2, 0x004248CE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(20, (void*)&M20);
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        if (c.rng.below(2)) lab::put32(self, 0x10, 0x40000000u);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004248a0(self, k, stream); });
    }
}
