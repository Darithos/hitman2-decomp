// Differential test: CLevelControl01_Load (0x004F9330, thiscall, RET 4) against the original code. The base load 0x005069F0 (one stack arg, RET 4) is a NAKED partial-EAX mock at its site
// 0x004F9339 (logs ECX, the argument and the entry EAX; AL = 0 about half of the time). 0x0042C010 (sites 0x004F9350, 0x004F935E) and 0x0042BE20 (site 0x004F936C) are stream reads with one
// destination pointer each; the mocks log the pointer and write random bytes through it. The original is entered through lab::EaxThunk with a random EAX also passed as `entryEax`.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/game/CLevelControl01_Load.cpp"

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

LAB_TEST(0x004F9330, 72, CLevelControl01_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004F9330);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005069F0, (void*)&M69F0);
    cm.mock(0x0042C010, (void*)&MC010);
    cm.mock(0x0042BE20, (void*)&MBE20);
    cm.sites({0x004F9339, 0x004F9350, 0x004F935E, 0x004F936C});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CLevelControl01_Load(self, k, stream); });
    }
}
