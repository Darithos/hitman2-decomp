// Differential test: ZGROUP_vf051 (0x00440F90) against the original code. Both callees are __thiscall with one stack argument and are mocked:
//   0x0043D220 (called once on the group) and 0x005BC3F0 (once per child). The mocks sometimes REWRITE the link fields (this+0x50 / child+0x60), so the test
//   fails if the reimplementation reads a link before a call instead of after it. EAX (the last callee's result) is compared in full.
//   The child mock is a naked pass-through like the real callee: it sometimes returns WITHOUT writing EAX, sometimes writes only AL, sometimes all of EAX, and it logs the EAX it is entered
//   with (the original enters it with the previous call's result), so a reimplementation that does not preload EAX fails both the log and the full-EAX compare.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf051.cpp"

namespace {
constexpr int kNodes = 6;
constexpr size_t kBlk = 0x70;
alignas(16) uint8_t g_self[kBlk];
alignas(16) uint8_t g_nodes[kNodes][kBlk];

int nodeIndex(const void* p) {
    for (int i = 0; i < kNodes; ++i)
        if (p == g_nodes[i]) return i;
    return -1;
}

// 0x0043D220(this, arg): sometimes repoints this->0x50 at a node or at null
uint32_t __fastcall BaseMock(void* self, void* /*edx*/, uint32_t arg) {
    lab::rec(0x0043D220, self, arg);
    const uint32_t m = lab::ret32();
    if ((m & 3) == 0) {
        const uint32_t k = (m >> 4) % (kNodes + 1);
        lab::putp(self, 0x50, k == kNodes ? nullptr : g_nodes[k]);
    }
    return lab::ret32();
}

// 0x005BC3F0(child, arg): sometimes rewrites child->0x60 to null or to a node with a higher index (keeps the chains acyclic).
// Like the real callee (`mov al,[esp+4]` ... childless exit `ret 4`) it does not always write EAX: a NAKED pass-through that gets the EAX it is entered with (eaxIn = the previous callee's result
// in the original), logs it, and either returns with EAX untouched, writes only AL, or writes all of EAX.
uint32_t __cdecl ChildHelper(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x005BC3F0, self, arg, eaxIn);
    const uint32_t m = lab::ret32();
    const int i = nodeIndex(self);
    if ((m & 3) == 0 && i >= 0) {
        const uint32_t room = (uint32_t)(kNodes - 1 - i);
        const uint32_t k = (m >> 4) % (room + 1);
        lab::putp(self, 0x60, k == room ? nullptr : g_nodes[i + 1 + k]);
    }
    switch (lab::ret32() & 3) {
    case 0: return eaxIn;                                                      // returns without writing EAX
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // writes only AL
    default: return lab::ret32();                                              // writes all of EAX
    }
}
__declspec(naked) void ChildMock() {        // __thiscall, one stack argument, RET 4: calls ChildHelper(ecx, eax, arg) and returns its result in EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call ChildHelper
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x00440F90, 41, ZGROUP_vf051) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00440F90;
    lab::CallMocks cm;
    cm.mock(0x0043D220, (void*)&BaseMock);
    cm.mock(0x005BC3F0, (void*)&ChildMock);
    cm.sites({0x00440F99, 0x00440FA8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (int i = 0; i < kNodes; ++i) sc.add(g_nodes[i], kBlk);
    for (int it = 0; it < 6000; ++it) {
        lab::fill(c.rng, g_self, sizeof g_self);
        for (int i = 0; i < kNodes; ++i) {
            lab::fill(c.rng, g_nodes[i], kBlk);
            const uint32_t room = (uint32_t)(kNodes - 1 - i);
            const uint32_t k = c.rng.below(room + 2);                      // 0..room-1: a later node, otherwise null
            lab::putp(g_nodes[i], 0x60, k < room ? (void*)g_nodes[i + 1 + k] : nullptr);
        }
        const uint32_t head = c.rng.below(kNodes + 2);                     // 0..kNodes-1: a node, else null (no children)
        lab::putp(g_self, 0x50, head < kNodes ? (void*)g_nodes[head] : nullptr);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, arg); }, [&] { return h2::impl::ZGROUP_vf051(g_self, nullptr, arg); });
    }
}
