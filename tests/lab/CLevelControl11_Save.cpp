// Differential test: CLevelControl11_Save (0x004FAA90, thiscall, RET 4) against the original code. Base save 0x005066E0 = NAKED partial-EAX mock at site 0x004FAA99 (AL = 0 about half of the
// time, logs the entry EAX). 0x0042BE00 (sites 0x004FAAB2, 0x004FAAC2, 0x004FAAD2, 0x004FAAE2: write byte, value argument) and 0x0042BDC0 (site 0x004FAAF0: write dword) are plain mocks that
// log their argument; the bytes this+0x261..0x264 and the dword this+0x265 are therefore visible in the call log (and their ORDER: 262, 261, 263, 264). The original is entered through
// lab::EaxThunk with the same random EAX passed as `entryEax`; EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/game/CLevelControl11_Save.cpp"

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
uint32_t __cdecl H66E0(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(0x005066E0, self, a, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void M66E0() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H66E0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004FAA90, 108, CLevelControl11_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004FAA90);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005066E0, (void*)&M66E0);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004FAA99, 0x004FAAB2, 0x004FAAC2, 0x004FAAD2, 0x004FAAE2, 0x004FAAF0});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CLevelControl11_Save(self, k, stream); });
    }
}
