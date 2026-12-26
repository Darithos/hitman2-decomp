// Differential test: FUN_00528d40 (0x00528D40, constructor of a derived control helper class, thiscall RET 4) against the original code. The base constructor 0x00528820 (__thiscall, one stack argument,
// real RET 4; call site 0x00528D47) is mocked by a NAKED mock that logs ECX and the argument and PRESERVES EDX like the real one (the original keeps `this` in EDX across the call: a plain
// C++ mock would clobber it). The mock writes nothing, so the post-state shows exactly this function's own stores: vtable 0x0065966C and the byte at +0x18 cleared. EAX = this, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00528d40.cpp"

namespace {
uint32_t __cdecl HBase(uint32_t id, void* self, uint32_t a) {
    lab::rec(id, self, a);
    return lab::ret32();
}
__declspec(naked) void MBase() {            // __thiscall, one stack argument, RET 4, EDX preserved
    __asm {
        push edx
        push dword ptr [esp + 8]
        push ecx
        push 0x00528820
        call HBase
        add  esp, 12
        pop  edx
        ret  4
    }
}
} // namespace

LAB_TEST(0x00528D40, 27, FUN_00528d40) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00528D40;
    lab::CallMocks cm;
    cm.mock(0x00528820, (void*)&MBase);
    cm.sites({0x00528D47});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t owner = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, owner); }, [&] { return h2::impl::FUN_00528d40(self, nullptr, owner); });
    }
}
