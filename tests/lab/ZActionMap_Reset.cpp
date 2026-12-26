// Differential test: ZActionMap_Reset (0x00409CE0, plain RET, __thiscall) against the original, entered through lab::EaxThunk (random entry EAX K: the path with [this+0x1D] == 0 never writes EAX and
// returns K). The iterator object (this+0x1D) has a mock vtable: slot 18 (one stack argument = the 12-byte iterator buffer on the callee's stack, WRITTEN by the mock, its address never logged) and
// slot 20 (a NAKED pass-through: it logs the 12 buffer bytes and its entry EAX (= the vtable pointer), rewrites the buffer (first dword 0 about a third of the time: the loop ends) and returns 0, an
// element block, the entry EAX itself or the entry EAX with only AL replaced; the vtable block is 256-aligned so those stay valid pointers). Element blocks have a first dword 0 / nonzero and a
// second dword. 0x0040BC20 (__thiscall, no stack argument, plain RET) is mocked and logs ECX. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZActionMap_Reset.cpp"

namespace {
alignas(256) lab::MockVT g_zamrVt;
alignas(16) uint8_t g_zamrEl[3][0x10];
uint32_t __cdecl ZAMR_H20(uint32_t eaxIn, void* ecxIn, uint8_t* buf) {
    lab::rec(20, ecxIn, eaxIn);
    for (int i = 0; i < 12; ++i) lab::g_env.log.push_back(buf[i]);
    for (int i = 0; i < 12; ++i) buf[i] = (uint8_t)lab::ret32();
    if (lab::ret32() % 3 == 0) memset(buf, 0, 4);
    else buf[0] |= 1;
    switch (lab::ret32() % 6) {
        case 0: return 0u;
        case 1: return eaxIn;
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return (uint32_t)(uintptr_t)g_zamrEl[lab::ret32() % 3];
    }
}
__declspec(naked) void ZAMR_M20() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call ZAMR_H20
                                            add  esp, 12
                                            ret  4 } }
void __fastcall ZAMR_M18(void* self, void*, uint8_t* buf) {
    lab::rec(18, self);
    for (int i = 0; i < 12; ++i) buf[i] = (uint8_t)lab::ret32();
    if (lab::ret32() % 4 == 0) memset(buf, 0, 4); else buf[0] |= 1;
}
}

LAB_TEST(0x00409CE0, 91, ZActionMap_Reset) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00409CE0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0040BC20, (void*)&lab::MockU32<0x0040BC20>::fn);
    cm.sites({0x00409D1C});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_zamrVt.set(18, (void*)&ZAMR_M18);
    g_zamrVt.set(20, (void*)&ZAMR_M20);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t it[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(it, sizeof it);
    for (int k = 0; k < 3; ++k) sc.add(g_zamrEl[k], sizeof g_zamrEl[k]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, it, sizeof it);
        lab::putp(it, 0, g_zamrVt.slot);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, g_zamrEl[k], sizeof g_zamrEl[k]);
            if (c.rng.below(3) != 0) memset(g_zamrEl[k], 0, 4);
        }
        lab::putp(self, 0x1D, c.rng.below(5) == 0 ? nullptr : (void*)it);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionMap_Reset(self, k); });
    }
}
