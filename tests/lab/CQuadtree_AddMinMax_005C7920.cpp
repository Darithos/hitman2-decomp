// Differential test: CQuadtree_AddMinMax_005C7920 (0x005C7920) against the original code. Mocks: 0x005C83B0 at 0x005C7A05
// (input in ECX, RET 0: logs ECX, returns a scripted EAX), 0x005C78E0 at 0x005C7A26 (RET 4: logs ECX and the tag, returns
// the test's node block), 0x005C7360 at 0x005C7A95 (__thiscall RET 4: logs ECX and the 7 descriptor dwords it is handed).
// Coordinates are drawn in range, at the 0 / 0xFFFF / 0x10000 / negative edges and out of range one at a time, with
// equal / ordered extents so every max-extent branch is taken. The tree object, the node and EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CQuadtree_AddMinMax_005C7920.cpp"

namespace {
uint8_t* g_qtNode = nullptr;
uint32_t __fastcall MQt83B0(void* self, void*) { lab::rec(0x005C83B0, self); return lab::ret32() & 0x1Fu; }
uint32_t __fastcall MQt78E0(void* self, void*, uint32_t tag) { lab::rec(0x005C78E0, self, tag); return (uint32_t)(uintptr_t)g_qtNode; }
uint32_t __fastcall MQt7360(void* self, void*, const uint32_t* d) {
    lab::rec(0x005C7360, self, d[0], d[1], d[2], d[3], d[4], d[5], d[6]);
    return lab::ret32();
}
int32_t QtCoord(lab::Rng& r) {
    switch (r.below(10)) {
        case 0: return 0;
        case 1: return 0xFFFF;
        case 2: return 0x10000;
        case 3: return -1;
        case 4: return (int32_t)r.u32();
        default: return (int32_t)r.below(0x10000);
    }
}
} // namespace

LAB_TEST(0x005C7920, 401, CQuadtree_AddMinMax_005C7920) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t);
    const Fn original = (Fn)(uintptr_t)0x005C7920;
    lab::CallMocks cm;
    cm.mock(0x005C83B0, (void*)&MQt83B0);
    cm.mock(0x005C78E0, (void*)&MQt78E0);
    cm.mock(0x005C7360, (void*)&MQt7360);
    cm.sites({0x005C7A05, 0x005C7A26, 0x005C7A95});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t node[0x20];
    g_qtNode = node;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        int32_t v[6];
        for (int k = 0; k < 6; ++k) v[k] = (int32_t)c.rng.below(0x10000);
        const uint32_t mode = c.rng.below(4);
        if (mode == 0) v[c.rng.below(6)] = QtCoord(c.rng);
        else if (mode == 1) for (int k = 0; k < 6; ++k) v[k] = QtCoord(c.rng);
        else if (mode == 2) {                                // small boxes: extents 0..3, ties between axes
            for (int k = 0; k < 3; ++k) { v[k] = (int32_t)c.rng.below(0x100); v[k + 3] = v[k] + (int32_t)c.rng.below(3) - 1; }
        }
        const uint32_t tag = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v[0], v[1], v[2], v[3], v[4], v[5], tag); },
                  [&] { return h2::impl::CQuadtree_AddMinMax_005C7920(self, nullptr, v[0], v[1], v[2], v[3], v[4], v[5], tag); });
    }
}
