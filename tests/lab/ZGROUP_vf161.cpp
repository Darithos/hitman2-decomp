// Differential test: ZGROUP_vf161 (0x00441640) against the original code. 0x005BDB40 (__thiscall, one stack arg, ECX = node, only AL used) is mocked; the mock
// sometimes repoints *cursor at another node, so the test fails if the reimplementation does not re-read *cursor after the call. The result in EAX is compared
// in full on every path (the original leaves node pointers / the new cursor / 0 there, not a bool).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf161.cpp"

namespace {
constexpr int kNodes = 6, kInfos = 6, kFlagBlocks = 4;
constexpr size_t kNodeSz = 0x70, kInfoSz = 0x60, kFbSz = 0x30;
alignas(16) uint8_t g_self[0x70];
alignas(16) uint8_t g_nodes[kNodes][kNodeSz];
alignas(16) uint8_t g_infos[kInfos][kInfoSz];
alignas(16) uint8_t g_fbs[kFlagBlocks][kFbSz];
alignas(16) uint8_t g_cursor[8];

// 0x005BDB40(node, 0x100021): AL = 0 or non-zero (upper bits random); sometimes moves *cursor to a node that has an info pointer (the original dereferences it next)
uint32_t __fastcall DB40Mock(void* self, void* /*edx*/, uint32_t arg) {
    lab::rec(0x005BDB40, self, arg);
    const uint32_t m = lab::ret32();
    if ((m & 3) == 0) {
        const uint32_t start = (m >> 4) % kNodes;
        for (uint32_t k = 0; k < kNodes; ++k) {
            const int i = (int)((start + k) % kNodes);
            if (lab::get32(g_nodes[i], 0x54) != 0) { lab::putp(g_cursor, 0, g_nodes[i]); break; }
        }
    }
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r & 0xFFFFFF00u) : (r | 1u);
}
} // namespace

LAB_TEST(0x00441640, 140, ZGROUP_vf161) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00441640;
    lab::CallMocks cm;
    cm.mock(0x005BDB40, (void*)&DB40Mock);
    cm.sites({0x00441688});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (int i = 0; i < kNodes; ++i) sc.add(g_nodes[i], kNodeSz);
    for (int i = 0; i < kInfos; ++i) sc.add(g_infos[i], kInfoSz);
    for (int i = 0; i < kFlagBlocks; ++i) sc.add(g_fbs[i], kFbSz);
    sc.add(g_cursor, sizeof g_cursor);
    for (int it = 0; it < 12000; ++it) {
        for (int k = 0; k < kFlagBlocks; ++k) {
            lab::fill(c.rng, g_fbs[k], kFbSz);
            uint32_t f = lab::get32(g_fbs[k], 0x23);
            f = c.rng.coin() ? (f | 0x100000u) : (f & ~0x100000u);
            lab::put32(g_fbs[k], 0x23, f);
        }
        for (int j = 0; j < kInfos; ++j) {
            lab::fill(c.rng, g_infos[j], kInfoSz);
            lab::putp(g_infos[j], 0x0C, g_fbs[c.rng.below(kFlagBlocks)]);
            lab::putp(g_infos[j], 0x50, c.rng.coin() ? nullptr : (void*)g_nodes[c.rng.below(kNodes)]);
        }
        for (int i = 0; i < kNodes; ++i) {
            lab::fill(c.rng, g_nodes[i], kNodeSz);
            lab::putp(g_nodes[i], 0x50, (i == 0 || c.rng.coin()) ? nullptr : (void*)g_nodes[c.rng.below((uint32_t)i)]);   // parent: always a LOWER node (the walk terminates)
            lab::putp(g_nodes[i], 0x54, c.rng.below(4) == 0 ? nullptr : (void*)g_infos[c.rng.below(kInfos)]);
            lab::putp(g_nodes[i], 0x60, c.rng.coin() ? nullptr : (void*)g_nodes[c.rng.below(kNodes)]);                       // sibling
        }
        lab::fill(c.rng, g_self, sizeof g_self);
        const uint32_t rk = c.rng.below(8);
        void* root = rk == 0 ? nullptr : rk == 1 ? (void*)(uintptr_t)0x12345678u : (void*)g_nodes[c.rng.below(kNodes)];
        lab::putp(g_self, 0x08, root);
        if (c.rng.coin()) lab::put32(g_self, 0x4C, 0);
        void* cur = (void*)g_nodes[c.rng.below(kNodes)];
        const uint32_t ck = c.rng.below(8);
        if (ck == 0 && root != nullptr && root != (void*)(uintptr_t)0x12345678u) cur = root;                 // first test: cursor == root
        if (ck == 1) { root = nullptr; lab::putp(g_self, 0x08, nullptr); lab::put32(g_self, 0x4C, 0); cur = nullptr; }   // cursor == root == null
        lab::fill(c.rng, g_cursor, sizeof g_cursor);
        lab::putp(g_cursor, 0, cur);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_cursor); }, [&] { return h2::impl::ZGROUP_vf161(g_self, nullptr, g_cursor); });
    }
}
