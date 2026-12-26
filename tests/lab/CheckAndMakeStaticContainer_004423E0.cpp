// Differential test: CheckAndMakeStaticContainer_004423E0 (0x004423E0): `jmp 0x00425D50` (mocked at the jmp site 0x004423E0). The real callee chain only
// returns (EAX untouched), so the mock is a naked pass-through that returns its entry EAX unchanged (and logs it: the EAX at the jump is checked directly).
// The original runs through lab::EaxThunk with a random entry EAX.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/items/CheckAndMakeStaticContainer_004423E0.cpp"

namespace {
uint32_t __cdecl H425D50b(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00425D50, ecxv, eaxIn);
    return eaxIn;
}
__declspec(naked) void M425D50b() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H425D50b
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004423E0, 5, CheckAndMakeStaticContainer_004423E0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004423E0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00425D50, (void*)&M425D50b);
    cm.sites({0x004423E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CheckAndMakeStaticContainer_004423E0(self, k); });
    }
}
