// Differential test: ZBloodSpray_vf006 (0x0044AD50) against the original code. Lab v2: the direct call 0x0043BC30 is mocked; vtable slot 82 is a vtable mock.
//   The mock of 0x0043BC30 returns AL = 0 about half of the time WITH random upper EAX bits (the real callee never does: it ends in `mov al,1`), so the
//   "return the callee's EAX unchanged" path and the "(vf82 result & ~0xFF) | 1" path are both compared on all 32 bits.
//   The slot-82 mock is a NAKED EAX pass-through like the real targets (one class has a bare `ret` there, 0x00404C80): about a quarter of the calls return WITHOUT writing
//   EAX (the caller's EAX comes back), a quarter write only AL, a quarter only AX, the rest a full scripted EAX. The EAX the caller had at the call (= the result of
//   0x0043BC30 in the original) is logged and decides the result of the pass-through cases, so a wrong preload shows up in the log AND in the full-EAX compare.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBloodSpray_vf006.cpp"

namespace {
uint32_t __fastcall ZBloodSpray_vf006_Load(void* self, void*, uint32_t stream) {   // __thiscall, 1 stack arg (RET 4)
    lab::rec(0x0043BC30, self, stream);
    const uint32_t r = lab::ret32();
    uint32_t low = 0;                                                                  // AL == 0 half of the time, random upper bits always
    if (!(r & 0x100u)) { low = (r >> 16) & 0xFFu; if (low == 0) low = 0x40u; }         // else any non-zero AL (even values, 0x80, ...)
    return (r & 0xFFFFFF00u) | low;
}
uint32_t __cdecl H82(void* self, uint32_t eaxIn) {
    lab::rec(82, self, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0:  return eaxIn;                                                         // bare ret: EAX untouched
        case 1:  return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                // AL only
        case 2:  return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);              // AX only
        default: return lab::ret32();                                                  // full EAX
    }
}
__declspec(naked) void M82() {          // __thiscall, no stack arguments (RET 0): calls H82(ecx, eax) and returns its result in EAX
    __asm {
        push eax
        push ecx
        call H82
        add  esp, 8
        ret
    }
}
}

LAB_TEST(0x0044AD50, 37, ZBloodSpray_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                // RET 4
    const Fn original = (Fn)0x0044AD50;
    lab::MockVT vt;
    vt.set(82, (void*)&M82);                                           // call [vtable+0x148], no stack args; EAX pass-through / partial / full
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&ZBloodSpray_vf006_Load);
    cm.sites({0x0044AD58});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x40];                                 // two different `this` objects
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::putp(self[0], 0, vt.slot);
        lab::putp(self[1], 0, vt.slot);
        void* const obj = self[c.rng.u32() & 1];
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, stream); },
                  [&] { return h2::impl::ZBloodSpray_vf006(obj, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
