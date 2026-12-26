// Differential test: ZWaypointAlarm_vf131 (0x00510110) against the original code. Byte getter that defines only AL: the full EAX is compared with a random entry EAX
// (supplied through lab::EaxThunk), so bits 8..31 must be the caller's.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZWaypointAlarm_vf131.cpp"

namespace {
// Calls fn(ECX=self, EDX=edxv) with no stack argument; reports ESP after the call minus ESP before (0 when the callee's RET pops nothing).
__declspec(noinline) uint32_t espCall0(const void* fn, void* self, uint32_t edxv, int* delta) {
    uint32_t r;
    int d;
    __asm {
        mov  ebx, esp
        mov  ecx, self
        mov  edx, edxv
        call fn
        mov  r, eax
        mov  eax, esp
        sub  eax, ebx
        mov  d, eax
    }
    *delta = d;
    return r;
}
} // namespace

LAB_TEST(0x00510110, 4, ZWaypointAlarm_vf131) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00510110);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x1000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        int d1 = -1, d2 = -1;
        espCall0(th.code, self, k, &d1);
        espCall0((const void*)&h2::impl::ZWaypointAlarm_vf131, self, k, &d2);
        c.eq32((uint32_t)d1, 0u, "ESP delta of the original");
        c.eq32((uint32_t)d2, 0u, "ESP delta of mine");
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWaypointAlarm_vf131(self, k); });
    }
}
