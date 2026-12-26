// Differential test: ZPianoWirePart_vf087 (0x00505050), RET 8: compares the low word of `a` with the words at +0x1D / +0x1F, drives the state dword at +0x19 through 0/1/2/other.
//   0x00505040 (calls at 0x0050506B / 0x00505082): __thiscall, no args: `mov byte [ecx+0x18],1 ; ret`, EAX untouched. NAKED mock: logs ECX, sets the byte, returns its entry EAX (like the real one).
//   0x0043E7D0 (E9 tail site 0x005050A1): __stdcall(a, b), RET 8, the real callee ends in `xor eax,eax`; mock returns a scripted full EAX (and logs both arguments).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZPianoWirePart_vf087.cpp"

namespace {
uint32_t __cdecl H505040(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x00505040, ecxv);
    static_cast<uint8_t*>(ecxv)[0x18] = 1;
    return eaxIn;
}
__declspec(naked) void M505040() {
    __asm {
        push eax
        push ecx
        call H505040
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M43E7D0(void* s, void*, uint32_t a, uint32_t b) {      // __thiscall like the real ZGEOM_vf087: ECX = the caller's this, logged
    lab::rec(0x0043E7D0, s, a, b);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00505050, 86, ZPianoWirePart_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00505050;
    lab::CallMocks cm;
    cm.mock(0x00505040, (void*)&M505040);
    cm.mock(0x0043E7D0, (void*)&M43E7D0);
    cm.sites({0x0050506B, 0x00505082, 0x005050A1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.below(6);
        lab::put32(self + 0x19, 0, k < 4 ? k : c.rng.u32());                     // 0, 1, 2, 3 or random
        const uint32_t w1 = c.rng.u32() & 0xFFFF;
        const uint32_t w2 = c.rng.below(5) == 0 ? w1 : (c.rng.u32() & 0xFFFF);      // sometimes both words equal
        memcpy(self + 0x1D, &w1, 2);
        memcpy(self + 0x1F, &w2, 2);
        uint32_t a = c.rng.u32();
        switch (c.rng.below(3)) {
            case 0: a = (a & 0xFFFF0000u) | w1; break;                            // matches +0x1D
            case 1: a = (a & 0xFFFF0000u) | w2; break;                            // matches +0x1F (and +0x1D when equal)
            default: break;                                                       // random: the tail call
        }
        const uint32_t b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZPianoWirePart_vf087(self, nullptr, a, b); });
    }
}
