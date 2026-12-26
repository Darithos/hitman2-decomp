// Differential test: FUN_005f2280 (0x005F2280) against the original code. No register input; plain RET. It calls the function-pointer GLOBAL [0x006CD174] three times at most (cdecl, one stack argument
// = the address of a global: 0x0069D3E4, 0x0069D3D4, 0x0069D3CC), stopping at the first call whose AL is non-zero. The global is set to a NAKED EAX pass-through mock that logs its argument and its
// entry EAX and sometimes returns that EAX untouched / only AL replaced (zero a third of the time) / random. EAX is (r & 0xFFFFFF00) | 1 on a hit and the last result (AL == 0) on a miss; the first call's
// entry EAX is the CALLER's, so the original is entered through lab::EaxThunk with a random EAX, the same value passed as `entryEax`. Full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f2280.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | ((x % 3 == 0) ? 0u : (x & 0xFFu)); }
        default: { const uint32_t x = lab::ret32(); return (x % 3 == 0) ? (x & 0xFFFFFF00u) : x; }
    }
}
uint32_t __cdecl H1(uint32_t id, uint32_t a, uint32_t eaxIn) {
    lab::rec(id, nullptr, a);
    lab::g_env.log.push_back(eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void MD174() { __asm { push dword ptr [esp + 4]
                                         push eax
                                         push 0x6CD174
                                         call H1
                                         add  esp, 12
                                         ret } }
} // namespace

LAB_TEST(0x005F2280, 58, FUN_005f2280) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005F2280);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t blk[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.global(0x006CD174, 4);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006CD174, (uint32_t)(uintptr_t)&MD174);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(blk); }, [&] { return h2::impl::FUN_005f2280(blk, k); });
    }
}
