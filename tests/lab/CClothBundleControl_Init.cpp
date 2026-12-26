// Differential test: CClothBundleControl_Init (0x004CC0A0, __thiscall, RET 8, both stack arguments unread; the original returns the caller's EAX when the list pointer [this+0x72] is null: called
// through lab::EaxThunk, the same K is passed as entryEax). The list object has a mock vtable: slot 18 (begin) writes the 12-byte iterator behind its argument, slot 21 (next) returns an entry node
// pointer for a scripted number of rounds, then 0 (full EAX write: a leaky callee would hand a non-pointer to the dereference). Entry nodes: [node] = id, [node+4] = an object with a mock vtable (slot 5,
// no argument). 0x00424330 (site 4CC0DE): __thiscall on the engine object [[g_pSysInterface]+0x98], one stack argument (the id), RET 4. The mocks log iterator pointers only as non-null (stack addresses).
// Global fixture: g_pSysInterface 0x006A8C64 (sysif.h). The list pointer is null in a fifth of the cases.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/CClothBundleControl_Init.cpp"

namespace {
alignas(16) uint8_t g_nodes[4][0x20];
alignas(16) uint8_t g_objs[4][0x40];
int g_round = 0, g_total = 0;
uint32_t __fastcall stf_cbci_S18(void* self, void*, uint32_t* it) {
    lab::rec(18, self, it != nullptr);
    g_round = 0;
    g_total = static_cast<int>(lab::ret32() % 5u);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall stf_cbci_S21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it != nullptr);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    const uint32_t r = lab::ret32();
    if (g_round >= g_total) return 0u;
    return reinterpret_cast<uint32_t>(g_nodes[(g_round++ + (r & 3)) & 3]);
}
} // namespace

LAB_TEST(0x004CC0A0, 102, CClothBundleControl_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x004CC0A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004CC0DE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT listVt, objVt;
    listVt.set(18, (void*)&stf_cbci_S18);
    listVt.set(21, (void*)&stf_cbci_S21);
    objVt.set(5, (void*)&lab::MockU32<5>::fn);
    alignas(16) uint8_t self[0x100], list[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (auto& n : g_nodes) sc.add(n, sizeof n);
    for (auto& o : g_objs) sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, g_nodes[k], sizeof g_nodes[k]);
            lab::fill(c.rng, g_objs[k], sizeof g_objs[k]);
            lab::putp(g_objs[k], 0, objVt.slot);
            lab::putp(g_nodes[k], 4, g_objs[k]);
        }
        sys.fill(c.rng);
        lab::putp(list, 0, listVt.slot);
        if (c.rng.u32() % 5u == 0) lab::put32(self, 0x72, 0u); else lab::putp(self, 0x72, list);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CClothBundleControl_Init(self, k, a1, a2); });
    }
}
