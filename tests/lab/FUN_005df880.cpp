// Differential test: FUN_005df880 (0x005DF880, __stdcall(p), RET 4). strcmp 0x00619070 is mocked (__cdecl, 2 args; logs the two string pointers,
// returns 0 about half of the time). The null handler global 0x006A8C88 (declared) holds a NAKED mock that logs its entry EAX (= the handler
// pointer, callee-EAX shape) and returns random EAX; it is never 0 (the INT3 paths dereference 0 afterwards in the original: not driven).
// The argument / result arrays get counts 0, 1, 2, 3 (every bounds-check / handler path), indices 0..2; the operator name starts with '!' or not.
// EAX (the result slot address, or p after the handler) compared in full; all blocks compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005df880.cpp"

namespace {
uint32_t __cdecl UicDf8Strcmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : r;
}
uint32_t __cdecl UicDf8HandlerLog(uint32_t eaxIn) {
    lab::rec(0x006A8C88, nullptr, eaxIn);
    return lab::ret32();
}
__declspec(naked) void UicDf8Handler() {
    __asm {
        push eax
        call UicDf8HandlerLog
        add  esp, 4
        ret
    }
}
} // namespace

LAB_TEST(0x005DF880, 486, FUN_005df880) {
    typedef void*(__stdcall * Fn)(void*);
    const Fn original = reinterpret_cast<Fn>(0x005DF880);
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&UicDf8Strcmp);
    cm.sites({0x005DF8FD, 0x005DF967, 0x005DF9BB, 0x005DFA19});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    alignas(16) uint8_t p[0x20];
    alignas(16) uint8_t name[0x20];
    alignas(16) uint8_t args[0x10], res[0x10];
    alignas(16) uint8_t argData[0x40], resData[0x40];
    alignas(16) uint8_t argPP[8], resPP[8];
    alignas(16) uint8_t objs[4][0x10];
    lab::Scene sc;
    sc.add(p, sizeof p);
    sc.add(name, sizeof name);
    sc.add(args, sizeof args);
    sc.add(res, sizeof res);
    sc.add(argData, sizeof argData);
    sc.add(resData, sizeof resData);
    sc.add(argPP, sizeof argPP);
    sc.add(resPP, sizeof resPP);
    sc.add(objs, sizeof objs);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, name, sizeof name);
        lab::fill(c.rng, args, sizeof args);
        lab::fill(c.rng, res, sizeof res);
        lab::fill(c.rng, objs, sizeof objs);
        lab::fill(c.rng, argData, sizeof argData);
        lab::fill(c.rng, resData, sizeof resData);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&UicDf8Handler);
        name[0] = c.rng.below(2) ? '!' : (uint8_t)(c.rng.below(2) ? '=' : name[0]);
        lab::putp(p, 0, name);
        lab::putp(p, 4, args);
        lab::putp(p, 8, res);
        lab::putp(args, 0, argPP);
        lab::putp(res, 0, resPP);
        lab::putp(argPP, 0, argData);
        lab::putp(resPP, 0, resData);
        const uint32_t ai = c.rng.below(3), ri = c.rng.below(3);
        lab::put32(args, 4, ai);
        lab::put32(res, 4, ri);
        lab::put32(args, 8, c.rng.below(8) == 0 ? (c.rng.below(2) ? 0xFFFFFFFFu : 0x80000000u) : c.rng.below(4));
        lab::put32(res, 8, c.rng.below(6) == 0 ? 0u : (c.rng.below(4) == 0 ? 0x80000001u : 1 + c.rng.below(3)));
        for (int k = 0; k < 4; ++k) lab::putp(argData, 8 * k, objs[c.rng.below(4)]);
        for (int k = 0; k < 4; ++k) lab::putp(objs[k], 0xC, name + c.rng.below(8));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_005df880(nullptr, nullptr, p); });
    }
}
