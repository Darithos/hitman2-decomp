// Differential test: FUN_005fb650 (0x005FB650) against the original code (__thiscall, one stack argument `ev`, RET 4): find-or-add. The direct call 0x005FB600 (site 0x005FB659, __thiscall, one stack
// argument, RET 4) is mocked (random, zero about half of the time); otherwise [this+8]->slot1(0) (NAKED pass-through mock: returns its entry EAX = the vtable pointer, an alias pointer into the
// system-interface block, or an entry block) gives the new entry, ev->slot115(0x2007D0) gives AL (junk upper bits), and the entry plus the 0x38 offset of g_pSysInterface (reached through the .rdata
// constant 0x006643D8 = &g_pSysInterface) are written. The alias case (entry+8 == g_pSysInterface+0x38: no copy) is driven through the slot-1 mock.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005fb650.cpp"

namespace {
struct SB650Vt { alignas(16) uint8_t pad[16]; lab::MockVT vt; uint8_t pad2[16]; };
SB650Vt g_sb650_listvt;
alignas(16) uint8_t g_sb650_list[0x40];
alignas(16) uint8_t g_sb650_ev[0x40];
alignas(16) uint8_t g_sb650_node[3][0x30];
alignas(16) uint8_t g_sb650_self[0x40];
lab::SysIf g_sb650_sys;

uint32_t __cdecl SB650_H1(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(1, ecxv, eaxIn, arg);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (uint32_t)(uintptr_t)(g_sb650_sys.blk + 0x38 - 8 + 4);       // entry + 8 == g_pSysInterface + 0x38 (entry = result - 4)
        default: return (uint32_t)(uintptr_t)(g_sb650_node[(r >> 4) % 3] + 8);
    }
}
__declspec(naked) void SB650_M1() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call SB650_H1
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005FB650, 86, FUN_005fb650) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005FB650;
    lab::CallMocks cm;
    cm.mock(0x005FB600, (void*)&lab::MockZ<0x005FB600, uint32_t>::fn);
    cm.sites({0x005FB659});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT evvt;
    evvt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    g_sb650_listvt.vt.set(1, (void*)&SB650_M1);
    lab::Scene sc;
    sc.add(&g_sb650_listvt, sizeof g_sb650_listvt);
    sc.add(g_sb650_list, sizeof g_sb650_list);
    sc.add(g_sb650_ev, sizeof g_sb650_ev);
    for (auto& n : g_sb650_node) sc.add(n, sizeof n);
    sc.add(g_sb650_self, sizeof g_sb650_self);
    g_sb650_sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        g_sb650_listvt.vt.set(1, (void*)&SB650_M1);                    // the original/our write through the pass-through entry EAX (= the vtable pointer) can overwrite slot 1
        lab::fill(c.rng, g_sb650_list, sizeof g_sb650_list);
        lab::fill(c.rng, g_sb650_ev, sizeof g_sb650_ev);
        for (auto& n : g_sb650_node) lab::fill(c.rng, n, sizeof n);
        lab::fill(c.rng, g_sb650_self, sizeof g_sb650_self);
        g_sb650_sys.fill(c.rng);
        lab::putp(g_sb650_list, 0, g_sb650_listvt.vt.slot);
        lab::putp(g_sb650_ev, 0, evvt.slot);
        lab::putp(g_sb650_self, 8, g_sb650_list);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_sb650_self, g_sb650_ev); },
                  [&] { return h2::impl::FUN_005fb650(g_sb650_self, nullptr, g_sb650_ev); });
    }
}
