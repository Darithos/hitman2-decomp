// Differential test: ZGROUP_vf107 (0x0043FC60, RET 20): r = 0x0043CA60(this, a1, a2, a3, a4, 0) (mocked direct call, 5 stack arguments, site 0x0043FC7D; answers 0 about half of the time);
// `if (low byte of a5 != 0 && r != 0)` walk the child list this+0x50 (next = node+0x60) calling obj->vf107(r, a2, 0, name, 1) (vtable +0x1AC, 5 stack arguments; name = [obj+4], or the
// address of the .data string 0x00684A94 when that is zero); the return value is r on every path.
//   * a5: the low byte is zero half of the time (with random upper bits: only the BYTE counts);
//   * a child with a null object (node+0x54 == 0): the original calls the global handler [0x006A8C88] (a logging mock that repairs the node, like a real "allocate it" handler would) or, when
//     the global is null, executes INT3 (a vectored handler of this test logs it, advances EIP and repairs the nodes the same way) and continues: both sides then see the repaired node;
//   * the first node may be null (no iteration); chains of 0..4 nodes. The ECX the original has at the handler call is undefined and is not compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf107.cpp"

namespace {
constexpr int N = 4;
alignas(16) uint8_t g_nodes[N][0x80];
alignas(16) uint8_t g_fix[0x40];
void FixNodes() {
    for (int k = 0; k < N; ++k)
        if (lab::get32(g_nodes[k], 0x54) == 0) lab::putp(g_nodes[k], 0x54, g_fix);
}
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    FixNodes();
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
void __cdecl HHandler() {
    lab::rec(0x00006A88u, nullptr);
    FixNodes();
    lab::ret32();
}
__declspec(naked) void HandlerMock() {
    __asm {
        call HHandler
        ret
    }
}
} // namespace

LAB_TEST(0x0043FC60, 121, ZGROUP_vf107) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043FC60;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::CallMocks cm;
    cm.mock(0x0043CA60, (void*)&lab::MockZ<0x0043CA60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0043FC7D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtObj;
    vtObj.set(107, (void*)&lab::MockU32<107, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t objs[N][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_fix, sizeof g_fix);
    for (int k = 0; k < N; ++k) { sc.add(g_nodes[k], sizeof g_nodes[k]); sc.add(objs[k], sizeof objs[k]); }
    sc.global(0x006A8C88);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_fix, sizeof g_fix);
        lab::putp(g_fix, 0, vtObj.slot);
        lab::put32(g_fix, 4, c.rng.u32());
        const int len = c.rng.below(N + 1);
        for (int k = 0; k < N; ++k) {
            lab::fill(c.rng, g_nodes[k], sizeof g_nodes[k]);
            lab::fill(c.rng, objs[k], sizeof objs[k]);
            lab::putp(objs[k], 0, vtObj.slot);
            if (c.rng.below(3) == 0) lab::put32(objs[k], 4, 0);                              // name == 0 -> the .data string 0x00684A94
            lab::putp(g_nodes[k], 0x54, c.rng.below(8) == 0 ? nullptr : (void*)objs[k]);
            lab::putp(g_nodes[k], 0x60, k + 1 < len ? (void*)g_nodes[k + 1] : nullptr);
        }
        lab::putp(self, 0x50, len > 0 && c.rng.below(8) != 0 ? (void*)g_nodes[0] : nullptr);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&HandlerMock);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        uint32_t a5 = c.rng.u32();
        switch (c.rng.below(4)) { case 0: a5 &= ~0xFFu; break; case 1: a5 = (a5 & ~0xFFu) | 1u; break; case 2: a5 |= 0xFFu; break; default: break; }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZGROUP_vf107(self, nullptr, a1, a2, a3, a4, a5); });
    }
    RemoveVectoredExceptionHandler(veh);
}
