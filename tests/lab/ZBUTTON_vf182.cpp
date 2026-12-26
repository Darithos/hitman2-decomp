// Differential test: ZBUTTON_vf182 (0x004BECE0) against the original code. The tail jump 0x004BECF6 -> 0x00404C80 (a bare `ret`: it never writes EAX) is mocked (callmock.h E9 site):
// a naked pass-through mock logs `this` and returns its ENTRY EAX unchanged, like the real callee. The original is called through lab::EaxThunk with a random entry EAX K
// (passed as entryEax to ours); the full EAX is compared: K on the state-1 path, this->0x70 otherwise (so the thunk that preloads EAX = this->0x70 is required).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/ui/ZBUTTON_vf182.cpp"

namespace {
uint32_t __cdecl H404C80(void* ecxv) {
    lab::rec(0x00404C80, ecxv);
    return 0;
}
__declspec(naked) void M404C80() {          // __thiscall, no stack args, RET: logs ecx, returns EAX exactly as it was at entry
    __asm {
        push eax
        push ecx
        call H404C80
        add  esp, 4
        pop  eax
        ret
    }
}
} // namespace

LAB_TEST(0x004BECE0, 28, ZBUTTON_vf182) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004BECE0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00404C80, (void*)&M404C80);
    cm.sites({0x004BECF6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(4)) {                                              // state at +0xA4: 1 about a quarter of the time
            case 0: lab::put32(self, 0xA4, 1); break;
            case 1: lab::put32(self, 0xA4, 0); break;
            case 2: lab::put32(self, 0xA4, 2); break;
            default: if (lab::get32(self, 0xA4) == 1) lab::put32(self, 0xA4, 3); break;
        }
        switch (c.rng.below(4)) {                                              // flags at +0x70: 0x20, 2, random
            case 0: lab::put32(self, 0x70, 0x20); break;
            case 1: lab::put32(self, 0x70, 2); break;
            case 2: lab::put32(self, 0x70, 0x21); break;
            default: break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBUTTON_vf182(self, k); });
    }
}
