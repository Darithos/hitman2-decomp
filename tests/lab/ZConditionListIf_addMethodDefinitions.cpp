// Differential test: ZConditionListIf_addMethodDefinitions (0x00586FC0) against the original code. registerCallMethod 0x00586F80
// (__thiscall, RET 4, one stack argument) is mocked at all 18 sites: it logs ECX and the method address, returns a scripted full
// EAX and sometimes clears the context's status byte (ctx->0x0C), so every early exit is reached. The original is entered with
// a chosen EAX (lab::EaxThunk) and the same value is passed as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZConditionListIf_addMethodDefinitions.cpp"

namespace {
uint8_t* g_cliCtx = nullptr;
uint32_t g_cliStop = 0;     // the call number after which the mock clears ctx->0x0C (0 = never)
uint32_t g_cliN = 0;
uint32_t __fastcall MCli586F80(void* self, void*, uint32_t m) {
    lab::rec(0x00586F80, self, m);
    if (++g_cliN == g_cliStop && g_cliCtx) g_cliCtx[0x0C] = 0;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00586FC0, 397, ZConditionListIf_addMethodDefinitions) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x00586FC0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00586F80, (void*)&MCli586F80);
    cm.sites({0x00586FD8, 0x00586FEF, 0x00587006, 0x0058701D, 0x00587034, 0x0058704B, 0x00587062, 0x00587079, 0x00587090,
              0x005870A7, 0x005870BE, 0x005870D1, 0x005870E4, 0x005870F7, 0x0058710A, 0x0058711D, 0x00587130, 0x00587143});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t ctx[0x20];
    g_cliCtx = ctx;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ctx, sizeof ctx);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ctx, sizeof ctx);
        const uint32_t r = c.rng.below(24);
        if (r == 0) ctx[0x0C] = 0;                 // stop before the first call
        else if (ctx[0x0C] == 0) ctx[0x0C] = 1;
        const uint32_t stop = (r <= 18) ? r : 0;   // 1..18: cleared by that call; else never
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_cliN = 0; g_cliStop = stop; return original(self, ctx); },
                  [&] { g_cliN = 0; g_cliStop = stop; return h2::impl::ZConditionListIf_addMethodDefinitions(self, k, ctx); });
    }
}
