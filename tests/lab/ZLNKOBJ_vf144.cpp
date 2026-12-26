// Differential test: ZLNKOBJ_vf144 (0x0047F620) against the original code. Globals: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object: its +0x1C4B is the scene COM
// (the real 0x00422270, `lea eax,[ecx+0x1C4B]`, runs; the COM has a mock vtable, slot 34 = 0x88) and its +0xAD8 holds the helper object whose vtable slot 144 (0x240) is a NAKED
// pass-through mock). Mocked: the two GeomRefToPtr 0x00424330 sites (zero half of the time, else a random full value), COM slot 34 (writes the out-parameter, logs its initial
// value, which must be 0, and may switch g_pSysInterface to a second block whose engine object is another one: the original re-reads the global before every call) and the helper's
// vf144, which sometimes returns its ENTRY EAX unchanged like the leaky real target 0x0043BA90 (the original's EAX there is the helper's vtable pointer, ECX = the helper, EDX = the
// engine object): the reimplementation must preload them. EAX and the two stored fields (this+0xE9 / +0xED, unaligned) are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf144.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* blk2 = nullptr;
    void apply(uint32_t r) { if (r & 1) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2); }
} g_ch;

uint32_t __fastcall M88(void* self, void*, uint32_t a1, uint32_t* out) {            // COM slot 34 (RET 8): (name, &out)
    lab::rec(34, self, a1, *out);                                                    // *out must still be 0 here
    const uint32_t r = lab::ret32();
    *out = (r & 1) ? 0u : lab::ret32();
    g_ch.apply(lab::ret32() & lab::ret32() & lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H144(void* ecxv, uint32_t eaxIn, void* edxv, uint32_t a, uint32_t b) {
    lab::rec(144, ecxv, a, b);
    lab::rec(0x1144, edxv, (void*)(uintptr_t)lab::get32(ecxv, 0));                   // EDX at the call; the vtable pointer must also be what EAX held
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                                         // returns without writing EAX (the leaky real target does so with AL only)
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                // writes AL only
    return lab::ret32();
}
__declspec(naked) void M144() {                                                      // __thiscall(ecx; a, b), RET 8: H144(ecx, eax, edx, a, b)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push edx
        push eax
        push ecx
        call H144
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x0047F620, 207, ZLNKOBJ_vf144) {
    typedef uint32_t(__thiscall * Fn)(void*);                                        // EAX = ebx or the helper's result
    const Fn original = (Fn)0x0047F620;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);                // __thiscall(engine, ref), RET 4
    cm.sites({0x0047F662, 0x0047F6A6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT comVT, helperVT;
    comVT.set(34, (void*)&M88);
    helperVT.set(144, (void*)&M144);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t helper[0x40];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x2000];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(helper, sizeof helper);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.blk2 = blk2;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, helper, sizeof helper);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(helper, 0, helperVT.slot);
        lab::putp(blk2, 0x98, engine2);
        lab::putp(sys.engine, 0x1C4B, comVT.slot);                                   // the scene COM object (engine + 0x1C4B): its dword 0 is the mock vtable
        lab::putp(sys.engine, 0xAD8, helper);
        lab::putp(engine2, 0x1C4B, comVT.slot);
        lab::putp(engine2, 0xAD8, helper);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                 // a mock may have switched the global in the previous case
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf144(self, nullptr); });
    }
}
