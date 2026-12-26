// Differential test: ZVehicle_vf198 (0x005958D0) against the original code: `push esi; mov esi,ecx; call 0x00595900; mov ecx,esi; pop esi; jmp 0x00595950`. Lab v2.
//   Call site 0x005958D3 (E8) and tail jump 0x005958DB (E9) are mocked as NAKED pass-throughs: each logs ECX and returns its ENTRY EAX unchanged half of the time (else a random
//   value), like the real callees 0x00595900 / 0x00595950 which can return without writing EAX. The original is entered through lab::EaxThunk with a random EAX K and the
//   reimplementation gets K as entryEax. The second mock's entry EAX is the first one's result, so a missing preload on either call changes the compared full EAX.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/player/ZVehicle_vf198.cpp"

namespace {
uint32_t __cdecl HA(void* self, uint32_t eaxIn) {
    lab::rec(0x00595900, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
uint32_t __cdecl HB(void* self, uint32_t eaxIn) {
    lab::rec(0x00595950, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MockA() {
    __asm {
        push eax
        push ecx
        call HA
        add  esp, 8
        ret
    }
}
__declspec(naked) void MockB() {
    __asm {
        push eax
        push ecx
        call HB
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005958D0, 16, ZVehicle_vf198) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005958D0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00595900, (void*)&MockA);
    cm.mock(0x00595950, (void*)&MockB);
    cm.sites({0x005958D3, 0x005958DB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZVehicle_vf198(self, k); });
    }
}
