// Differential test: CLevelControl02_Command (0x004FA020, thiscall, two stack arguments, RET 8). The full EAX is compared: the final call 0x005063E0 is a NAKED mock that, like the real callee, sometimes
// returns its entry EAX unchanged, sometimes writes only AX / AL, sometimes all of EAX (the entry EAX is logged, so a missing preload in the reimplementation shows in the call log).
// Mocks: own slot 58 (one argument: the speech string address), the interface object's slot 0 (two arguments) found through g_pSysInterface (0x006A8C64) -> +0x98 -> +0xAE0, the speech object's slot 38.
// Fields: [this+0x261] (u16 id), flags +0x267 / +0x268 / +0x269, speech object pointer +0x26A (null a third of the time).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CLevelControl02_Command.cpp"

namespace {
uint32_t g_eaxOut_4fa020 = 0;
void __cdecl H5063E0(void* ecxIn, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(0x005063E0, ecxIn, a1, a2, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: g_eaxOut_4fa020 = eaxIn; break;
        case 1: g_eaxOut_4fa020 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        case 2: g_eaxOut_4fa020 = (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu); break;
        default: g_eaxOut_4fa020 = lab::ret32(); break;
    }
}
__declspec(naked) void M5063E0() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H5063E0
        add  esp, 16
        mov  eax, dword ptr [g_eaxOut_4fa020]
        ret  8
    }
}
} // namespace

LAB_TEST(0x004FA020, 262, CLevelControl02_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004FA020;
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t iface[0x40];
    alignas(16) uint8_t speech[0x40];
    lab::MockVT selfvt, ifvt, spvt;
    selfvt.set(58, (void*)&lab::MockU32<58, void*>::fn);
    ifvt.set(0, (void*)&lab::MockU32<0, void*, void*>::fn);
    spvt.set(38, (void*)&lab::MockU32<38, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(iface, sizeof iface);
    sc.add(speech, sizeof speech);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x005063E0, (void*)&M5063E0);
    cm.sites({0x004FA098, 0x004FA103, 0x004FA11C});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, iface, sizeof iface);
        lab::fill(c.rng, speech, sizeof speech);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0xAE0, iface);
        lab::putp(iface, 0, ifvt.slot);
        lab::putp(speech, 0, spvt.slot);
        lab::putp(self, 0, selfvt.slot);
        lab::putp(self, 0x26A, c.rng.below(3) == 0 ? nullptr : (void*)speech);
        if (c.rng.below(3) == 0) self[0x268] = 0;
        if (c.rng.below(3) == 0) self[0x269] = 0;
        uint32_t a1 = c.rng.u32();
        const uint16_t id = (uint16_t)(self[0x261] | (self[0x262] << 8));
        if (c.rng.below(4) != 0) a1 = (a1 & 0xFFFF0000u) | id;
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CLevelControl02_Command(self, nullptr, a1, a2); });
    }
}
