// Differential test: FUN_004b10c0 (0x004B10C0, __thiscall, one argument, RET 4, entry EAX) against the original code.
//  * arg+0x18 holds the list object (a mock vtable): slot 18 (0x48, one argument = the address of the 12-byte frame buffer; the mock fills the whole buffer, cursor it[0] zero or not),
//    slot 20 (0x50, one argument): NAKED pass-through mock (logs ECX, its entry EAX = the vtable pointer, writes the cursor, returns its entry EAX unchanged / only AL replaced / random).
//  * 0x00424330 (site 0x004B10FD, __thiscall, one argument) mocked; this.vf37 (one argument) mocked; g_pSysInterface is the lab::SysIf fixture.
//  * arg+0x18 == 0 about 1 time in 8: the path that never writes EAX (compared through lab::EaxThunk with a random entry EAX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004b10c0.cpp"

namespace {
uint32_t fb10_pol(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
void fb10_fill(uint32_t p) {                       // the whole 12-byte buffer; the cursor (dword 0) is zero about 1 time in 3
    uint32_t* const b = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p));
    const uint32_t k = lab::ret32();
    b[1] = lab::ret32();
    b[2] = lab::ret32();
    b[0] = (k % 3u == 0u) ? 0u : (lab::ret32() | 1u);
}
uint32_t __fastcall fb10_M18(void* self, void*, uint32_t p) {
    lab::rec(18, self);
    fb10_fill(p);
    return lab::ret32();
}
uint32_t __cdecl fb10_H20(void* self, uint32_t eaxIn, uint32_t p) {
    lab::rec(20, self, eaxIn);
    fb10_fill(p);
    return fb10_pol(eaxIn);
}
__declspec(naked) void fb10_M20() {                // __thiscall (p), RET 4: log, fill the buffer, pass-through result
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call fb10_H20
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B10C0, 106, FUN_004b10c0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004B10C0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004B10FD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT svt, lvt;
    svt.set(37, (void*)&lab::MockU32<37, uint32_t>::fn);
    lvt.set(18, (void*)&fb10_M18);
    lvt.set(20, (void*)&fb10_M20);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arg[0x40];
    alignas(16) uint8_t list[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    sc.add(list, sizeof list);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, list, sizeof list);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(list, 0, lvt.slot);
        lab::putp(arg, 0x18, (c.rng.below(8) == 0) ? nullptr : (void*)list);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_004b10c0(self, k, arg); });
    }
}
