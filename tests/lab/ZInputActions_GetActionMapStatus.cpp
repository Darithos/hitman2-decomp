// Differential test: ZInputActions_GetActionMapStatus (0x00407C80) against the original code. Slot 22 of `this` is mocked (__thiscall, RET 4, a scripted pointer or null; the original
// only adds 4 to it) and the direct call 0x00409B10 (IsActive, thiscall RET 0, at 0x00407C96) is a naked EAX pass-through mock; the FULL EAX is compared (0, or the IsActive result).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZInputActions_GetActionMapStatus.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self);
    return Leak(eaxIn);
}
__declspec(naked) void MIsActive() {            // __thiscall, no stack argument, RET 0
    __asm {
        push edx
        push eax
        push ecx
        push 0x00409B10
        call H0
        add  esp, 12
        pop  edx
        ret
    }
}
uint32_t __fastcall MLookup(void* self, void*, const void* name) {       // slot 22: the result is a scripted map pointer (never dereferenced) or 0
    lab::rec(22, self, name);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : (r | 4u);
}
} // namespace

LAB_TEST(0x00407C80, 30, ZInputActions_GetActionMapStatus) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x00407C80;
    lab::MockVT vt;
    vt.set(22, (void*)&MLookup);
    lab::CallMocks cm;
    cm.mock(0x00409B10, (void*)&MIsActive);
    cm.sites({0x00407C96});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const void* name = (const void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZInputActions_GetActionMapStatus(self, nullptr, name); });
    }
}
