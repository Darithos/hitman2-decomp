// Differential test: CSORTCAMERALINK_CSORTCAMERALINK (0x004C57A0, __thiscall, two stack arguments (owner, key), RET 8, returns this) against the original code. No calls. Blocks: the link
// (this), the owner (+0x72 head, +0x76 tail) and a tail node; the owner's tail is null (empty list) in half of the cases. EAX = this, compared in full with every written block.
#include "lab.h"
#include "../../src/engine/CSORTCAMERALINK_CSORTCAMERALINK.cpp"

LAB_TEST(0x004C57A0, 61, CSORTCAMERALINK_CSORTCAMERALINK) {
    typedef void*(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x004C57A0;
    alignas(16) uint8_t self[0x40], owner[0x100], tail[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(tail, sizeof tail);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, tail, sizeof tail);
        lab::put32(owner, 0x76, c.rng.below(2) == 0 ? 0u : (uint32_t)(uintptr_t)tail);
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, owner, key); }, [&] { return h2::impl::CSORTCAMERALINK_CSORTCAMERALINK(self, nullptr, owner, key); });
    }
}
