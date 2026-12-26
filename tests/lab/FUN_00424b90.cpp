// Differential test: FUN_00424b90 (0x00424B90) against the original code: __thiscall, one stack argument (a stream object, RET 4). Tag [this+0x10] == 0x40400000: direct calls 0x00424810 (mocked at 0x00424BA2,
// __thiscall, 1 argument) and 0x00424860 (mocked at 0x00424BC4, __thiscall, 1 argument, writes all of EAX), plus virtual slot 86 (0x158, no argument) of the stream whose result is discarded; the string
// pointer [stream+4] is sometimes 0 (default constant 0x00684A94). Otherwise virtual slot 85 (0x154, no argument) is the tail call whose EAX is the function's EAX AND is entered with the CALLER's EAX
// (original called through lab::EaxThunk with K, reimplementation given K as entryEax). The slot-85 mock is NAKED: logs ECX and its entry EAX, returns the entry EAX / AL-replaced / random. EAX in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00424b90.cpp"

namespace {
uint32_t __cdecl M85H(uint32_t eaxIn, void* self) {
    lab::rec(85, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M85() { __asm { push ecx
                                       push eax
                                       call M85H
                                       add  esp, 8
                                       ret } }
} // namespace

LAB_TEST(0x00424B90, 78, FUN_00424b90) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00424B90);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424810, (void*)&lab::MockU32<0x00424810, uint32_t>::fn);
    cm.mock(0x00424860, (void*)&lab::MockU32<0x00424860, uint32_t>::fn);
    cm.sites({0x00424BA2, 0x00424BC4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(86, (void*)&lab::MockU32<86>::fn);
    vt.set(85, (void*)&M85);
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        if (c.rng.below(2)) lab::put32(self, 0x10, 0x40400000u);
        if (c.rng.below(3) == 0) lab::put32(stream, 4, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00424b90(self, k, stream); });
    }
}
