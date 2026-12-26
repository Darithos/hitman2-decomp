// Differential test: FUN_00504c50 (0x00504C50, ZExplosive helper) against the original code. this+0x2E is cleared, this+0x36 is looked up through 0x00424330 (mocked: __thiscall, one
// stack argument, RET 4, ECX = the engine object behind g_pSysInterface 0x006A8C64, a pointer fixture from sysif.h); the mock returns 0 or one of three mock objects. On a hit the object's
// virtual method 11 (no stack argument, receiver of unknown class) is a NAKED mock that logs ECX and the EAX it was entered with and returns that EAX unchanged / with only AL replaced /
// random, so a missing preload thunk shows up. EAX is compared in full.
// Not driven: the `jz` of the self-assignment guard (`lea eax,[ecx+0x2E] ; lea edx,[esp] ; cmp eax,edx`): it skips the zeroing store only when this+0x2E is the address of the function's
// own stack slot, which a heap/arena object cannot be.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00504c50.cpp"

namespace {
uint8_t* g_obj[3];
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H11(void* self, uint32_t eaxIn) {
    lab::rec(11, self, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M11() {                 // __thiscall, no stack argument
    __asm {
        push eax
        push ecx
        call H11
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M424330(void* ecxv, void*, uint32_t id) {
    lab::rec(0x00424330, ecxv, id);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_obj[(r >> 2) % 3];
}
} // namespace

LAB_TEST(0x00504C50, 52, FUN_00504c50) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00504C50;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x00504C72});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtObj;
    vtObj.set(11, (void*)&M11);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t o0[0x40], o1[0x40], o2[0x40];
    g_obj[0] = o0; g_obj[1] = o1; g_obj[2] = o2;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o0, sizeof o0);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o0, sizeof o0);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        sys.fill(c.rng);
        lab::putp(o0, 0, vtObj.slot);
        lab::putp(o1, 0, vtObj.slot);
        lab::putp(o2, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00504c50(self, nullptr); });
    }
}
