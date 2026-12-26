// Differential test: FUN_00405b10 (0x00405B10) against the original code. __thiscall, no stack argument, plain RET; EAX = (r & 0xFFFFFF00) | (r & b & 0xFF) compared in full.
// Direct callee 0x00404450 (thiscall, RET, site 0x00405B11) is a __fastcall mock logging ECX (= this), returning a random EAX (AL 0 / 1 / random).
// g_pSysInterface (0x006A8C64) points at a mock block whose vtable slot 86 (0x158) is a NAKED EAX pass-through (no stack argument, logs ECX and its entry EAX = the vtable pointer;
// returns that EAX unchanged / with AL replaced / random), so a missing EAX preload shows up.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00405b10.cpp"

namespace {
uint32_t __fastcall M5B10_4450(void* self, void*) {
    lab::rec(0x00404450, self);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return r & 0xFFFFFF00u;
        case 1: return (r & 0xFFFFFF00u) | 1u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H5B10_86(void* ecxv, uint32_t eaxIn) {
    lab::rec(86, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return (r & 0xFFFFFF00u) | 1u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M5B10_86() {             // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call H5B10_86
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00405B10, 26, FUN_00405b10) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00405B10;
    lab::CallMocks cm;
    cm.mock(0x00404450, (void*)&M5B10_4450);
    cm.sites({0x00405B11});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(86, (void*)&M5B10_86);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t sys[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C64, sys, sizeof sys);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sys, sizeof sys);
        lab::putp(sys, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00405b10(self, nullptr); });
    }
}
