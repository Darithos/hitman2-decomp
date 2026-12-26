// Differential test: FUN_00413E30 (0x00413E30) against the original code. __thiscall, one stack argument (RET 4: the stream a1 with slot 2); EAX = the last helper's result (a random full EAX from the mock).
// The stream's slot 2 (+8, 1 arg: the mode) and the 17 direct helper calls (0x0042BE40 x2 (2 value args, RET 8), 0x0042BDC0 x14 (1 value arg, RET 4), 0x0042BE00 (1 byte-valued arg, RET 4)) are mocked at all 17 sites; every mock
// logs the stream and the VALUES pushed (the fields of this are random dwords, the byte field at +0x1958 is zero-extended), so the field offsets, their order and the by-value pushes are checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00413e30.cpp"

namespace {
alignas(16) uint8_t Tss_self[0x1A00], Tss_stream[0x20];
lab::MockVT Tss_svt;
uint32_t __fastcall Tss_M2(void* self, void*, uint32_t mode) { lab::rec(2u, self, mode); return lab::ret32(); }
uint32_t __fastcall Tss_Mbe40(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x0042BE40u, self, a, b); return lab::ret32(); }
uint32_t __fastcall Tss_Mbdc0(void* self, void*, uint32_t a) { lab::rec(0x0042BDC0u, self, a); return lab::ret32(); }
uint32_t __fastcall Tss_Mbe00(void* self, void*, uint32_t a) { lab::rec(0x0042BE00u, self, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x00413E30, 253, FUN_00413e30) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00413E30;
    lab::CallMocks cm;
    cm.mock(0x0042BE40, (void*)&Tss_Mbe40);
    cm.mock(0x0042BDC0, (void*)&Tss_Mbdc0);
    cm.mock(0x0042BE00, (void*)&Tss_Mbe00);
    cm.sites({0x00413E4B, 0x00413E5A, 0x00413E69, 0x00413E74, 0x00413E83, 0x00413E8E, 0x00413E9D, 0x00413EA8, 0x00413EB7, 0x00413EC2, 0x00413ED1, 0x00413EE0, 0x00413EEB, 0x00413EFA, 0x00413F05, 0x00413F13, 0x00413F23});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tss_svt.set(2, (void*)&Tss_M2);
    lab::Scene sc;
    sc.add(Tss_self, sizeof Tss_self);
    sc.add(Tss_stream, sizeof Tss_stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, Tss_self, sizeof Tss_self);
        lab::fill(c.rng, Tss_stream, sizeof Tss_stream);
        lab::putp(Tss_stream, 0, Tss_svt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tss_self, Tss_stream); }, [&] { return h2::impl::FUN_00413e30(Tss_self, nullptr, Tss_stream); });
    }
}
