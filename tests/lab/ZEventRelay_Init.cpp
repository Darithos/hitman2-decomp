// Differential test: ZEventRelay_Init (0x004D4E00) against the original code. __thiscall, RET 8 (arg1 unused, arg2 = the stream); EAX = the full EAX of the 0x004206E0 call.
// Mocked callees (Lab v2): 0x005C1530 read-word (sites 004D4E0A, 004D4E15), 0x005C1430 read-dword (site 004D4E20), 0x005C1330 read-dword (site 004D4E2A; zero 1/3 of the time so
// `setnz` is driven both ways), all __thiscall(stream) RET 0; 0x004206E0 __thiscall(engine, 4 stack args) RET 16 (site 004D4E51) as a NAKED pass-through that logs ECX, the entry EAX and
// the four arguments and returns the entry EAX unchanged / with only AL replaced / random, so a missing preload (EAX = (r & ~0xFF) | (r != 0)) fails. Global g_pSysInterface
// (0x006A8C64) is the lab::SysIf fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEventRelay_Init.cpp"

namespace {
uint32_t __fastcall MockR16(void* self, void*) { lab::rec(0x005C1530, self); return lab::ret32(); }
uint32_t __fastcall MockR32(void* self, void*) { lab::rec(0x005C1430, self); return lab::ret32(); }
uint32_t __fastcall MockR32b(void* self, void*) {
    lab::rec(0x005C1330, self);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return 0u;
        case 1: return r & 0xFFFFFF00u;                 // nonzero upper bits, zero AL
        default: return r | 1u;
    }
}
uint32_t __cdecl spe_4E00_H(uint32_t eaxIn, void* ecxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(0x004206E0, ecxIn, eaxIn, a1, a2, a3, a4);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void spe_4E00_M() { __asm { push dword ptr [esp + 16]
                                              push dword ptr [esp + 16]
                                              push dword ptr [esp + 16]
                                              push dword ptr [esp + 16]
                                              push ecx
                                              push eax
                                              call spe_4E00_H
                                              add  esp, 24
                                              ret  16 } }
} // namespace

LAB_TEST(0x004D4E00, 95, ZEventRelay_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D4E00;
    lab::CallMocks cm;
    cm.mock(0x005C1530, (void*)&MockR16);
    cm.mock(0x005C1430, (void*)&MockR32);
    cm.mock(0x005C1330, (void*)&MockR32b);
    cm.mock(0x004206E0, (void*)&spe_4E00_M);
    cm.sites({0x004D4E0A, 0x004D4E15, 0x004D4E20, 0x004D4E2A, 0x004D4E51});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t strm[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, strm); },
                  [&] { return h2::impl::ZEventRelay_Init(self, nullptr, a1, strm); });
    }
}
