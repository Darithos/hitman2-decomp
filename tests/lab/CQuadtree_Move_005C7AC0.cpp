// Differential test: CQuadtree_Move_005C7AC0 (0x005C7AC0, __thiscall(obj, pMin, pMax), RET 0xC) against the original code.
// A cell arena of sixteen 0x20-byte cells (pool base [this+4] = the arena, stride [this+0x10] = 0x20); the object's cell is one of them, its parent index / the
// parent's child words / the list heads are drawn so that every path runs: clamping of each coordinate, each of the size orders, size out of the cell's range (C),
// the "same cell" exit, a sibling cell under the same parent (A: existing child or a freshly allocated one), a far move (B), the empty-leaf free with the parent
// slot found at each index or not found, prev / next present or not, size <= 1.
// Mocks: 0x005C1BC0 (alloc, thiscall 1 arg RET 4: writes a scripted dword through its out pointer, returns a fresh 0x20 block; the out pointer is the function's
// own argument slot, a stack address that differs between the two runs, so it is not logged; the word read back from it shows that it was used),
// 0x005C1C00 / 0x005C72D0 (thiscall, 1 arg, RET 4), 0x005C83B0 (ECX in, RET 0), 0x005C7360 (thiscall RET 4: logs ECX and the 7 dwords of the descriptor).
// cov_waiver 0x005C7D6A / 0x005C7D6D (+0x2AA / +0x2AD): the null-parent stores; EBX = parent was dereferenced at 0x005C7D36 and written at 0x005C7D63 first (page 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CQuadtree_Move_005C7AC0.cpp"

namespace {
alignas(16) uint8_t Q7A_arena[16 * 0x20], Q7A_self[0x20], Q7A_obj[0x20], Q7A_prev[0x20], Q7A_next[0x20], Q7A_head[2][0x20], Q7A_new[0x20];
alignas(16) uint8_t Q7A_min[0x10], Q7A_max[0x10];

uint32_t __fastcall Q7A_Alloc(void* self, void*, uint32_t* out) {
    lab::rec(0x005C1BC0u, self);
    *out = lab::ret32();
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Q7A_new));
}
uint32_t __fastcall Q7A_Add(void* self, void*, const uint32_t* d) {
    lab::rec(0x005C7360u, self);
    for (int i = 0; i < 7; ++i) lab::g_env.log.push_back(d[i]);
    return lab::ret32();
}
int32_t Q7A_Center(uint32_t lo, uint32_t hi) { return (int32_t)(((int32_t)(hi - lo + 1u) >> 1) + (int32_t)lo); }
} // namespace

