// Differential test: ZPlayer_vf318 (0x0045EA00) against the original code; the helper at 0x00484910 runs as original code in both versions.
// EAX is compared in full. The original is called through an EaxThunk with a random entry EAX. Slot 319 is a naked mock that, like the real vf319 (`mov al,[ecx+0x3DC]; ret`),
// writes ONLY AL and keeps the upper 24 bits of the EAX it was entered with (the vtable pointer in the original); slot 131 returns a full scripted EAX.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZPlayer_vf318.cpp"

namespace {
uint32_t __cdecl H319(void* ecxv, uint32_t eaxIn) {
    lab::rec(319, ecxv);
    const uint32_t r = lab::ret32();
    const uint32_t al = (r & 1) ? (((r >> 8) & 0xFFu) | 1u) : 0u;           // zero about half of the time, else any non-zero byte
    return (eaxIn & 0xFFFFFF00u) | al;
}
__declspec(naked) void M319() {              // __thiscall, no stack arguments, RET 0; calls H319(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H319
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0045EA00, 47, ZPlayer_vf318) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0045EA00);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(319, (void*)&M319);
    vt.set(131, (void*)&lab::MockU32<131>::fn);                              // its result reaches EAX (the final call keeps the upper 24 bits)
    alignas(16) uint8_t self[0x3F0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = (c.rng.u32() & 0xFFFFFF00u) | ((c.rng.below(2) == 0) ? 0u : (1u + c.rng.below(255)));   // only the low byte is tested
        const uint32_t k = c.rng.u32();                                      // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZPlayer_vf318(self, k, a); });
    }
}
