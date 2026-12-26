// Differential test: FUN_005de030 (0x005DE030, tree/list destructor walk, __thiscall, one stack argument, RET 4) against the original code. All three callees are mocked at their call sites:
//   0x005DE030 (the recursion: __thiscall, one argument), 0x005D6260 (__thiscall, no argument), 0x005C93B0 (free(ptr, size): __stdcall, RET 8, ECX not read; returns a scripted FULL EAX).
// The nodes are scene blocks chained through [node+5] (next) with scripted [node+9] (child) values; the original is entered with a chosen EAX (lab::EaxThunk): the null-node path returns
// exactly that EAX, otherwise EAX is the result of the LAST 0x005C93B0 call. EAX is compared in full; every call (address, ECX, arguments) is in the log.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005de030.cpp"

namespace {
uint32_t __stdcall M5C93B0(uint32_t p, uint32_t size) {
    lab::rec(0x005C93B0, nullptr, p, size);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005DE030, 60, FUN_005de030) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x005DE030);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005DE030, (void*)&lab::MockU32<0x005DE030, uint32_t>::fn);
    cm.mock(0x005D6260, (void*)&lab::MockU32<0x005D6260>::fn);
    cm.mock(0x005C93B0, (void*)&M5C93B0);
    cm.sites({0x005DE046, 0x005DE051, 0x005DE05B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t nodes[4][0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        const int len = (int)c.rng.below(5);                       // 0 = null node, 1..4 nodes in the chain
        for (int k = 0; k < 4; ++k) {
            lab::put32(nodes[k], 5, (k + 1 < len) ? (uint32_t)(uintptr_t)nodes[k + 1] : 0u);                 // next
            lab::put32(nodes[k], 9, (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)nodes[c.rng.below(4)]);  // child (never dereferenced: the recursion is mocked)
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        void* node = len ? (void*)nodes[0] : nullptr;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, node); }, [&] { return h2::impl::FUN_005de030(self, k, node); });
    }
}
