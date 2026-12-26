// Differential test: FUN_005b95c0 (0x005B95C0), block allocator ctor. Mocks: 0x005CCA20 (tree ctor, __thiscall, plain RET; logs ECX and stores a
// mock vtable at [ECX]); the vtable 0x0065F5E4 that the function itself stores at this+0x1CC is patched in the lab image for the test (slot 0
// insert RET 4, slot 2 find RET 8) and restored afterwards; the second tree (this+0x1EA) uses the mock vtable (slot 0 insert RET 4).
// find returns null or a test node (node->0x11 null or another node); on a scripted share of calls it also sets the free-node count this+0x1C4
// (1..3) with free-node pointers at this+0x34 (what the real find never does: it drives the original's free-list path). size = -1 (no buffer),
// and 0x30..0x8F with a buffer. The loops of 0x400 / 0x300 iterations make each case long under single-stepping (about 9,000 original steps): REDUCED tracing because of the 180 s
// host watchdog: only the first 300 cases are single-stepped (coverage, register check), the other 2,700 of the 3,000 run untraced (c.traced is
// set to its limit after case 300); every case compares EAX, the call log and the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b95c0.cpp"

namespace {
alignas(16) uint8_t g_uicB95Self[0xA140];
alignas(16) uint8_t g_uicB95Buf[0xA0];
alignas(16) uint8_t g_uicB95Node[3][0x20];
alignas(16) uint8_t g_uicB95Next[0x20];
lab::MockVT g_uicB95Vt;

uint32_t __fastcall UicB95Ctor(void* self, void*) {
    lab::rec(0x005CCA20, self);
    lab::putp(self, 0, g_uicB95Vt.slot);
    return lab::ret32();
}
uint32_t __fastcall UicB95Insert(void* self, void*, uint32_t node) {
    lab::rec(0x65F50000u, self, node);
    return lab::ret32();
}
uint32_t __fastcall UicB95Find(void* self, void*, uint32_t key, uint32_t b) {
    lab::rec(0x65F50002u, self, key, b);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) {                                              // side effect: free nodes available
        uint8_t* base = static_cast<uint8_t*>(self) - 0x1CC;
        const uint32_t n = 1 + (r >> 4) % 3;
        lab::put32(base, 0x1C4, n);
        for (uint32_t i = 0; i < n; ++i) lab::putp(base, 0x34 + 4 * i, g_uicB95Node[(r >> (8 + i)) % 3]);
    }
    if (r & 4) return 0;
    return (uint32_t)(uintptr_t)g_uicB95Node[(r >> 12) % 3];
}

struct UicB95VtPatch {
    uint32_t* p;
    uint32_t old;
    UicB95VtPatch(uint32_t addr, void* fn) : p(reinterpret_cast<uint32_t*>(addr)) {
        DWORD o;
        VirtualProtect(p, 4, PAGE_READWRITE, &o);
        old = *p;
        *p = (uint32_t)(uintptr_t)fn;
    }
    ~UicB95VtPatch() { *p = old; }
};
} // namespace

LAB_TEST(0x005B95C0, 482, FUN_005b95c0) {
    typedef void*(__thiscall * Fn)(void*, uint8_t*, uint32_t, uint32_t);
    const Fn original = reinterpret_cast<Fn>(0x005B95C0);
    lab::CallMocks cm;
    cm.mock(0x005CCA20, (void*)&UicB95Ctor);
    cm.sites({0x005B95CE, 0x005B95DF});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    g_uicB95Vt.set(0, (void*)&UicB95Insert);
    UicB95VtPatch p0(0x0065F5E4, (void*)&UicB95Insert);
    UicB95VtPatch p2(0x0065F5EC, (void*)&UicB95Find);
    uint8_t* const self = g_uicB95Self;
    lab::Scene sc;
    sc.add(self, sizeof g_uicB95Self);
    sc.add(g_uicB95Buf, sizeof g_uicB95Buf);
    sc.add(g_uicB95Node, sizeof g_uicB95Node);
    sc.add(g_uicB95Next, sizeof g_uicB95Next);
    for (int i = 0; i < 3000; ++i) {
        if (i == 300 && c.traced < 3000) c.traced = 3000;           // reduced tracing (see the header)
        lab::fill(c.rng, self, sizeof g_uicB95Self);
        lab::fill(c.rng, g_uicB95Buf, sizeof g_uicB95Buf);
        lab::fill(c.rng, g_uicB95Node, sizeof g_uicB95Node);
        lab::fill(c.rng, g_uicB95Next, sizeof g_uicB95Next);
        for (int k = 0; k < 3; ++k) {
            if (c.rng.below(2)) lab::put32(g_uicB95Node[k], 0x11, 0);
            else lab::putp(g_uicB95Node[k], 0x11, g_uicB95Next);
        }
        const uint32_t size = c.rng.below(8) == 0 ? 0xFFFFFFFFu : 0x30 + c.rng.below(0x60);
        const uint32_t a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, g_uicB95Buf, size, a3); },
                  [&] { return h2::impl::FUN_005b95c0(self, nullptr, g_uicB95Buf, size, a3); });
    }
}
