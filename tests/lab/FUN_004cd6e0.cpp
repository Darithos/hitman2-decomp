// Differential test: FUN_004cd6e0 (0x004CD6E0): `jmp 0x004CD690` (mocked at the jmp site 0x004CD6E0). The real target is __thiscall, no stack arguments, plain RET; its
// last instruction is a virtual call whose result stays in EAX, so the mock is a naked pass-through that logs ECX and its entry EAX and returns either its entry EAX
// (odd scripted value) or a scripted EAX. The original runs through lab::EaxThunk with a random entry EAX; EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004cd6e0.cpp"

namespace {
uint32_t __cdecl H4CD6E0_4CD690(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x004CD690, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? eaxIn : r;
}
__declspec(naked) void M4CD6E0_4CD690() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H4CD6E0_4CD690
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004CD6E0, 5, FUN_004cd6e0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004CD6E0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004CD690, (void*)&M4CD6E0_4CD690);
    cm.sites({0x004CD6E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004cd6e0(self, k); });
    }
}
