// Differential test: ZLNKWHANDS_vf296 (0x0045B730) against the original code. Lab v2: the two direct calls are mocked (tests/lab/callmock.h), both __thiscall without stack args and with
// ECX = this+0x293: 0x0046FE10 (in the exe `mov al,[ecx]; ret`) and 0x0046FE30 (`mov eax,[ecx+0x35]; test eax,eax; setl al; ret`). Both real callees define only AL, so each mock
// returns a random EAX whose AL is 0 / non-zero by script and whose bits 8..31 are junk: the original tests only AL and ends in `mov eax,1` / `xor eax,eax`, so the lab compares all
// 32 bits of EAX against an exact 0 / 1. The call log records `this` of both calls (this+0x293, an unaligned address inside the object).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf296.cpp"

namespace {
uint32_t ScriptAL() {                                                // random EAX: AL zero about half of the time (junk upper bits kept), else a random non-zero byte
    uint32_t r = lab::ret32();
    if (r & 0x10000) r &= 0xFFFFFF00u;
    else if ((r & 0xFF) == 0) r |= 0x80u;
    return r;
}
uint32_t __fastcall Hands_FirstByte(void* p, void*) { lab::rec(0x0046FE10, p); return ScriptAL(); }
uint32_t __fastcall Hands_IsNeg(void* p, void*) { lab::rec(0x0046FE30, p); return ScriptAL(); }
} // namespace

LAB_TEST(0x0045B730, 40, ZLNKWHANDS_vf296) {
    typedef uint32_t(__thiscall * Fn)(void*);                         // typed as a full uint32_t: all 32 bits of EAX are compared
    const Fn original = (Fn)0x0045B730;
    lab::CallMocks cm;
    cm.mock(0x0046FE10, (void*)&Hands_FirstByte);
    cm.mock(0x0046FE30, (void*)&Hands_IsNeg);
    cm.sites({0x0045B739, 0x0045B744});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKWHANDS_vf296(self, nullptr); });
    }
}
