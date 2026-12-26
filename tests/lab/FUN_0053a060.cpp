// Differential test: FUN_0053a060 (0x0053A060, RET 4) against the original code. Direct callees mocked: 0x00424330 (GeomRefToPtr, __thiscall, 1 stack argument; returns a pointer to a
// mock object) and 0x0051D5C0 (ToggleBinoculars: __thiscall, no stack argument, plain RET; a NAKED pass-through that logs ECX and sometimes returns its ENTRY EAX unchanged). The object's vtable slot 115
// (+0x1CC, 1 stack argument, RET 4) is a NAKED mock that returns AL = 0/1 with junk above AL and sometimes its entry EAX (= the object pointer): the AL=0 path returns that EAX, so the preload
// of EAX in the reimplementation is observable on both calls. Global fixture: 0x006A8C64 (g_pSysInterface, via sysif.h). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0053a060.cpp"

namespace {
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(id, self, a1);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn & 0xFFFFFF00u;                              // AL = 0, upper bits = the entry EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | 1u;                       // AL != 0
        case 2: return eaxIn;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M115() {                         // __thiscall, 1 stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 115
        call H1
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void MTarget() {                      // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        push 0x0051D5C0
        call H0
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x0053A060, 54, FUN_0053a060) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0053A060;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x0051D5C0, (void*)&MTarget);
    cm.sites({0x53A071, 0x53A08D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&M115);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_0053a060(self, nullptr, a1); });
    }
    lab::g_retPtrs.clear();
}
