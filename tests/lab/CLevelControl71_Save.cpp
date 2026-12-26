// Differential test: CLevelControl71_Save (0x005012E0, thiscall, RET 4) against the original code. The base save 0x005066E0 (thiscall, one stack argument, RET 4) is a NAKED mock at its call
// site 0x005012E9 that, like the real callee, writes only AL (or nothing, or everything): it logs ECX, the argument and the EAX it was entered with, and returns AL = 0 about half of the time.
// 0x0042BDC0 (stream.write dword: thiscall on the stream, one stack argument, RET 4, returns the stream) is a plain mock at 0x00501300 that logs the value read from this+0x261. The original
// is entered through lab::EaxThunk with a random EAX that is also passed as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/game/CLevelControl71_Save.cpp"

namespace {
uint32_t Partial(uint32_t eaxIn) {
    const uint32_t x = lab::ret32();
    const uint32_t al = (x & 0x100u) ? 0u : (1u + ((x >> 16) % 255u));        // AL zero about half of the time
    switch (x & 3u) {
        case 0: return (eaxIn & 0xFFFFFF00u) | al;                           // only AL written
        case 1: return (lab::ret32() & 0xFFFFFF00u) | al;                    // all of EAX written, chosen AL
        case 2: return eaxIn;                                                // EAX untouched: AL = the entry AL
        default: return lab::ret32();
    }
}
uint32_t __cdecl H66E0(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(0x005066E0, self, a, eaxIn);
    return Partial(eaxIn);
}
__declspec(naked) void M66E0() {                                              // __thiscall, one stack argument (RET 4)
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

LAB_TEST(0x005012E0, 44, CLevelControl71_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x005012E0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005066E0, (void*)&M66E0);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x005012E9, 0x00501300});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CLevelControl71_Save(self, k, stream); });
    }
}
