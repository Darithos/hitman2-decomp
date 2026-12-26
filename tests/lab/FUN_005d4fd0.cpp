// Differential test: FUN_005d4fd0 (0x005D4FD0, operator new / allocate) against the original code (__cdecl, one stack argument).
//  * The .rdata constant 0x006643CC (= 0x006A8C58) is real; the global 0x006A8C58 holds the allocator object pointer: a Scene::globalPtr fixture, switched between a mock object and NULL per case.
//  * Non-null: the object's vtable slot 1 is a NAKED mock with RET 4 (the original pushes ONE argument and its plain `ret` only works if the callee pops it). It logs ECX, its entry EAX
//    (= the size: the original's EAX at the call) and the argument, and like a real callee sometimes returns without writing EAX / writes only AL: the full EAX is compared.
//  * Null: the tail `jmp 0x005A0D7B` (_malloc, cdecl) is mocked at the jmp site 0x005D4FF4 by a __cdecl function that logs the (masked) size argument.
// LIMIT: the original also overwrites its own argument slot before the jump; the test cannot see the caller's stack slot (and a compiled caller does not reuse it).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d4fd0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(1, self, a);
    lab::g_env.log.push_back(eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M1() {                        // __thiscall(ecx, 1 stack argument), RET 4: H1(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl MMalloc(uint32_t n) { lab::rec(0x005A0D7B, nullptr, n); return lab::ret32(); }
} // namespace

LAB_TEST(0x005D4FD0, 41, FUN_005d4fd0) {
    typedef uint32_t(__cdecl * Fn)(uint32_t);
    const Fn original = (Fn)0x005D4FD0;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.sites({0x005D4FF4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(1, (void*)&M1);
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) ? (void*)alloc : nullptr, 0);
        uint32_t size = c.rng.u32();
        if (c.rng.below(4) == 0) size &= 0x1FFFFFFFu;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(size); }, [&] { return h2::impl::FUN_005d4fd0(size); });
    }
}
