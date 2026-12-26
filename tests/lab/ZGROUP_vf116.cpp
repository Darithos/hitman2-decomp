// Differential test: ZGROUP_vf116 (0x004414D0) against the original code, with the g_pSysInterface fixture (0x006A8C64) read twice per node.
// this+0x50 heads a chain of nodes (next link at node+0x60, length 0..4); a1 is a POINTER to a mock object whose slot 10 (RET 4) is zero about half of the time; slot 116 of the
// objects returned by 0x00424330 (RET 8). Mocked direct callees: 0x0043E8B0 (__thiscall, 2 stack args), 0x00424300 (1 stack arg, result passed on as the slot-10 argument), 0x00424330.
// The slot-10 mock churns: it re-points g_pSysInterface between two fixtures (the ECX of the following 0x00424330 call is logged) and re-links a node's next pointer forward or to
// null AFTER the original has read the node (the original reads the link at the end of the iteration: a link read before the calls differs).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGROUP_vf116.cpp"

namespace {
lab::Scene* g_sc;
lab::SysIf* g_sys[2];
uint8_t* g_nodes[4];

uint32_t __fastcall Slot10(void* self, void*, uint32_t a) {
    lab::rec(10, self, a);
    const uint32_t r = lab::ret32();
    if (r & 4) g_sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_sys[(r >> 4) & 1]->blk);
    if (r & 8) {
        const unsigned k = (r >> 8) % 4, j = (r >> 12) % 5;                      // new link of node k: a LATER node (no cycles) or null
        lab::put32(g_nodes[k], 0x60, (j > k && j < 4) ? (uint32_t)(uintptr_t)g_nodes[j] : 0u);
    }
    return (r & 3) ? (r | 0x10000u) : 0u;                                        // zero half of the time, else non-zero (full EAX compared)
}
} // namespace

LAB_TEST(0x004414D0, 106, ZGROUP_vf116) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004414D0;
    lab::MockVT vtA, vtObj;
    vtA.set(10, (void*)&Slot10);
    vtObj.set(116, (void*)&lab::MockU32<116, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0043E8B0, (void*)&lab::MockU32<0x0043E8B0, uint32_t, uint32_t>::fn);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004414DF, 0x004414FC, 0x0044151B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], node[4][0x80], A[0x40], obj[3][0x40];
    lab::SysIf sys, sys2;
    g_sys[0] = &sys; g_sys[1] = &sys2;
    for (int k = 0; k < 4; ++k) g_nodes[k] = node[k];
    lab::g_retPtrs = {obj[0], obj[1], obj[2]};                                   // the result is dereferenced unchecked: never null
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    for (auto& b : node) sc.add(b, sizeof b);
    sc.add(A, sizeof A);
    for (auto& b : obj) sc.add(b, sizeof b);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& b : node) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, A, sizeof A);
        lab::putp(A, 0, vtA.slot);
        for (auto& b : obj) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vtObj.slot); }
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                    // the mock re-points it: reset every case
        const unsigned len = c.rng.below(5);                                     // 0 = no children
        for (unsigned k = 0; k < 4; ++k) lab::put32(node[k], 0x60, (k + 1 < len) ? (uint32_t)(uintptr_t)node[k + 1] : 0u);
        lab::put32(self, 0x50, len ? (uint32_t)(uintptr_t)node[0] : 0u);
        const uint32_t a1 = (uint32_t)(uintptr_t)A, a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZGROUP_vf116(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
