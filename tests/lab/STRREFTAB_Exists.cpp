// Differential test: STRREFTAB_Exists (0x005AFF70) against the original code. thiscall, one stack argument, RET 4. EAX = the caller's EAX (this == 0) or the result of the last slot-20 call (AL only). Mocks: slot 18 writes the whole 12-byte iterator, slot 20 is NAKED pass-throughs that sometimes return their entry EAX (a marker when it is the iterator
// pointer) and log the iterator they are given; 0x00619070 is a cdecl mock (a, b) returning 0 about a quarter of the time (site 0x005AFFA2).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/STRREFTAB_Exists.cpp"

namespace {
uint32_t __cdecl sth_ex_Cmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070u, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return ((r & 3) == 0) ? 0u : r | 1u;
}
void __fastcall sth_ex_S18(void* self, void*, volatile uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    lab::rec(0x18, nullptr, it[0], it[1], it[2]);
}
uint32_t __fastcall sth_ex_H(uint32_t slot, volatile uint32_t* it, uint32_t eaxIn, void* self) {
    const uint32_t itp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it));
    lab::rec(slot, self, it[0], it[1], it[2], static_cast<uint32_t>((eaxIn == itp) ? 1 : 0));
    const uint32_t r = lab::ret32();
    if (slot == 20) { it[0] = ((r & 3) == 0) ? 0u : lab::ret32() | 1u; it[1] = lab::ret32(); it[2] = lab::ret32(); }
    if (lab::ret32() & 1) return (eaxIn == itp) ? 0xA5A5A5A5u : eaxIn;
    return lab::ret32();
}
__declspec(naked) void sth_ex_S20() {          // ecx = self, [esp+4] = it, eax = entry EAX
    __asm {
        mov  edx, [esp + 4]
        push ecx
        push eax
        mov  ecx, 20
        call sth_ex_H
        ret  4
    }
}
} // namespace

LAB_TEST(0x005AFF70, 102, STRREFTAB_Exists) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005AFF70);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&sth_ex_Cmp);
    cm.sites({0x005AFFA2});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&sth_ex_S18);
    vt.set(20, (void*)&sth_ex_S20);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        void* const s = (c.rng.below(8) == 0) ? nullptr : static_cast<void*>(self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s, a1); }, [&] { return h2::impl::STRREFTAB_Exists(s, k, a1); });
    }
}
