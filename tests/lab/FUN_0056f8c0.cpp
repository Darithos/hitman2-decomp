// Differential test: FUN_0056f8c0 (0x0056F8C0, __stdcall(unused), RET 4) against the original: `r = 0x0056D040() ; 0x00508650(ecx = r) ; return r`.
// Direct callees mocked at both call sites: 0x0056D040 (__cdecl, no argument, plain RET; it provably ignores ECX, see the source header) returns a scripted full
// EAX (0 on some cases); 0x00508650 (__thiscall, no argument, plain RET) is a NAKED mock that, like the real `inc [ecx+0x245] ; ret`, never changes EAX: it logs
// its ECX (= r) and returns with EAX untouched, so the original's EAX after it is r. ECX on entry is random (unread). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0056f8c0.cpp"

namespace {
uint32_t __cdecl F56f8c0_M56d040() {
    lab::rec(0x0056D040u, nullptr);
    const uint32_t k = lab::ret32();
    return (k % 5 == 0) ? 0u : lab::ret32();
}
void __cdecl F56f8c0_H508650(void* ecx) { lab::rec(0x00508650u, ecx); }
__declspec(naked) void F56f8c0_M508650() {
    __asm {
        push eax
        push ecx
        call F56f8c0_H508650
        add  esp, 4
        pop  eax
        ret
    }
}
} // namespace

LAB_TEST(0x0056F8C0, 15, FUN_0056f8c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);   // ECX unread: the thiscall typedef passes a random ECX and the argument on the stack
    const Fn original = (Fn)0x0056F8C0;
    lab::CallMocks cm;
    cm.mock(0x0056D040, (void*)&F56f8c0_M56d040);
    cm.mock(0x00508650, (void*)&F56f8c0_M508650);
    cm.sites({0x0056F8C0, 0x0056F8C7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        void* ecx = (void*)(uintptr_t)c.rng.u32();
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, a); }, [&] { return h2::impl::FUN_0056f8c0(ecx, nullptr, a); });
    }
}
