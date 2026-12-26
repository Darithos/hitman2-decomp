// Differential test: FUN_0053ea50 (0x0053EA50) against the original code (__thiscall, one stack arg, RET 4).
// Mocks: 0x0043BBF0 (site 0x0053EA59): __fastcall, one argument, logs ECX and p, returns AL = 1 with random bits 8..31 (the real callee's single exit is
// `mov al,1 ; ret 4`: rule (bd), the mock never returns AL = 0, so the r == 0 path 0x0053EA62..0x0053EA64 is a coverage waiver);
// slot 4 of p's vtable: NAKED, 2 stack args, RET 8, logs ECX, the args and the entry EAX (the vtable pointer in the original); returns the entry EAX
// unchanged / only AL written / random.
// Size 46 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x0053EA7B (3 bytes); 0x0053EA7E/7F are nops, 0x0053EA80 is the next
// function.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0053ea50.cpp"

namespace {
uint32_t __fastcall t53ea50_MB(void* self, void*, uint32_t p) {
    lab::rec(0x0043BBF0u, self, p);
    return (lab::ret32() & 0xFFFFFF00u) | 1u;
}
uint32_t __cdecl t53ea50_H4(const uint32_t* a, uint32_t eaxIn, void* self) {
    lab::rec(4, self, a[0], a[1], eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void t53ea50_M4() {
    __asm {
        push ecx
        push eax
        lea  eax, [esp + 12]
        push eax
        call t53ea50_H4
        add  esp, 12
        ret  8
    }
}
}

LAB_TEST(0x0053EA50, 46, FUN_0053ea50) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0053EA50;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&t53ea50_MB);
    cm.sites({0x0053EA59});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&t53ea50_M4);
    alignas(16) uint8_t self[0x40], p[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::putp(p, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_0053ea50(self, nullptr, p); });
    }
}
