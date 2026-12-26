// Differential test: ZTreeGroup_vf184 (0x00457610) against the original code. Lab v2: the direct calls are mocked:
//   0x005BDA60  __thiscall on the dword at this+8, no stack args, returns the owner pointer (null now and then)
//   0x005BDB40  __thiscall, 1 stack arg (RET 4), result in AL (junk above)
//   0x00429240  __thiscall, no stack args, non-zero = "continue the walk" (0 for a null child, like the real one; random for the others)
// Virtual slots: node.vf189 (AL), owner.vf172 (takes the node), this.vf184 (the child visit). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf184.cpp"

namespace {
uint32_t __fastcall ZTreeGroup_vf184_WalkMock(void* self, void*) {      // the real 0x00429240 returns 0 for a null `this`
    lab::rec(0x00429240, self);
    const uint32_t r = lab::ret32();
    return (self == nullptr) ? 0u : ((r & 1) ? (r | 2) : 0u);
}
}

LAB_TEST(0x00457610, 148, ZTreeGroup_vf184) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00457610;
    typedef uint32_t U;
    lab::MockVT vtNode, vtSelf, vtOwner;
    vtNode.set(189, (void*)&lab::MockBool<189>::fn);
    vtSelf.set(184, (void*)&lab::MockU32<184, U>::fn);
    vtOwner.set(172, (void*)&lab::MockU32<172, U>::fn);
    lab::CallMocks cm;
    cm.mock(0x005BDA60, (void*)&lab::MockPtr<0x005BDA60>::fn);
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, U>::fn);
    cm.mock(0x00429240, (void*)&ZTreeGroup_vf184_WalkMock);
    cm.sites({0x00457637, 0x00457649, 0x0045767C, 0x00457695});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90], obj[0x90], node[0x90], meta[0x40], child[4][0x80], owner[2][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(node, sizeof node);
    sc.add(meta, sizeof meta);
    sc.add(child, sizeof child);
    sc.add(owner, sizeof owner);
    lab::g_retPtrs = {owner[0], owner[1], nullptr};                    // what the 0x005BDA60 mock returns
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, meta, sizeof meta);
        lab::fill(c.rng, child, sizeof child);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(node, 0, vtNode.slot);
        lab::putp(owner[0], 0, vtOwner.slot);
        lab::putp(owner[1], 0, vtOwner.slot);
        lab::putp(obj, 0x54, (c.rng.below(6) == 0) ? nullptr : node);  // null -> flags 0x200002 (no 0x100000 bit)
        lab::putp(node, 0xC, meta);
        uint32_t flags = c.rng.u32();
        flags = (c.rng.below(4) != 0) ? (flags | 0x100000u) : (flags & ~0x100000u);   // the flag set in most cases: the interesting part is behind it
        lab::put32(meta, 0x23, flags);                                 // unaligned dword
        const int len = (int)c.rng.below(4);                           // 0..3 children linked through +0x60, null terminated
        lab::putp(node, 0x50, len ? (void*)child[0] : nullptr);
        for (int k = 0; k < len; ++k) lab::putp(child[k], 0x60, (k + 1 < len) ? (void*)child[k + 1] : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZTreeGroup_vf184(self, nullptr, obj); });
    }
    lab::g_retPtrs.clear();
}
