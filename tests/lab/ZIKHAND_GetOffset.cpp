// Differential test: ZIKHAND_GetOffset (0x00480110) against the original code. __thiscall, two stack arguments (out vector, object whose +4 holds a name pointer), RET 8. The direct callee
// 0x00619070 (__strcmpi, __cdecl, two pointer arguments, plain RET; mocked at 0x00480143 and 0x00480161 with a result that is 0 about a third of the time) is driven on every path: the type
// field this+0x56 is 0x11 or not, the name pointer null or not (both the first read and the RE-READ before the second call), first call 0 / non-0, second call 0 / non-0. EAX is compared in full
// (the last call's result, or the [this+0x62] load on the early path).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKHAND_GetOffset.cpp"

namespace {
uint32_t __cdecl MStrcmpi(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : r;
}
}

LAB_TEST(0x00480110, 118, ZIKHAND_GetOffset) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00480110;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&MStrcmpi);
    cm.sites({0x00480143, 0x00480161});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t out[0x20];
    alignas(16) uint8_t obj[0x20];
    alignas(16) uint8_t name[16] = "abc";
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::fill(c.rng, obj, sizeof obj);
        lab::put32(self, 0x56, c.rng.below(4) == 0 ? c.rng.u32() : 0x11u);
        lab::put32(obj, 4, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)name);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out, obj); },
                  [&] { return h2::impl::ZIKHAND_GetOffset(self, nullptr, out, obj); });
    }
}
