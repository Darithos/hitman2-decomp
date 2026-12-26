// Differential test: ZIKLNKOBJ_vf236 (0x004712E0) against the original code. Lab v2: the four call sites are mocked (tests/lab/callmock.h).
//   0x0046FF10  __thiscall(sub, this) RET 4, random EAX;   0x0046FC90 (a2..a5) RET 16: random EAX and, a third of the time, changes bit 0x200000 and other bits of the dword at this+0x105
//               (sub = this+0x153, i.e. ECX-0x4E): the original reads it AFTER that call (`mov edx,[esi+0x105]`), so a value cached from before shows up in the post-state;
//   0x0046FBC0  (0, 1) RET 8: random full EAX = the EAX the original enters 0x00471350 with;
//   0x00471350  naked pass-through mock of the real routine (bare `ret`): sometimes returns WITHOUT writing EAX (entry EAX unchanged), sometimes writes only AL, sometimes a full random EAX.
//               The FULL EAX is compared, so the reimplementation fails if it does not preload EAX with the 0x0046FBC0 result.
// The caller's EAX on entry is a random K supplied through lab::EaxThunk (byte [this+0x136] != 0 path = (K & 0xFFFFFF00) | byte).
#include "lab.h"
#include "entry_eax.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf236.cpp"

namespace {
uint32_t __fastcall M46FC90(void* sub, void*, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x0046FC90, sub, a, b, c2, d);
    uint8_t* const p = static_cast<uint8_t*>(sub) - 0x4E;
    const uint32_t k = lab::ret32();
    if ((k % 3) == 0) lab::put32(p, 0, lab::get32(p, 0) ^ (0x200000u | (lab::ret32() & 0xFFu)));
    return lab::ret32();
}
// 0x00471350: __thiscall, no stack args, RET 0; naked so that the entry EAX is visible
uint32_t __cdecl H471350(void* self, uint32_t eaxIn) {
    lab::rec(0x00471350, self);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M471350() {
    __asm {
        push eax
        push ecx
        call H471350
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004712E0, 108, ZIKLNKOBJ_vf236) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x004712E0);
    const Fn original = th.as<Fn>();
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x0046FF10, (void*)&lab::MockU32<0x0046FF10, void*>::fn);
    cm.mock(0x0046FC90, (void*)&M46FC90);
    cm.mock(0x0046FBC0, (void*)&lab::MockU32<0x0046FBC0, U, U>::fn);
    cm.mock(0x00471350, (void*)&M471350);
    cm.sites({0x004712F7, 0x0047131E, 0x0047133B, 0x00471342});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) != 0) self[0x136] = 0;                              // byte set a quarter of the time -> early exit
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        const uint32_t k = c.rng.u32();                                         // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); },
                  [&] { return h2::impl::ZIKLNKOBJ_vf236(self, k, a1, a2, a3, a4, a5); });
    }
}
