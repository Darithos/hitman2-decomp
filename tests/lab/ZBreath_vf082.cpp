// Differential test: ZBreath_vf082 (0x0042D1F0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) via tests/lab/sysif.h.
//   0x00422270  __thiscall, no stack args, plain RET: logs ECX (= sys+0x98 read before the call) and returns the CCom block `com`. It also PERTURBS memory (decided by the scripted random stream,
//               identical for both sides): [self+8] gets a new value (the original keeps the old one in EBX), [sys+0x98] points at another engine block, and/or the global 0x006A8C64 itself
//               points at a second sysinterface block, so the re-reads after this call are checked in position and in value.
//   0x00424300  __thiscall(ecx, 1 stack arg) RET 4 (as the real one: jmp 0x00428370, `ret 4`): logs ECX and the argument; returns a random full EAX; sometimes swaps the vtable pointer of `com` (the original read it before the call).
//   vtable slot 24 (0x60) of `com` / of the swapped vtable (ids 24 / 25, so the log shows which was used): __thiscall(3 stack args) RET 0xC: logs this and the three arguments.
// EAX: the original returns `lea eax,[esp+0x10]`, the address of its own `push ecx` stack slot: a caller-frame dependent stack address that can never equal ours. It is checked to be a stack
// address (within 64 KB of a local of the test) on both sides, then both lambdas return 0: EAX is therefore NOT compared bit for bit (documented in the source header).
// The compare `this+0x24 == &slot` can only hold when the object lives on the stack at exactly that address; it is not driven (both outcomes are the same instruction path as far as coverage goes).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBreath_vf082.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_com = nullptr;
uint8_t* g_eng2 = nullptr;
uint8_t* g_sys = nullptr;
uint8_t* g_sys2 = nullptr;
lab::MockVT* g_vtCom2 = nullptr;

void perturbSys() {
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_self, 0x8, lab::ret32());
    if (r & 2) lab::putp(g_sys, 0x98, g_eng2);
    if (r & 4) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)((r & 8) ? g_sys2 : g_sys));
}
void* __fastcall M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    perturbSys();
    return g_com;
}
uint32_t __fastcall M424300(void* self, void*, uint32_t a) {
    lab::rec(0x00424300, self, a);
    if (lab::ret32() & 1) lab::putp(g_com, 0, g_vtCom2->slot);
    return lab::ret32();
}
uint32_t __fastcall Com24(void* self, void*, const void* a, uint32_t b, uint32_t n) { lab::rec(24, self, a, b, n); return lab::ret32(); }
uint32_t __fastcall Com25(void* self, void*, const void* a, uint32_t b, uint32_t n) { lab::rec(25, self, a, b, n); return lab::ret32(); }
bool nearStack(uint32_t v, const void* probe) {
    const int64_t d = (int64_t)v - (int64_t)(uint32_t)(uintptr_t)probe;
    return d > -0x10000 && d < 0x10000;
}
} // namespace

LAB_TEST(0x0042D1F0, 151, ZBreath_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042D1F0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424300, (void*)&M424300);
    cm.sites({0x0042D205, 0x0042D21D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtCom, vtCom2;
    vtCom.set(24, (void*)&Com24);
    vtCom2.set(24, (void*)&Com25);
    g_vtCom2 = &vtCom2;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t com[0x40];
    alignas(16) uint8_t eng2[0x40];
    alignas(16) uint8_t eng3[0x40];
    alignas(16) uint8_t sys2[0x2000];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(com, sizeof com);
    sc.add(eng2, sizeof eng2);
    sc.add(eng3, sizeof eng3);
    sc.add(sys2, sizeof sys2);
    sys.declare(sc);
    g_self = self; g_com = com; g_eng2 = eng2; g_sys = sys.blk; g_sys2 = sys2;
    volatile uint32_t probe = 0;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, com, sizeof com);
        lab::fill(c.rng, eng2, sizeof eng2);
        lab::fill(c.rng, eng3, sizeof eng3);
        lab::fill(c.rng, sys2, sizeof sys2);
        sys.fill(c.rng);
        lab::putp(sys2, 0x98, eng3);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                  // the mocks may re-point the global: start every case from g_pSysInterface = sys.blk
        lab::putp(com, 0, vtCom.slot);
        lab::Both(c, sc, c.rng.u32(),
             [&] { const uint32_t r = original(self); c.eq32(nearStack(r, const_cast<uint32_t*>(&probe)) ? 1u : 0u, 1u, "original EAX is a stack address"); return 0u; },
             [&] { const uint32_t r = h2::impl::ZBreath_vf082(self, nullptr); c.eq32(nearStack(r, const_cast<uint32_t*>(&probe)) ? 1u : 0u, 1u, "our EAX is a stack address"); return 0u; });
    }
}
