// Differential test: ZSaveGame_dtor (0x0042ACD0): writes the vtable pointer, then tail-jumps to FreeAll (0x0042ACE0), mocked at the jmp site (0x0042ACD6).
// The real FreeAll sometimes returns WITHOUT writing EAX (the caller's EAX comes back): the naked pass-through mock returns its entry EAX unchanged half of the
// time (and logs it, so the EAX at the jump is checked directly), otherwise a random EAX. The original runs through lab::EaxThunk with a random entry EAX.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/game/ZSaveGame_dtor.cpp"

namespace {
uint32_t __cdecl H42ACE0(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x0042ACE0, ecxv, eaxIn);
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M42ACE0() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H42ACE0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0042ACD0, 11, ZSaveGame_dtor) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0042ACD0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0042ACE0, (void*)&M42ACE0);
    cm.sites({0x0042ACD6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSaveGame_dtor(self, k); });
    }
}
