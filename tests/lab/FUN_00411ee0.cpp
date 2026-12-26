// Differential test: FUN_00411ee0 (0x00411EE0, `call 0x00410400 ; jmp 0x00412300`) against the original code. Both callees are NAKED mocks (__thiscall, no stack argument) that log ECX and
// their entry EAX and, like the real functions, sometimes return WITHOUT writing EAX / only AL / all of EAX; the jmp site 0x00411EEB is rewritten to the second mock. The original is
// entered through lab::EaxThunk with a random EAX and the full EAX is compared (a missing preload in either call shows in the log and in EAX).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00411ee0.cpp"

namespace {
uint32_t __cdecl H(uint32_t id, void* ecxv, uint32_t eaxIn) {
    lab::rec(id, ecxv, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M410400() { __asm { push eax
                                           push ecx
                                           push 0x410400
                                           call H
                                           add  esp, 12
                                           ret } }
__declspec(naked) void M412300() { __asm { push eax
                                           push ecx
                                           push 0x412300
                                           call H
                                           add  esp, 12
                                           ret } }
} // namespace

LAB_TEST(0x00411EE0, 16, FUN_00411ee0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00411EE0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00410400, (void*)&M410400);
    cm.mock(0x00412300, (void*)&M412300);
    cm.sites({0x00411EE3, 0x00411EEB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00411ee0(self, k); });
    }
}
