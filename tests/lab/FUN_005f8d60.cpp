// Differential test: FUN_005f8d60 (0x005F8D60, destructor body) against the original code (__thiscall, no argument, plain RET). [this+0] is null or a mock object whose vtable slot 0 (scalar
// deleting destructor, one stack argument: RET 4) is mocked; [this+4] and [this+8] are null or pointers passed to the mocked operator_delete 0x005F4400 (__cdecl, one argument; two call
// sites). The delete mock sometimes REWRITES [this+8] (the original re-reads it after the first delete) and returns a random full EAX, so the returned EAX (0, the first or the second free's
// result) and the re-read are both checked. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f8d60.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __cdecl H(void* p) {
    lab::rec(0x005F4400, nullptr, p);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_self, 8, (r & 2) ? lab::ret32() : 0u);   // sometimes null, sometimes a new pointer
    return lab::ret32();
}
__declspec(naked) void MDelete() {                // __cdecl, one argument, plain RET
    __asm {
        push dword ptr [esp + 4]
        call H
        add  esp, 4
        ret
    }
}
} // namespace

LAB_TEST(0x005F8D60, 49, FUN_005f8d60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F8D60;
    lab::CallMocks cm;
    cm.mock(0x005F4400, (void*)&MDelete);
    cm.sites({0x005F8D77, 0x005F8D87});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0, c.rng.below(3) == 0 ? nullptr : obj);
        if (c.rng.below(3) == 0) lab::put32(self, 4, 0);
        if (c.rng.below(3) == 0) lab::put32(self, 8, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f8d60(self, nullptr); });
    }
}
