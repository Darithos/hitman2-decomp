// Differential test: ZSHOTOBJ_vf133 (0x00486560) against the original code. The lookup 0x00424330 (thiscall, one stack arg, site 0x00486570) returns one of three mock objects or null.
// All mock objects share one vtable whose slots 177 (no stack arg, RET 0), 200 (one stack arg, RET 4) and 197 (the TAIL target, no stack arg, RET 0) are NAKED pass-throughs: each returns its
// ENTRY EAX unchanged (the original has EAX = ECX = the receiver there), 0, one of the mock objects, or (slot 197) a random value. Every link of the chain is therefore driven (null at each step,
// the same object again, a different object), and the full EAX is compared (a reimplementation that did not preload EAX = receiver would return something else). The pass-through result
// also exercises the case where a callee returns without writing EAX and that value (the receiver itself) is used as the next receiver.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSHOTOBJ_vf133.cpp"

namespace {
alignas(16) uint8_t g_objs[3][0x40];
uint32_t __cdecl HV(void* self, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return eaxIn;
        case 2: return 0u;
        case 3: case 4: case 5: return (uint32_t)(uintptr_t)g_objs[(r >> 3) % 3];
        default: return id == 197 ? lab::ret32() : 0u;
    }
}
__declspec(naked) void M177() {                                    // __thiscall(this), RET 0
    __asm {
        push 0
        push 177
        push eax
        push ecx
        call HV
        add  esp, 16
        ret
    }
}
__declspec(naked) void M200() {                                    // __thiscall(this, a1), RET 4
    __asm {
        push dword ptr [esp + 4]
        push 200
        push eax
        push ecx
        call HV
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M197() {                                    // __thiscall(this), RET 0 (the tail target)
    __asm {
        push 0
        push 197
        push eax
        push ecx
        call HV
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x00486560, 68, ZSHOTOBJ_vf133) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00486560;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x00486570});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(177, (void*)&M177);
    vt.set(200, (void*)&M200);
    vt.set(197, (void*)&M197);
    alignas(16) uint8_t self[0x60];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : g_objs) sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& o : g_objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        sys.fill(c.rng);
        lab::g_retPtrs = {g_objs[0], g_objs[1], g_objs[2], nullptr};
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSHOTOBJ_vf133(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
