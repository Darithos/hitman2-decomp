// Differential test: ZGEOM_vf036 (0x0043D0D0) against the original code: `mov ecx,[ecx+8]; jmp 0x005BD5D0` (tail call, E9 site 0x0043D0D3).
//   0x005BD5D0  __thiscall (ECX = this->0x8), RET 4; its result is the result of ZGEOM_vf036. The callee is mocked (the E9 site is rewritten to the mock) and logs ECX and the stack arguments,
//   so the test sees the `this` and every argument that reach it; the mock pops 4 bytes like the callee (a wrong argument count would unbalance the stack).
//   The callee mock is a NAKED pass-through that returns its ENTRY EAX unchanged half of the time (like the real callee on its no-write path); the original is entered with a
//   random EAX K through lab::EaxThunk and the reimplementation gets K as entryEax. All 32 bits of EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZGEOM_vf036.cpp"

namespace {
uint32_t __cdecl H(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x005BD5D0, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0043D0D0, 8, ZGEOM_vf036) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0043D0D0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005BD5D0, (void*)&Mock);
    cm.sites({0x0043D0D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZGEOM_vf036(self, k, (void*)(uintptr_t)a1); });
    }
}
