// Differential test: ZPATHGROUP_vf171 (0x0044B2F0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object = the ECX of 0x00424330).
// The list object at this+0x5C has a mock vtable: slot 18 (iterator pointer: fills the 12-byte local with random bytes), slot 20 (iterator pointer: logs the 12 bytes it finds, writes new random bytes
// whose dword 0 is zero in a third of the cases, returns a random element id), slot 3 (NAKED pass-through: returns its entry EAX unchanged half of the time, so the reimplementation must preload EAX
// with the vtable pointer exactly as the original does). Direct call 0x00424330 (1 arg) returns one of the element objects (slot 127, 1 arg) or null. The loop runs 0..many times.
// The null this+0x5C case cannot be driven (the original dereferences it unchecked at the end).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZPATHGROUP_vf171.cpp"

namespace {
uint32_t __cdecl HSlot3(void* ecxv, uint32_t eaxIn) {
    lab::rec(3, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void MSlot3() {                                  // __thiscall(ecx), plain RET: HSlot3(ecx, eax)
    __asm {
        push eax
        push ecx
        call HSlot3
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M18(void* self, void*, void* it) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) lab::put32(it, 4 * i, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M20(void* self, void*, void* it) {
    lab::rec(20, self, lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    const uint32_t z = lab::ret32();
    lab::put32(it, 0, (z % 3 == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(it, 4, lab::ret32());
    lab::put32(it, 8, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044B2F0, 115, ZPATHGROUP_vf171) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044B2F0;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t lst[0x40];
    alignas(16) uint8_t elA[0x40];
    alignas(16) uint8_t elB[0x40];
    lab::g_retPtrs.assign({(void*)elA, (void*)elB, (void*)nullptr});
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0044B32C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT lstVt, elVt;
    lstVt.set(18, (void*)&M18);
    lstVt.set(20, (void*)&M20);
    lstVt.set(3, (void*)&MSlot3);
    elVt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lst, sizeof lst);
    sc.add(elA, sizeof elA);
    sc.add(elB, sizeof elB);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, elA, sizeof elA);
        lab::fill(c.rng, elB, sizeof elB);
        sys.fill(c.rng);
        lab::putp(self, 0x5C, lst);
        lab::putp(lst, 0, lstVt.slot);
        lab::putp(elA, 0, elVt.slot);
        lab::putp(elB, 0, elVt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPATHGROUP_vf171(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
