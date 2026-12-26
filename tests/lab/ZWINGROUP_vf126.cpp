// Differential test: ZWINGROUP_vf126 (0x004BB920) against the original code. The direct callees 0x004347F0 / 0x005BB070 / 0x005B30B0 (all __thiscall, RET 0, ECX read) are
// mocked, the children's slot 126 (RET 8) is a vtable mock; the node chain (+0x50 / +0x60) and child pointers (+0x54) are built in test memory. EAX (= the last 0x5B30B0
// result, scripted 32-bit) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINGROUP_vf126.cpp"

LAB_TEST(0x004BB920, 151, ZWINGROUP_vf126) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BB920;
    lab::CallMocks cm;
    cm.mock(0x004347F0, (void*)&lab::MockZ<0x004347F0>::fn);                      // zero about half of the time, else non-zero (full 32 bits)
    cm.mock(0x005BB070, (void*)&lab::MockU32<0x005BB070>::fn);
    cm.mock(0x005B30B0, (void*)&lab::MockU32<0x005B30B0>::fn);
    cm.sites({0x004BB92A, 0x004BB935, 0x004BB93E, 0x004BB955, 0x004BB962, 0x004BB96C, 0x004BB973, 0x004BB97A, 0x004BB9AC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(126, (void*)&lab::MockVoid<126, uint32_t, uint32_t>::fn);               // child->vf126(indent + 4, 0), RET 8
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t node[5][0x70];
    alignas(16) uint8_t obj[3][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : node) sc.add(n, sizeof n);
    for (auto& o : obj) sc.add(o, sizeof o);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : node) lab::fill(c.rng, n, sizeof n);
        for (auto& o : obj) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        // child chain of 0..5 nodes; each node's object is null about one time in four
        const unsigned len = c.rng.below(6);
        for (unsigned k = 0; k < len; ++k) {
            lab::putp(node[k], 0x60, (k + 1 < len) ? (const void*)node[k + 1] : nullptr);
            lab::putp(node[k], 0x54, (c.rng.below(4) == 0) ? nullptr : (const void*)obj[c.rng.below(3)]);
        }
        lab::putp(self, 0x50, len ? (const void*)node[0] : nullptr);
        // the two flag tests: bit 0x800 (test ah,8) and bit 0x02 (test byte,2), each set about half of the time
        uint32_t flags = c.rng.u32();
        flags = c.rng.coin() ? (flags | 0x800u) : (flags & ~0x800u);
        flags = c.rng.coin() ? (flags | 0x02u) : (flags & ~0x02u);
        lab::put32(self, 0x30, flags);
        uint32_t indent;
        switch (c.rng.below(4)) {
            case 0: indent = c.rng.below(24); break;
            case 1: indent = 0xFFFFFFFCu - c.rng.below(4); break;                      // indent + 4 wraps to 0..3
            default: indent = c.rng.u32(); break;
        }
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, indent, unused); },
                  [&] { return h2::impl::ZWINGROUP_vf126(self, nullptr, indent, unused); });
    }
}
