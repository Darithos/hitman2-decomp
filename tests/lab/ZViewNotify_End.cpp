// Differential test: ZViewNotify_End (0x004B0060) against the original code. __thiscall, no stack argument, plain RET. g_pSysInterface (lab::SysIf) -> +0x98 engine block -> +0xAD8 a registry object
// with a mock vtable whose slot 144 (0x240/4; two stack args) returns 0 half of the time (MockZ) and otherwise a non-zero value. Direct callees (callmock.h):
//   0x00424310  __thiscall(engine, value), one stack arg, full random EAX (site 0x004B0093)
//   0x004B02F0  __thiscall(this, value), RET 4; NAKED pass-through mock that sometimes returns its ENTRY EAX unchanged / with only AL replaced (site 0x004B009B), so the preload thunk is needed.
// EAX = the result of 0x004B02F0 in full, or 0 on the not-found path.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZViewNotify_End.cpp"

namespace {
uint32_t __cdecl zvne_H(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(0x004B02F0, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void zvne_M() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call zvne_H
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B0060, 66, ZViewNotify_End) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B0060;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004B02F0, (void*)&zvne_M);
    cm.sites({0x004B0093, 0x004B009B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t reg[0x100];
    lab::MockVT rvt;
    rvt.set(144, (void*)&lab::MockZ<144, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reg, sizeof reg);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reg, sizeof reg);
        sys.fill(c.rng);
        lab::putp(reg, 0, rvt.slot);
        lab::putp(sys.engine, 0xAD8, reg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZViewNotify_End(self, nullptr); });
    }
}
