// Differential test: CLevelControl71_Load (0x00501310, thiscall, RET 4) against the original code. The base load 0x005069F0 (thiscall, one stack argument, RET 4) is a NAKED mock at its call
// site 0x00501319 that, like the real callee, writes only AL (or nothing, or everything): it logs ECX, the argument and the EAX it was entered with, and returns AL = 0 about half of the time.
// 0x0042BDE0 (stream.read dword into a pointer: thiscall on the stream, one stack argument, RET 4, returns the stream) is a mock at 0x00501330 that logs the pointer and WRITES a random dword
// through it (the post-state shows that this+0x261 was passed). The original is entered through lab::EaxThunk with a random EAX that is also passed as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/game/CLevelControl71_Load.cpp"

namespace {
uint32_t Partial(uint32_t eaxIn) {
    const uint32_t x = lab::ret32();
    const uint32_t al = (x & 0x100u) ? 0u : (1u + ((x >> 16) % 255u));        // AL zero about half of the time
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
__declspec(naked) void M69F0() {                                              // __thiscall, one stack argument (RET 4)
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H69F0
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M42BDE0(void* stream, void*, uint32_t* dst) {
    lab::rec(0x0042BDE0, stream, dst);
    *dst = lab::ret32();                                                      // 4 bytes through the (unaligned) pointer
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00501310, 44, CLevelControl71_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00501310);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005069F0, (void*)&M69F0);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.sites({0x00501319, 0x00501330});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CLevelControl71_Load(self, k, stream); });
    }
}
