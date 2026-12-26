// Differential test: ZInputActions_GetInputNode (0x00409190, one stack argument, RET 4, ECX never read) over the static table at 0x006820C0 (declared as one 0x80-byte global region and rebuilt in
// every iteration: 1..4 groups of 16 bytes {base index, ?, item pointer at +8, ?}, each group's item pointer pointing at a block of 12-byte records {name pointer, ?, ?} ended by a zero name;
// the group list ends at a group whose pointer (+8) is 0; the first group's pointer is 0 in an eighth of the cases, a group's first name is 0 in an eighth). The compare 0x00619070
// (__cdecl, 2 args, plain RET) is mocked: it logs both arguments and returns 0 about one time in five. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZInputActions_GetInputNode.cpp"

namespace {
uint32_t __cdecl TGN_M9070(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t r = lab::ret32();
    return (r % 5 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x00409190, 108, ZInputActions_GetInputNode) {
    typedef uint32_t(__stdcall * Fn)(const char*);
    const Fn original = (Fn)0x00409190;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&TGN_M9070);
    cm.sites({0x004091BA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t items[5][12 * 5 + 12];
    lab::Scene sc;
    sc.global(0x006820C0, 0x80);
    for (int k = 0; k < 5; ++k) sc.add(items[k], sizeof items[k]);
    for (int i = 0; i < 6000; ++i) {
        sc.randomizeGlobals(c.rng);
        const int ng = 1 + (int)c.rng.below(4);
        for (int k = 0; k < 8; ++k) sc.setG<uint32_t>(0x006820C8 + 0x10 * k, 0);
        for (int k = 0; k < ng; ++k) {
            lab::fill(c.rng, items[k], sizeof items[k]);
            const int ni = (int)c.rng.below(5);                       // records with a non-zero name
            for (int j = 0; j < 5; ++j) lab::put32(items[k], 12 * j, j < ni ? (c.rng.u32() | 1u) : 0u);
            if (ni == 0 && c.rng.below(2)) lab::put32(items[k], 0, 0);
            sc.setG<uint32_t>(0x006820C8 + 0x10 * k, (uint32_t)(uintptr_t)items[k]);
        }
        if (c.rng.below(8) == 0) sc.setG<uint32_t>(0x006820C8, 0);
        const char* name = (const char*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(name); }, [&] { return h2::impl::ZInputActions_GetInputNode(nullptr, nullptr, name); });
    }
}
