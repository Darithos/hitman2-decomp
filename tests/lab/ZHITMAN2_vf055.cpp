// Differential test: ZHITMAN2_vf055 (0x005132F0) against the original code. Lab v2, both direct calls mocked (tests/lab/callmock.h):
//  * 0x0045BEF0 (__thiscall, 4 stack dwords) logs this + args, returns a random EAX and REWRITES the byte at +0x1090 and the dword at +0x108C of `this` (randomly), so a
//    reimplementation that reads them before the call instead of after it is caught;
//  * 0x00482D40 is, in the real exe, the stub `ret 0x10` (it leaves EAX alone): the mock is a naked pass-through that logs this + 4 args and returns EAX unchanged.
// EAX is compared in full on every path. The caller's EAX at entry (used by the original's early return, which only writes AL) is supplied through lab::EaxThunk.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/player/ZHITMAN2_vf055.cpp"

namespace {
uint8_t* g_self = nullptr;                                                           // the block both sides work on (the mock rewrites two of its fields)

uint32_t __fastcall M45BEF0(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(0x0045BEF0, self, a1, a2, a3, a4);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    if (k & 1) g_self[0x1090] = (k & 2) ? 0 : (uint8_t)(k >> 8) | 1;                // the byte tested after the call: sometimes 0, sometimes any non-zero
    if (k & 4) lab::put32(g_self, 0x108C, lab::ret32());
    return r;
}
void __cdecl H482D40(void* self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) { lab::rec(0x00482D40, self, a1, a2, a3, a4); }
__declspec(naked) void M482D40() {          // __thiscall, 4 stack dwords, `ret 0x10`, EAX untouched
    __asm {
        push eax
        push dword ptr [esp + 0x14]         // a4
        push dword ptr [esp + 0x14]         // a3
        push dword ptr [esp + 0x14]         // a2
        push dword ptr [esp + 0x14]         // a1
        push ecx
        call H482D40
        add  esp, 20
        pop  eax
        ret  0x10
    }
}
} // namespace

LAB_TEST(0x005132F0, 77, ZHITMAN2_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x005132F0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0045BEF0, (void*)&M45BEF0);
    cm.mock(0x00482D40, (void*)&M482D40);
    cm.sites({0x00513314, 0x00513331});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(4)) {                                                    // byte +0x1217: early exit or not (the early exit keeps the caller's upper EAX bits)
            case 0: self[0x1217] = 0; break;
            case 1: self[0x1217] = 1; break;
            case 2: self[0x1217] = 0; break;
            default: self[0x1217] = (uint8_t)c.rng.u32(); break;
        }
        switch (c.rng.below(3)) {                                                    // byte +0x1090 before the call (the mock may rewrite it)
            case 0: self[0x1090] = 0; break;
            case 1: self[0x1090] = (uint8_t)(c.rng.u32() | 1); break;
            default: break;
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        const uint32_t k = c.rng.u32();                                              // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZHITMAN2_vf055(self, k, a1, a2, a3, a4); });
    }
}
