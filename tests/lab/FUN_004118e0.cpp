// Differential test: FUN_004118e0 (0x004118E0, `[0x006A8C68] = 0 ; jmp 0x00412380`) against the original code. Global fixture: 0x006A8C68 (written, compared). The tail-jump target
// 0x00412380 is a NAKED mock (the original's jmp site 0x004118EA is rewritten to it): __thiscall without stack argument, logs ECX and the entry EAX, and sometimes returns WITHOUT
// writing EAX / only AL / all of EAX. The original is entered through lab::EaxThunk with a random EAX, full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004118e0.cpp"

namespace {
uint32_t __cdecl H412380(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00412380, ecxv, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M412380() { __asm { push eax
                                           push ecx
                                           call H412380
                                           add  esp, 8
                                           ret } }
} // namespace

LAB_TEST(0x004118E0, 15, FUN_004118e0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004118E0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00412380, (void*)&M412380);
    cm.sites({0x004118EA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C68, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004118e0(self, k); });
    }
}
