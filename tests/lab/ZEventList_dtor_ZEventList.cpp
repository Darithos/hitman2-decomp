// Differential test: ZEventList_dtor_ZEventList (0x00425190) against the original code. The free helper 0x004029D0 (__cdecl, one stack argument) is mocked at both call sites by a NAKED mock that,
// like the real helper may, sometimes returns its ENTRY EAX unchanged (the CRT-free path never writes EAX): the full EAX of the destructor is compared, so the original's EAX at each call
// (the first pointer, then the first call's result) has to be reproduced. The first mock call sometimes rewrites [this+8] (the second pointer is RE-READ after the first call). The vtable
// store at +0 and the whole object are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEventList_dtor_ZEventList.cpp"

namespace {
uint8_t* g_self = nullptr;
int g_calls = 0;
uint32_t __cdecl H4029D0(uint32_t arg, uint32_t eaxIn) {
    lab::rec(0x004029D0, nullptr, arg);
    const uint32_t r = lab::ret32();
    if (g_calls++ == 0 && g_self && (r & 4)) lab::put32(g_self, 8, lab::ret32());        // the second field changes between the two calls
    if (r & 1) return eaxIn;                                   // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M4029D0() {                             // __cdecl, 1 stack arg: H4029D0(arg, eax)
    __asm {
        push eax
        push dword ptr [esp + 8]
        call H4029D0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00425190, 32, ZEventList_dtor_ZEventList) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00425190;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x0042519D, 0x004251A6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    g_self = self;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        g_calls = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { g_calls = 0; return original(self); }, [&] { g_calls = 0; return h2::impl::ZEventList_dtor_ZEventList(self, nullptr); });
    }
    g_self = nullptr;
}
