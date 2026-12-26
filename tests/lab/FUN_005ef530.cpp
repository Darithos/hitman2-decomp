// Differential test: FUN_005ef530 (0x005EF530, __thiscall(a1, a2, a3, a4), RET 0x10) against the original code. this (a block with a MockVT: slot 19, one stack argument, returns AL = 0 / non-zero
// with junk upper bits) is the host; the .rdata pointer cells 0x00664450 (pristine 0x004242C0: __thiscall RET 4, returns the record R, a 0xD0-byte test block) and 0x0066445C (pristine 0x00424310:
// __thiscall RET 4, returns a random dword stored at R+0x38) are patched like IAT slots and restored. Direct callees (sites 0x005EF53B 0x005EF64E 0x005EF654): 0x005F93B0 (plain-RET thiscall,
// ECX = this+0x3E; returns the handle, 0 in a quarter of the cases), 0x00454440 (plain-RET thiscall, ECX = R), 0x00454420 (__cdecl, one argument = R). g_pSysInterface via lab::SysIf (reached
// through the .rdata cell 0x006643D8). EAX compared in full; R, A3, A4 are Scene blocks.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005ef530.cpp"

namespace {
uint8_t* gR530 = nullptr;
bool gZero530 = false;
uint32_t __fastcall k0530_Ref2Ptr(void* self, void*, uint32_t a) { lab::rec(0x00664450, self, a); return (uint32_t)(uintptr_t)gR530; }
uint32_t __fastcall k0530_Ptr2Ref(void* self, void*, uint32_t a) { lab::rec(0x0066445C, self, a); return lab::ret32(); }
uint32_t __fastcall k0530_H(void* self, void*) { lab::rec(0x005F93B0, self); const uint32_t r = lab::ret32(); return gZero530 ? 0u : (r | 1u); }
uint32_t __fastcall k0530_D(void* self, void*) { lab::rec(0x00454440, self); return lab::ret32(); }
uint32_t __cdecl k0530_Del(uint32_t p) { lab::rec(0x00454420, nullptr, p); return lab::ret32(); }
struct CellPatch530 {
    uintptr_t slot; uint32_t old;
    CellPatch530(uintptr_t s, void* fn) : slot(s) { DWORD prot; VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot); memcpy(&old, (void*)slot, 4); const uint32_t v = (uint32_t)(uintptr_t)fn; memcpy((void*)slot, &v, 4); }
    ~CellPatch530() { memcpy((void*)slot, &old, 4); }
};
}

LAB_TEST(0x005EF530, 324, FUN_005ef530) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t, void*, void*);
    const Fn original = (Fn)0x005EF530;
    CellPatch530 p1(0x00664450, (void*)&k0530_Ref2Ptr);
    CellPatch530 p2(0x0066445C, (void*)&k0530_Ptr2Ref);
    lab::CallMocks cm;
    cm.mock(0x005F93B0, (void*)&k0530_H);
    cm.mock(0x00454440, (void*)&k0530_D);
    cm.mock(0x00454420, (void*)&k0530_Del);
    cm.sites({0x005EF53B, 0x005EF64E, 0x005EF654});
    if (!cm.ok()) c.fail("call mocks not set up");
    alignas(16) uint8_t self[0x80], R[0xD0], A3[0x10], A4[0x10];
    gR530 = R;
    lab::MockVT vt;
    vt.set(19, (void*)&lab::MockBool<19, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(R, sizeof R); sc.add(A3, sizeof A3); sc.add(A4, sizeof A4);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, R, sizeof R);
        lab::fill(c.rng, A3, sizeof A3); lab::fill(c.rng, A4, sizeof A4);
        lab::putp(self, 0, vt.slot);
        gZero530 = (i % 4) == 0;
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, a1, a2, A3, A4); }, [&] { return h2::impl::FUN_005ef530(self, nullptr, a1, a2, A3, A4); });
    }
}
