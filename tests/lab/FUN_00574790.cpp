// Differential test: FUN_00574790 (0x00574790), __thiscall(src), RET 4: copy-constructs a vector of dwords {+0 begin, +4 end, +8 cap} from `src`. The allocator 0x005C9380 (called with ECX = this,
// one stack argument = the byte count, RET 4) is mocked at 0x005C9380 to return a block (or 0 when n == 1: the copy loop then skips the store; with n > 1 the original would store through address 4). The source may alias `this`
// (the original reads src->begin/end before it clears this and again after the allocation). EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00574790.cpp"

namespace {
void* g_blk = nullptr;
uint32_t __fastcall P_Alloc(void* self, void*, uint32_t bytes) {
    lab::rec(0x005C9380, self, bytes);
    return (bytes == 4 && lab::ret32() % 2 == 0) ? 0u : (uint32_t)(uintptr_t)g_blk;      // a null block with n > 1 makes the ORIGINAL store through address 4 (crash): driven for n == 1 only
}
} // namespace

LAB_TEST(0x00574790, 111, FUN_00574790) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00574790;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&P_Alloc);
    cm.sites({0x005747C9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dst[0x10];
    alignas(16) uint8_t srcv[0x10];
    alignas(16) uint32_t data[0x10];
    alignas(16) uint32_t blk[0x10];
    lab::Scene sc;
    sc.add(dst, sizeof dst); sc.add(srcv, sizeof srcv); sc.add(data, sizeof data); sc.add(blk, sizeof blk);
    g_blk = blk;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, dst, sizeof dst); lab::fill(c.rng, srcv, sizeof srcv);
        lab::fill(c.rng, data, sizeof data); lab::fill(c.rng, blk, sizeof blk);
        const unsigned n = c.rng.below(9);
        lab::putp(srcv, 0, data);
        lab::putp(srcv, 4, data + n);
        void* const self = (c.rng.below(6) == 0) ? (void*)srcv : (void*)dst;      // this == src aliasing
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, srcv); }, [&] { return h2::impl::FUN_00574790(self, nullptr, srcv); });
    }
}