LAB_TEST(0x005C7AC0, 1250, CQuadtree_Move_005C7AC0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, void*);
    const Fn original = (Fn)0x005C7AC0;
    lab::CallMocks cm;
    cm.mock(0x005C1BC0, (void*)&Q7A_Alloc);
    cm.mock(0x005C1C00, (void*)&lab::MockU32<0x005C1C00, uint32_t>::fn);
    cm.mock(0x005C72D0, (void*)&lab::MockU32<0x005C72D0, uint32_t>::fn);
    cm.mock(0x005C83B0, (void*)&lab::MockU32<0x005C83B0>::fn);
    cm.mock(0x005C7360, (void*)&Q7A_Add);
    cm.sites({0x005C7D31, 0x005C7D55, 0x005C7E4D, 0x005C7E55, 0x005C7E63, 0x005C7F38, 0x005C7F40, 0x005C7F50, 0x005C7F93});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(Q7A_arena, sizeof Q7A_arena);
    sc.add(Q7A_self, sizeof Q7A_self);
    sc.add(Q7A_obj, sizeof Q7A_obj);
    sc.add(Q7A_prev, sizeof Q7A_prev);
    sc.add(Q7A_next, sizeof Q7A_next);
    for (int k = 0; k < 2; ++k) sc.add(Q7A_head[k], sizeof Q7A_head[k]);
    sc.add(Q7A_new, sizeof Q7A_new);
    sc.add(Q7A_min, sizeof Q7A_min);
    sc.add(Q7A_max, sizeof Q7A_max);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Q7A_arena));
    for (int it = 0; it < 6000; ++it) {
        lab::fill(c.rng, Q7A_arena, sizeof Q7A_arena);
        lab::fill(c.rng, Q7A_self, sizeof Q7A_self);
        lab::fill(c.rng, Q7A_obj, sizeof Q7A_obj);
        lab::fill(c.rng, Q7A_prev, sizeof Q7A_prev);
        lab::fill(c.rng, Q7A_next, sizeof Q7A_next);
        for (int k = 0; k < 2; ++k) lab::fill(c.rng, Q7A_head[k], sizeof Q7A_head[k]);
        lab::fill(c.rng, Q7A_new, sizeof Q7A_new);
        lab::fill(c.rng, Q7A_min, sizeof Q7A_min);
        lab::fill(c.rng, Q7A_max, sizeof Q7A_max);
        // cells: child words 0 or 1..15, list heads null or a head block
        for (uint32_t k = 0; k < 16; ++k) {
            uint8_t* const cl = Q7A_arena + k * 0x20;
            for (uint32_t w = 0; w < 4; ++w) {
                const uint16_t v = c.rng.below(3) != 0 ? 0 : static_cast<uint16_t>(1 + c.rng.below(15));
                std::memcpy(cl + 2 + 2 * w, &v, 2);
            }
            lab::putp(cl, 0xC, c.rng.below(2) ? nullptr : (void*)Q7A_head[c.rng.below(2)]);
        }
        lab::put32(Q7A_self, 4, base);
        lab::put32(Q7A_self, 0x10, 0x20);
        // the object's cell, its parent, its depth
        const uint32_t k = c.rng.below(16);
        uint8_t* const node = Q7A_arena + k * 0x20;
        const uint32_t pid = c.rng.below(5) == 0 ? 0 : 1 + c.rng.below(15);
        std::memcpy(node, &pid, 2);
        uint8_t* const parent = Q7A_arena + pid * 0x20;
        const uint32_t d = c.rng.below(10) == 0 ? (c.rng.u32() & 0xFF) : 1 + c.rng.below(15);
        node[0xA] = static_cast<uint8_t>(d);
        if (c.rng.below(2)) {                                            // make it an empty leaf (after the unlink)
            for (uint32_t w = 0; w < 4; ++w) { const uint16_t z = 0; std::memcpy(node + 2 + 2 * w, &z, 2); }
            if (c.rng.below(4) == 0) { const uint16_t v = 1 + c.rng.below(15); std::memcpy(node + 2 + 2 * c.rng.below(4), &v, 2); }
            if (c.rng.below(3)) {                                        // the parent refers to it at a random index
                const uint16_t kk = static_cast<uint16_t>(k);
                std::memcpy(parent + 2 + 2 * c.rng.below(4), &kk, 2);
            }
        }
        lab::putp(Q7A_obj, 0, c.rng.below(2) ? nullptr : (void*)Q7A_next);
        lab::putp(Q7A_obj, 4, c.rng.below(2) ? nullptr : (void*)Q7A_prev);
        lab::putp(Q7A_obj, 0x18, node);
        // old box
        const uint32_t cell = 0x10000u >> (d & 31);
        uint32_t ob[6];
        for (int a = 0; a < 3; ++a) {
            ob[a] = c.rng.below(0x10000);
            ob[a + 3] = c.rng.below(4) == 0 ? c.rng.below(0x10000) : ob[a] + c.rng.below(cell ? cell : 1);
        }
        for (int a = 0; a < 6; ++a) { const uint16_t v = static_cast<uint16_t>(ob[a]); std::memcpy(Q7A_obj + 0xC + 2 * a, &v, 2); }
        const int32_t ocx = Q7A_Center(ob[0] & 0xFFFF, ob[3] & 0xFFFF), ocz = Q7A_Center(ob[2] & 0xFFFF, ob[5] & 0xFFFF);
        // new box: sizes and centre
        const uint32_t mode = c.rng.below(5);
        int32_t s[3];
        for (int a = 0; a < 3; ++a) {
            if (mode == 4) s[a] = c.rng.below(3) == 0 ? (int32_t)c.rng.below(3) : (int32_t)c.rng.below(0x11000);
            else s[a] = (int32_t)(cell / 2 + c.rng.below(cell / 2 + 1));
        }
        int32_t ctr[3];
        for (int a = 0; a < 3; ++a) {
            const int32_t oc = (a == 0) ? ocx : (a == 2 ? ocz : (int32_t)c.rng.below(0x10000));
            if (mode == 0) ctr[a] = (int32_t)((uint32_t)oc & ~(cell - 1)) + (int32_t)c.rng.below(cell ? cell : 1);
            else if (mode == 1 || mode == 2) ctr[a] = (int32_t)((uint32_t)oc & ~(2 * cell - 1)) + (int32_t)c.rng.below(cell ? 2 * cell : 1);
            else ctr[a] = (int32_t)c.rng.below(0x10000);
            if (mode == 2 && a != 1 && c.rng.below(2)) ctr[a] = (int32_t)c.rng.below(0x10000);
        }
        for (int a = 0; a < 3; ++a) {
            int32_t lo = ctr[a] - (s[a] >> 1);
            int32_t hi = lo + s[a] - 1;
            if (c.rng.below(12) == 0) lo = -(int32_t)c.rng.below(0x100000) - 1;
            if (c.rng.below(12) == 0) hi = 0x10000 + (int32_t)c.rng.below(0x100000);
            if (c.rng.below(40) == 0) lo = (c.rng.below(2) ? 0 : -1);
            if (c.rng.below(40) == 0) hi = (c.rng.below(2) ? 0xFFFF : 0x10000);
            lab::put32(Q7A_min, 4 * a, (uint32_t)lo);
            lab::put32(Q7A_max, 4 * a, (uint32_t)hi);
        }
        void* const self = Q7A_self;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, Q7A_obj, Q7A_min, Q7A_max); },
                  [&] { return h2::impl::CQuadtree_Move_005C7AC0(self, nullptr, Q7A_obj, (int32_t*)Q7A_min, (int32_t*)Q7A_max); });
    }
}
