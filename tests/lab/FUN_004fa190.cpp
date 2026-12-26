// Differential test: FUN_004fa190 (0x004FA190, thiscall, RET 4) against the original code. Base load 0x005069F0 = NAKED partial-EAX mock at site 0x004FA199 (AL = 0 about half of the time).
// 0x0042BE20 (sites 0x004FA1B0, 0x004FA1DA) and 0x0042C010 (sites 0x004FA1BE, 0x004FA1CC) are stream reads (destination pointer, the mock writes through it); 0x004FA1F0 (site 0x004FA1E1, no stack
// argument, returns a random full EAX) is mocked. The original is entered through lab::EaxThunk with the random EAX also passed as `entryEax`.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004fa190.cpp"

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
uint32_t __fastcall MC010(void* stream, void*, uint32_t* dst) {
    lab::rec(0x0042C010, stream, dst);
    *dst = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall MBE20(void* stream, void*, uint8_t* dst) {
    lab::rec(0x0042BE20, stream, dst);
    *dst = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004FA190, 93, FUN_004fa190) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004FA190);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005069F0, (void*)&M69F0);
    cm.mock(0x0042C010, (void*)&MC010);
    cm.mock(0x0042BE20, (void*)&MBE20);
    cm.mock(0x004FA1F0, (void*)&lab::MockU32<0x004FA1F0>::fn);
    cm.sites({0x004FA199, 0x004FA1B0, 0x004FA1BE, 0x004FA1CC, 0x004FA1DA, 0x004FA1E1});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004fa190(self, k, stream); });
    }
}
