// Differential test: FUN_004fb0f0 (0x004FB0F0, thiscall, RET 4) against the original code. Base load 0x005069F0 = NAKED partial-EAX mock at site 0x004FB0F9 (AL = 0 about half of the time,
// logs the entry EAX). 0x0042BDE0 (sites 0x004FB125, 0x004FB12C, 0x004FB133, 0x004FB13A, 0x004FB148, 0x004FB156) and 0x0042BE20 (site 0x004FB164) are plain __thiscall mocks with one stack
// argument that log ECX and the destination pointer and return random values: the first four calls are CHAINED (ECX = the previous result), so the log shows a wrong chain. The original is
// entered through lab::EaxThunk with the same random EAX passed as `entryEax`; EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004fb0f0.cpp"

namespace {
uint32_t Partial(uint32_t eaxIn) {
    const uint32_t x = lab::ret32();
    const uint32_t al = (x & 0x100u) ? 0u : (1u + ((x >> 16) % 255u));
    switch (x & 3u) {
        case 0: return (eaxIn & 0xFFFFFF00u) | al;
        case 1: return (lab::ret32() & 0xFFFFFF00u) | al;
        case 2: return eaxIn;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H69F0(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(0x005069F0, self, a, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void M69F0() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H69F0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004FB0F0, 128, FUN_004fb0f0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004FB0F0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005069F0, (void*)&M69F0);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.sites({0x004FB0F9, 0x004FB125, 0x004FB12C, 0x004FB133, 0x004FB13A, 0x004FB148, 0x004FB156, 0x004FB164});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x400];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004fb0f0(self, k, stream); });
    }
}
