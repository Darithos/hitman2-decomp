// Differential test: FUN_005f97d0 (0x005F97D0, constructor of the second sound class) against the original code (__thiscall, no argument, plain RET; EAX = this in full). The base constructor
// body 0x005F9780 (__thiscall, no stack argument, plain RET) is a NAKED mock that keeps ECX (the real one does; the original keeps using ECX after the call) and logs it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f97d0.cpp"

namespace {
uint32_t __cdecl H9780(void* self) { lab::rec(0x005F9780, self); return lab::ret32(); }
__declspec(naked) void M9780() {                // __thiscall, no stack argument, plain RET; ECX preserved
    __asm {
        push ecx
        push ecx
        call H9780
        add  esp, 4
        pop  ecx
        ret
    }
}
} // namespace

LAB_TEST(0x005F97D0, 21, FUN_005f97d0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F97D0;
    lab::CallMocks cm;
    cm.mock(0x005F9780, (void*)&M9780);
    cm.sites({0x005F97D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f97d0(self, nullptr); });
    }
}
