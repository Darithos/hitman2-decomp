// Differential test: CMsgForwardToActors_Init (0x00488660). __thiscall, two stack arguments (the first unused, the second the reader), RET 8. Two paths on byte [this+8] & 2. Global g_pSysInterface
// (pointer fixture, sys+0x98 = engine block, engine+0xAD8 = the list object with a mock vtable). Direct callees: 0x005C1530 twice (ushort reader: no stack arg, MockU32 = random full EAX, only AX is
// stored), 0x005C1240 (float reader: no stack arg, a random float in ST0, stored with FSTP). Slot 144 of the list object is a NAKED pass-through mock (pops 8, logs its entry EAX) so a missing EAX
// preload (EAX = sys at the call) shows. EAX is compared in full (the slot's result, or 0).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/CMsgForwardToActors_Init.cpp"

namespace {
uint32_t __cdecl cmi_H144(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b) {
    lab::rec(144, ecxIn, a, b, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void cmi_M144() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call cmi_H144
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00488660, 106, CMsgForwardToActors_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00488660;
    lab::CallMocks cm;
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C1240, (void*)&lab::MockF32<0x005C1240>::fn);
    cm.sites({0x00488670, 0x0048867B, 0x00488686});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t reader[0x40];
    alignas(16) uint8_t list[0x40];
    lab::MockVT vt;
    vt.set(144, (void*)&cmi_M144);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reader, sizeof reader);
    sc.add(list, sizeof list);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reader, sizeof reader);
        lab::fill(c.rng, list, sizeof list);
        sys.fill(c.rng);
        lab::putp(list, 0, vt.slot);
        lab::putp(sys.engine, 0xAD8, list);
        if (c.rng.u32() & 1) self[8] |= 2; else self[8] &= ~2;
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, reader); }, [&] { return h2::impl::CMsgForwardToActors_Init(self, nullptr, a1, reader); });
    }
}
