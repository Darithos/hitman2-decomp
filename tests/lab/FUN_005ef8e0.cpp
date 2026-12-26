// Differential test: FUN_005ef8e0 (0x005EF8E0, __thiscall, one stack argument a1, RET 4). The sub-objects at this+0x4AB4 (vtable stored AT that address: slots 10 and 15) and this+0x4A08
// (slot 1) have mock vtables; slot 10 is a NAKED pass-through mock (one argument; logs its entry EAX = the vtable pointer; returns it unchanged / zero / only AL replaced / random) because
// the whole EAX is tested. g_pSysInterface (0x006A8C64, lab::SysIf fixture) is read (engine object at +0x98). The call `call [0x00664450]` goes to the constant 0x004242C0 (__stdcall, one
// argument, ignores ECX): the test points that rdata cell at a __stdcall mock for the ORIGINAL (like an IAT slot) and registers the same mock for the reimplementation's direct call. The
// mock returns 0 or the record block (whose dword at +4 must become 3). Full EAX and the record are compared.
#include "lab.h"
#include "sysif.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ef8e0.cpp"

namespace {
uint8_t* g_rec5ef8e0 = nullptr;
uint32_t __stdcall N5ef8e0_M4242C0(uint32_t a1) {
    lab::rec(0x004242C0, nullptr, a1);
    return (lab::ret32() % 3 == 0) ? 0u : (uint32_t)(uintptr_t)g_rec5ef8e0;
}
struct N5ef8e0_CellPatch {
    uintptr_t slot; uint32_t old;
    N5ef8e0_CellPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~N5ef8e0_CellPatch() { memcpy((void*)slot, &old, 4); }
};
uint32_t __cdecl N5ef8e0_H10(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(10, ecxIn, a, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void N5ef8e0_M10() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call N5ef8e0_H10
                                               add  esp, 12
                                               ret  4 } }
} // namespace

LAB_TEST(0x005EF8E0, 93, FUN_005ef8e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EF8E0;
    N5ef8e0_CellPatch patch(0x00664450, (void*)&N5ef8e0_M4242C0);
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&N5ef8e0_M4242C0);
    lab::SysIf sys;
    lab::MockVT vtSub, vtSub2;
    vtSub.set(10, (void*)&N5ef8e0_M10);
    vtSub.set(15, (void*)&lab::MockVoid<15, uint32_t>::fn);
    vtSub2.set(1, (void*)&lab::MockVoid<1, uint32_t>::fn);
    alignas(16) uint8_t self[0x4B80];
    alignas(16) uint8_t rec[0x20];
    g_rec5ef8e0 = rec;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        sys.fill(c.rng);
        lab::putp(self, 0x4AB4, vtSub.slot);
        lab::putp(self, 0x4A08, vtSub2.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005ef8e0(self, nullptr, a1); });
    }
}
