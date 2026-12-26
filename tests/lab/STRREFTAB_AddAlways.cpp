// Differential test: STRREFTAB_AddAlways (0x005AFD90, __thiscall(str), RET 4) against the original code. The allocator pointer global 0x006A8C58 (the pointee of the .rdata cell 0x006643CC)
// is a mock object whose vtable slot 1 (4) is a NAKED pass-through allocation method (one argument = size; its entry EAX = size is logged: the callee-EAX preload; it returns a pointer into
// one of three pool blocks that the copy then writes to) - or the global is NULL and the CRT malloc wrapper 0x005A0D7B (cdecl, one argument, mocked at 0x005AFDC3) is used. 0x005ADEC0 (the
// table's append, __thiscall, one argument, RET 4; mocked at 0x005AFDDE) returns a random EAX: it is the function's result. Strings 0..11 bytes; pool blocks are scene-compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/STRREFTAB_AddAlways.cpp"

namespace {
alignas(16) uint8_t g_pool[3][0x20];
uint32_t __cdecl MH1(uint32_t eaxIn, void* ecxIn, uint32_t n) {
    lab::rec(1, ecxIn, n, eaxIn);
    return (uint32_t)(uintptr_t)g_pool[lab::ret32() % 3];
}
__declspec(naked) void MockAlloc1() { __asm { push dword ptr [esp + 4]
                                              push ecx
                                              push eax
                                              call MH1
                                              add  esp, 12
                                              ret  4 } }
void* __cdecl MMalloc(uint32_t n) {
    lab::rec(0x005A0D7B, nullptr, n);
    return g_pool[lab::ret32() % 3];
}
}

LAB_TEST(0x005AFD90, 90, STRREFTAB_AddAlways) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005AFD90;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.mock(0x005ADEC0, (void*)&lab::MockU32<0x005ADEC0, uint32_t>::fn);
    cm.sites({0x005AFDC3, 0x005AFDDE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t alloc[0x20];
    alignas(16) char str[0x20];
    lab::MockVT vt;
    vt.set(1, (void*)&MockAlloc1);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(str, sizeof str);
    for (auto& p : g_pool) sc.add(p, sizeof p);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        for (auto& p : g_pool) lab::fill(c.rng, p, sizeof p);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
        lab::fill(c.rng, str, sizeof str);
        const uint32_t len = c.rng.below(12);
        for (uint32_t k = 0; k < len; ++k) str[k] = (char)(1 + c.rng.below(255));
        str[len] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, str); }, [&] { return h2::impl::STRREFTAB_AddAlways(self, nullptr, str); });
    }
}
