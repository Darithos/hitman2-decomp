// Differential test: FUN_004161f0 (0x004161F0, __cdecl no arguments). The allocator 0x004DFA10 (__cdecl, one arg, plain RET) is mocked: returns a 16-byte block or null. Globals 0x006A830C
// (written, declared 4 bytes) and 0x006A8C7C (a pointer to an object whose vtable slot 25 is a naked pass-through mock logging the entry EAX and the argument, sometimes returning
// EAX untouched / only AL written). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004161f0.cpp"

namespace {
uint32_t __cdecl M_alloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
uint32_t __cdecl H25(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(25, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M25() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H25
                                       add  esp, 12
                                       ret  4 } }
} // namespace

LAB_TEST(0x004161F0, 72, FUN_004161f0) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004161F0;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M_alloc);
    cm.sites({0x004161F2});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(25, (void*)&M25);
    alignas(16) uint8_t obj[0x40], blk[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.add(obj, sizeof obj);
    sc.global(0x006A830C, 4);
    sc.globalPtr(0x006A8C7C, obj, sizeof obj);
    lab::g_retPtrs = {blk, nullptr};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, blk, sizeof blk);
        lab::putp(obj, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        sc.globalPtr(0x006A8C7C, obj, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_004161f0(); });
    }
    lab::g_retPtrs.clear();
}
