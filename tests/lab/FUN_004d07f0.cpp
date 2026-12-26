// Differential test: FUN_004d07f0 (0x004D07F0): `add ecx,0x72 ; jmp 0x004CF870` (mocked at the jmp site 0x004D07F3). The target is __thiscall, no stack arguments, plain RET;
// the mock is a naked pass-through that logs ECX (must be this+0x72) and its entry EAX and returns either its entry EAX (odd scripted value) or a scripted EAX.
// The original runs through lab::EaxThunk with a random entry EAX; EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004d07f0.cpp"

namespace {
uint32_t __cdecl H4D07F0_4CF870(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x004CF870, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? eaxIn : r;
}
__declspec(naked) void M4D07F0_4CF870() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H4D07F0_4CF870
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004D07F0, 8, FUN_004d07f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004D07F0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004CF870, (void*)&M4D07F0_4CF870);
    cm.sites({0x004D07F3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004d07f0(self, k); });
    }
}
