// Differential test: ZTreeGroup_vf182 (0x004574E0) against the original code. Lab v2: both direct calls are mocked:
//   0x005BDB40  __thiscall, 1 stack arg (RET 4), result in AL (junk in the upper EAX bits)      0x005BE0B0  __thiscall, 1 stack arg (RET 4), result in EAX
// Virtual slots: node.vf188 / node.vf189 (AL tests), this.vf182 (the recursive child visit). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf182.cpp"

LAB_TEST(0x004574E0, 143, ZTreeGroup_vf182) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004574E0;
    typedef uint32_t U;
    lab::MockVT vtNode, vtSelf;
    vtNode.set(188, (void*)&lab::MockBool<188>::fn);                   // AL = 0/1, junk above
    vtNode.set(189, (void*)&lab::MockBool<189>::fn);
    vtSelf.set(182, (void*)&lab::MockU32<182, U>::fn);                 // the child visit: result reaches EAX when it is the last call
    lab::CallMocks cm;
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, U>::fn);
    cm.mock(0x005BE0B0, (void*)&lab::MockU32<0x005BE0B0, U>::fn);
    cm.sites({0x0045750B, 0x00457564});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], obj[0x90], node[0x90], meta[0x40], child[4][0x80], other[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(node, sizeof node);
    sc.add(meta, sizeof meta);
    sc.add(child, sizeof child);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, meta, sizeof meta);
        lab::fill(c.rng, child, sizeof child);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(node, 0, vtNode.slot);
        // this+8: the group's own member -- `obj` itself about a third of the time (the equality branches), else another object
        lab::putp(self, 8, (c.rng.below(3) == 0) ? (void*)obj : (c.rng.coin() ? (void*)other : (void*)(uintptr_t)c.rng.u32()));
        // obj+0x54: the node object (null now and then -> flags 0x200002, which has no 0x100000 bit)
        lab::putp(obj, 0x54, (c.rng.below(6) == 0) ? nullptr : node);
        // node+0xC -> meta; the flags dword sits at the unaligned meta+0x23
        lab::putp(node, 0xC, meta);
        uint32_t flags = c.rng.u32();
        flags = c.rng.coin() ? (flags | 0x100000u) : (flags & ~0x100000u);
        lab::put32(meta, 0x23, flags);
        // child chain of the node: 0..3 children linked through +0x60, null terminated
        const int len = (int)c.rng.below(4);
        lab::putp(node, 0x50, len ? (void*)child[0] : nullptr);
        for (int k = 0; k < len; ++k) lab::putp(child[k], 0x60, (k + 1 < len) ? (void*)child[k + 1] : nullptr);
        // obj+0x3C: bit 10 (0x400) and bit 18 (0x40000) drive the trailing part
        uint32_t f3c = c.rng.u32();
        f3c = c.rng.coin() ? (f3c | 0x400u) : (f3c & ~0x400u);
        f3c = c.rng.coin() ? (f3c | 0x40000u) : (f3c & ~0x40000u);
        lab::put32(obj, 0x3C, f3c);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZTreeGroup_vf182(self, nullptr, obj); });
    }
}
