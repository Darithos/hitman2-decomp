// Differential test: FUN_0040e220 (0x0040E220, __thiscall, one stack argument, RET 4, entryEax on the null path). Same shape as FUN_0040e1b0 but the member's vf10 (slot 10, no stack argument).
// this+4 holds an enumerator with a mock vtable (slot 18 fills the 12-byte buffer, slot 21 logs a buffer checksum and returns an entry block or null); each entry block's dword 0 points at a
// member whose dword at +0xD is a pointer. The compare 0x00619070 (__cdecl, 2 args, plain RET) is mocked: it logs both arguments and returns 0 about a third of the time. this+4 is null in a
// quarter of the cases. The original is entered through lab::EaxThunk; full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0040e220.cpp"

namespace {
uint32_t __fastcall T220_En18(void* self, void*, void* buf) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) lab::put32(buf, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall T220_En21(void* self, void*, void* buf) {
    uint32_t h = 0;
    for (int k = 0; k < 3; ++k) h = (h * 31u) ^ lab::get32(buf, 4 * k);
    lab::rec(21, self, h);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __fastcall T220_My10(void* self, void*) {
    lab::rec(10, self);
    return lab::ret32();
}
uint32_t __cdecl T220_M9070(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x0040E220, 100, FUN_0040e220) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    lab::EaxThunk th(0x0040E220);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&T220_M9070);
    cm.sites({0x0040E257});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtEn, vtMy;
    vtEn.set(18, (void*)&T220_En18);
    vtEn.set(21, (void*)&T220_En21);
    vtMy.set(10, (void*)&T220_My10);
    alignas(16) uint8_t self[0x40], en[0x40], x[3][0x20], my[3][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(en, sizeof en);
    for (int k = 0; k < 3; ++k) { sc.add(x[k], sizeof x[k]); sc.add(my[k], sizeof my[k]); }
    lab::g_retPtrs = {x[0], x[1], x[2], nullptr, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, en, sizeof en);
        lab::putp(en, 0, vtEn.slot);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, x[k], sizeof x[k]);
            lab::fill(c.rng, my[k], sizeof my[k]);
            lab::putp(my[k], 0, vtMy.slot);
            lab::putp(x[k], 0, my[k]);
        }
        lab::putp(self, 4, c.rng.below(4) == 0 ? nullptr : (void*)en);
        const uint32_t k = c.rng.u32();
        th.set(k);
        const char* a = (const char*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0040e220(self, k, a); });
    }
    lab::g_retPtrs.clear();
}
