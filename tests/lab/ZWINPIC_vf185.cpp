// Differential test: ZWINPIC_vf185 (0x004C4BC0) against the original code. Byte store of the stack argument's low byte; defines only AL: the full EAX is compared with a random entry EAX
// (supplied through lab::EaxThunk); the ESP balance of the RET 4 is checked on both sides.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZWINPIC_vf185.cpp"

namespace {
// Calls fn(ECX=self, EDX=edxv, one stack dword arg); reports ESP after the call minus ESP before (0 when the callee's RET 4 pops the argument).
__declspec(noinline) uint32_t espCall1(const void* fn, void* self, uint32_t edxv, uint32_t arg, int* delta) {
    uint32_t r;
    int d;
    __asm {
        mov  ebx, esp
        mov  ecx, self
        mov  edx, edxv
        push arg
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

LAB_TEST(0x004C4BC0, 13, ZWINPIC_vf185) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004C4BC0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x1000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        int d1 = -1, d2 = -1;
        espCall1(th.code, self, k, v, &d1);
        espCall1((const void*)&h2::impl::ZWINPIC_vf185, self, k, v, &d2);
        c.eq32((uint32_t)d1, 0u, "ESP delta of the original");
        c.eq32((uint32_t)d2, 0u, "ESP delta of mine");
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZWINPIC_vf185(self, k, v); });
    }
}
