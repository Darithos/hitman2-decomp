// Differential test: FUN_005f9650 (0x005F9650, free a whole chain of the handle pool) against the original code (__thiscall, one stack argument, RET 4). The release callee 0x005F95F0
// (__thiscall, one stack argument, RET 4, EAX = its argument) is a NAKED mock that keeps ECX (the real one does; the original keeps using ECX) and returns a scripted value. The test builds
// chains of 0..5 entries in the pool (links stored in the second dword of each entry, terminated by 0x80000000) so the loop runs 0..5 times; the pool is NOT modified by the mock.
// The empty-chain path (first == 0x80000000) never writes EAX: the original is entered through lab::EaxThunk with a random EAX that is also passed as `entryEax`.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f9650.cpp"

namespace {
uint32_t __cdecl H95F0(void* self, uint32_t idx) { lab::rec(0x005F95F0, self, idx); return lab::ret32(); }
__declspec(naked) void M95F0() {                // __thiscall, one stack argument, RET 4; ECX preserved
    __asm {
        push ecx
        push dword ptr [esp + 8]
        push ecx
        call H95F0
        add  esp, 8
        pop  ecx
        ret  4
    }
}
} // namespace

LAB_TEST(0x005F9650, 40, FUN_005f9650) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005F9650);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005F95F0, (void*)&M95F0);
    cm.sites({0x005F9667});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t pool[0x400];
    lab::Scene sc;
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, pool, sizeof pool);
        const uint32_t len = c.rng.below(6);
        uint32_t nodes[5];
        for (uint32_t n = 0; n < len;) {                                    // distinct indices 0..0x3E
            const uint32_t v = c.rng.below(0x3F);
            bool dup = false;
            for (uint32_t m = 0; m < n; ++m) dup |= (nodes[m] == v);
            if (!dup) nodes[n++] = v;
        }
        uint32_t first = 0x80000000u;
        if (len) {
            first = nodes[0];
            for (uint32_t n = 0; n < len; ++n) lab::put32(pool, nodes[n] * 8 + 0xC, n + 1 < len ? nodes[n + 1] : 0x80000000u);
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pool, first); }, [&] { return h2::impl::FUN_005f9650(pool, k, first); });
    }
}
