// Differential test: FUN_005e85c0 (0x005E85C0, __thiscall, one argument, RET 4) against the original code.
//  * 0x005E8620 (__thiscall RET 4, writes EAX first thing) is mocked: logs ECX and the argument, returns a random full EAX, which must be the function's EAX.
//  * [this] is decremented after the call; when it reaches 0 the lone-`ret` function 0x00404C80 runs (callee-EAX rule: it NEVER writes EAX): its mock is a NAKED EAX-PRESERVING stand-in
//    (logs ECX, returns with EAX / ECX / EDX untouched), so a version that returned the mock's/compiler's EAX instead of 0x005E8620's would fail.
// The counter is driven through 1 (-> 0), 0 (wraps to 0xFFFFFFFF) and random values.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e85c0.cpp"

namespace {
void __cdecl M404_H(void* self) { lab::rec(0x00404C80, self); }
__declspec(naked) void M404() {                     // __thiscall, no argument; like the lone `ret` it leaves EAX, ECX and EDX alone
    __asm {
        push eax
        push ecx
        push edx
        push ecx
        call M404_H
        add  esp, 4
        pop  edx
        pop  ecx
        pop  eax
        ret
    }
}
} // namespace

LAB_TEST(0x005E85C0, 28, FUN_005e85c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005E85C0;
    lab::CallMocks cm;
    cm.mock(0x005E8620, (void*)&lab::MockU32<0x005E8620, uint32_t>::fn);
    cm.mock(0x00404C80, (void*)&M404);
    cm.sites({0x005E85C8, 0x005E85D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0, 1u); break;
            case 1: lab::put32(self, 0, 0u); break;
            case 2: lab::put32(self, 0, 2u); break;
            default: break;
        }
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005e85c0(self, nullptr, a); });
    }
}
