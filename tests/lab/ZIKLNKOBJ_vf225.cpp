// Differential test: ZIKLNKOBJ_vf225 (0x00471010) against the original code. Lab v2: both direct callees are mocked (tests/lab/callmock.h).
//   0x0046FE30  __thiscall, no stack args: the AL half decides the branch (0, 1 and other non-zero AL; the original tests AL only), bits 8..31 are random junk that must be returned in full
//   0x0046FBC0  __thiscall, RET 8 (0.8f bits, 1): full random EAX
// The full 32-bit EAX is compared (typed uint32_t on both sides).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf225.cpp"

namespace {
uint32_t __cdecl H46FE30(void* self) {
    lab::rec(0x0046FE30, self);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 1) ? 0u : (1u + (k >> 8) % 255u);                 // AL == 0 half of the time, else any non-zero byte
    return (r & 0xFFFFFF00u) | al;
}
// The real 0x0046FE30 (`mov eax,[ecx+0x35] ; test ; setl al ; ret`) leaves ECX untouched, and the original relies on it: it does NOT reload ECX before the second call
// (ECX = this+0x1A0 is still live). A C++ mock would clobber ECX, so this naked wrapper saves and restores it around the C handler.
__declspec(naked) uint32_t M46FE30() {
    __asm {
        push ecx            // saved copy
        push ecx            // argument of the handler
        call H46FE30
        add  esp, 4
        pop  ecx
        ret
    }
}
} // namespace

LAB_TEST(0x00471010, 28, ZIKLNKOBJ_vf225) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00471010;
    lab::CallMocks cm;
    cm.mock(0x0046FE30, (void*)&M46FE30);
    cm.mock(0x0046FBC0, (void*)&lab::MockU32<0x0046FBC0, uint32_t, uint32_t>::fn);
    cm.sites({0x00471016, 0x00471026});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf225(self, nullptr); });
    }
}
