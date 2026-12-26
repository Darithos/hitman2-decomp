// Differential test: CStressMeter_Save (0x00560290; thiscall, one stack argument, RET 4) against the original. Direct callees only, both __thiscall on the stream with one stack argument (RET 4):
// 0x0042BDC0 (>>(int) value) and 0x0042BE00 (>>(bool): the pushed value is the zero-extended byte). The mocks log ECX (the stream) and the value, return a random full EAX (the real ones end `mov eax,esi`),
// and in half of the cases rewrite a random field of the object (the original reads every field right before its own call, a hoisted read shows up in the log). The original ends `mov al,1`: full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CStressMeter_Save.cpp"

namespace {
alignas(16) uint8_t g_self_560290[0x100];
bool g_scribble_560290 = false;
void scribble() {
    if (!g_scribble_560290) return;
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(g_self_560290, 0x8E + ((r >> 4) % 0x68), lab::ret32());
}
uint32_t __fastcall MI_560290(void* self, void*, uint32_t v) { lab::rec(0x0042BDC0, self, v); scribble(); return lab::ret32(); }
uint32_t __fastcall MB_560290(void* self, void*, uint32_t v) { lab::rec(0x0042BE00, self, v); scribble(); return lab::ret32(); }
} // namespace

LAB_TEST(0x00560290, 302, CStressMeter_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00560290;
    alignas(16) uint8_t stream[0x20];
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&MI_560290);
    cm.mock(0x0042BE00, (void*)&MB_560290);
    cm.sites({0x005602AA, 0x005602B8, 0x005602C6, 0x005602D4, 0x005602E2, 0x005602F0, 0x005602FE, 0x0056030C, 0x0056031C, 0x0056032C, 0x0056033A, 0x00560348, 0x00560356, 0x00560366,
              0x00560374, 0x00560382, 0x00560392, 0x005603A0, 0x005603B2});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    sc.add(g_self_560290, sizeof g_self_560290);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self_560290, sizeof g_self_560290);
        lab::fill(c.rng, stream, sizeof stream);
        g_scribble_560290 = (i & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_560290, stream); }, [&] { return h2::impl::CStressMeter_Save(g_self_560290, nullptr, stream); });
    }
}
