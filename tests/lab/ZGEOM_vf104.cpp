// Differential test: ZGEOM_vf104 (0x0043C880) against the original code, with a mock vtable (slots 127 and 110) on `other` and the call to 0x005BC5E0 mocked.
// The flag bits sit in an UNALIGNED dword at +0x23 of the two blocks this->0xC and other->0xC; only bits 24..30 count. EAX has three sources, all compared in full.
//
// Slot 110 (`other.vf110(arg)`, RET 4) is a naked EAX pass-through mock. The real targets can return WITHOUT writing EAX (the default stub 0x0047E340 is a bare `ret 4`): the caller's EAX
// then comes back, and in the original that EAX is `arg` (`mov eax,[esp+0xC]` right before the call). The mock returns it unchanged about a third of the time, writes only AL
// about a third of the time and a full random EAX otherwise; the function ends in `xor al,al`, so the full-EAX compare sees bits 8..31 of that value, which is only right when the
// reimplementation preloads EAX = arg (naked thunk ZGEOM_vf104_CallThisEax1).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf104.cpp"

namespace {
uint32_t __cdecl H110(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(110, self, a1);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M110() {             // __thiscall with one stack argument (RET 4): calls H110(ecx, eax, arg) and returns its result in EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H110
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0043C880, 79, ZGEOM_vf104) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);       // RET 8
    const Fn original = (Fn)0x0043C880;
    lab::MockVT vt;
    vt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    vt.set(110, (void*)&M110);
    lab::CallMocks cm;
    cm.mock(0x005BC5E0, (void*)&lab::MockU32<0x005BC5E0, uint32_t>::fn);
    cm.sites({0x0043C8B1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], other[0x40], sa[0x40], sb[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(other, sizeof other); sc.add(sa, sizeof sa); sc.add(sb, sizeof sb);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, sa, sizeof sa); lab::fill(c.rng, sb, sizeof sb);
        lab::putp(self, 0xC, sa);
        lab::putp(other, 0xC, sb);
        lab::putp(other, 0, vt.slot);
        uint32_t va = lab::get32(sa + 0x23, 0);
        uint32_t vb = va;
        switch (i % 6) {
            case 0: vb = (va & 0x7F000000u) | (c.rng.u32() & 0x80FFFFFFu); break;   // same bits 24..30, the other bits random: still "equal"
            case 1: vb = va ^ 0x01000000u; break;                                    // lowest counted bit differs
            case 2: vb = va ^ 0x40000000u; break;                                    // highest counted bit differs
            case 3: vb = va ^ 0x80000000u; break;                                    // only bit 31 differs: not counted
            case 4: vb = va ^ 0x00FFFFFFu; break;                                    // only bits 0..23 differ: not counted
            default: vb = va ^ (1u << (24 + c.rng.below(7))); vb ^= c.rng.u32() & 0x80FFFFFFu; break;   // one counted bit (+ noise below)
        }
        memcpy(sb + 0x23, &vb, 4);                                                   // unaligned store
        const uint32_t arg = (c.rng.below(3) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other, arg); },
                  [&] { return h2::impl::ZGEOM_vf104(self, nullptr, other, arg); });
    }
}
