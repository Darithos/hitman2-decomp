// Differential test: STRREFTAB_ClearThis (0x005AFD20) against the original code. thiscall, no stack arguments, plain RET. EAX = the caller's EAX (this == 0), else the result of the last
// slot-20 call. The original is entered through lab::EaxThunk. Mocks: slot 18 (0x48, 1 arg) writes the whole 12-byte iterator, slot 20 (0x50, 1 arg) is a NAKED pass-through that
// sometimes returns its entry EAX (a canonical marker when that EAX is the iterator pointer) and logs the iterator it is given and which of {&it, vtable} its entry EAX was; allocator
// (global 0x006A8C58 reached through the .rdata constant 0x006643CC) slot 3 (RET 4) or, when the global is null, the CRT free 0x005A0D12 (cdecl, 1 arg, site 0x005AFD64).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/STRREFTAB_ClearThis.cpp"

namespace {
uint32_t __cdecl sth_ct_Free(uint32_t p) {
    lab::rec(0x005A0D12u, nullptr, p);
    return lab::ret32();
}
void __fastcall sth_ct_S18(void* self, void*, volatile uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    lab::rec(0x18, nullptr, it[0], it[1], it[2]);
}
uint32_t __fastcall sth_ct_H20(void* self, volatile uint32_t* it, uint32_t eaxIn) {
    const uint32_t itp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it));
    const uint32_t vt = lab::get32(self, 0);
    lab::rec(20, self, it[0], it[1], it[2], static_cast<uint32_t>((eaxIn == itp) ? 1 : (eaxIn == vt) ? 2 : 0));
    const uint32_t r = lab::ret32();
    it[0] = ((r & 3) == 0) ? 0u : lab::ret32() | 1u; it[1] = lab::ret32(); it[2] = lab::ret32();
    if (lab::ret32() & 1) return (eaxIn == itp) ? 0xA5A5A5A5u : eaxIn;
    return lab::ret32();
}
__declspec(naked) void sth_ct_S20() {
    __asm {
        mov  edx, [esp + 4]
        push eax
        call sth_ct_H20
        ret  4
    }
}
} // namespace

LAB_TEST(0x005AFD20, 101, STRREFTAB_ClearThis) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005AFD20);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&sth_ct_Free);
    cm.sites({0x005AFD64});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&sth_ct_S18);
    vt.set(20, (void*)&sth_ct_S20);
    lab::MockVT avt;
    avt.set(3, (void*)&lab::MockU32<3, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(self, 0, vt.slot);
        lab::putp(alloc, 0, avt.slot);
        if (c.rng.coin()) sc.globalPtr(0x006A8C58, alloc, sizeof alloc); else sc.globalPtr(0x006A8C58, nullptr, 0);
        void* const s = (c.rng.below(8) == 0) ? nullptr : static_cast<void*>(self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s); }, [&] { return h2::impl::STRREFTAB_ClearThis(s, k); });
    }
}
