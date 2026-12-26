// Differential test: ZPianoWirePart_vf083 (0x00504FD0): if dword[this+0x19]==0 { byte[this+0x18]=1 }; tail call (E9 site 0x00504FDB) to 0x0043E670 with ECX = this.
//   0x0043E670  __thiscall, no stack args, plain RET; a real callee can leave EAX untouched (early exit before any `mov eax`). Mock: NAKED pass-through returning its ENTRY EAX unchanged
//   1/3 of the time, only AL changed 1/3, a full value otherwise. The original enters it with EAX = dword[this+0x19] (zero about half of the time), so the full-EAX comparison fails unless the
//   reimplementation preloads that EAX through a thunk.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZPianoWirePart_vf083.cpp"

namespace {
uint32_t __cdecl H43E670(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x0043E670, ecxv);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M43E670() {
    __asm {
        push eax
        push ecx
        call H43E670
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00504FD0, 16, ZPianoWirePart_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00504FD0;
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&M43E670);
    cm.sites({0x00504FDB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.coin()) lab::put32(self + 0x19, 0, 0);                         // dword at +0x19 zero: the flag byte is set
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPianoWirePart_vf083(self, nullptr); });
    }
}
