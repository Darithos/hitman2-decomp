// Differential test: FUN_0053ea80 (0x0053EA80) against the original code (__thiscall, one stack arg, RET 4).
// Mocks: 0x0043BC30 (site 0x0053EA89): __fastcall, one argument, logs ECX and p, returns AL = 1 with random bits 8..31 (the real callee's single exit is
// `mov al,1 ; ret 4`: rule (bd), the mock never returns AL = 0, so the r == 0 path 0x0053EA92..0x0053EA94 is a coverage waiver);
// slot 6 of p's vtable: NAKED, 2 stack args, RET 8, logs ECX, the args and the entry EAX (the vtable pointer in the original); returns the entry EAX
// unchanged / only AL written / random.
// Size 46 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x0053EAAB (3 bytes); 0x0053EAAE/AF are nops, 0x0053EAB0 is the next
// function (`sub esp,0xC`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0053ea80.cpp"

namespace {
uint32_t __fastcall t53ea80_MB(void* self, void*, uint32_t p) {
    lab::rec(0x0043BC30u, self, p);
    return (lab::ret32() & 0xFFFFFF00u) | 1u;
}
uint32_t __cdecl t53ea80_H6(const uint32_t* a, uint32_t eaxIn, void* self) {
    lab::rec(6, self, a[0], a[1], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t53ea80_M6() {
    __asm {
        push ecx
        push eax
        lea  eax, [esp + 12]
        push eax
        call t53ea80_H6
        add  esp, 12
        ret  8
    }
}
}

LAB_TEST(0x0053EA80, 46, FUN_0053ea80) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0053EA80;
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&t53ea80_MB);
    cm.sites({0x0053EA89});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(6, (void*)&t53ea80_M6);
    alignas(16) uint8_t self[0x40], p[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::putp(p, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_0053ea80(self, nullptr, p); });
    }
}
