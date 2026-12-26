// Differential test: CheckAndMakeStaticContainer (0x00425D50): `jmp 0x00404C80` (mocked at the jmp site 0x00425D50). The real callee is a bare RET, so the
// mock is a naked pass-through that returns its entry EAX unchanged (and logs it: the EAX at the jump is checked directly). The original runs through
// lab::EaxThunk with a random entry EAX.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/items/CheckAndMakeStaticContainer.cpp"

namespace {
uint32_t __cdecl H404C80(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00404C80, ecxv, eaxIn);
    return eaxIn;
}
__declspec(naked) void M404C80() {          // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H404C80
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00425D50, 5, CheckAndMakeStaticContainer) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00425D50);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00404C80, (void*)&M404C80);
    cm.sites({0x00425D50});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CheckAndMakeStaticContainer(self, k); });
    }
}
