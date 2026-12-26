// Differential test: FUN_00413F30 (0x00413F30) against the original code. __thiscall, one stack argument (RET 4: the stream a1 with slot 3); EAX = the last helper's result (a random full EAX from the mock).
// The stream's slot 3 (+0xC, 1 arg: the mode) and the 17 direct helper calls (0x0042BE60 x2, 0x0042BDE0 x14, 0x0042BE20: thiscall on the stream, one pointer argument, RET 4) are mocked at all 17 sites; every mock logs the
// stream and the argument as an OFFSET from `this` (so the order and the field offsets are checked), and the helpers' ids tell the three reader kinds apart.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00413f30.cpp"

namespace {
alignas(16) uint8_t Tsh_self[0x1A00], Tsh_stream[0x20];
lab::MockVT Tsh_svt;
uint32_t __fastcall Tsh_M3(void* self, void*, uint32_t mode) { lab::rec(3u, self, mode); return lab::ret32(); }
uint32_t Tsh_off(const void* p) { return static_cast<uint32_t>(reinterpret_cast<const uint8_t*>(p) - Tsh_self); }
uint32_t __fastcall Tsh_Mbe60(void* self, void*, void* p) { lab::rec(0x0042BE60u, self, Tsh_off(p)); return lab::ret32(); }
uint32_t __fastcall Tsh_Mbde0(void* self, void*, void* p) { lab::rec(0x0042BDE0u, self, Tsh_off(p)); return lab::ret32(); }
uint32_t __fastcall Tsh_Mbe20(void* self, void*, void* p) { lab::rec(0x0042BE20u, self, Tsh_off(p)); return lab::ret32(); }
} // namespace

LAB_TEST(0x00413F30, 215, FUN_00413f30) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00413F30;
    lab::CallMocks cm;
    cm.mock(0x0042BE60, (void*)&Tsh_Mbe60);
    cm.mock(0x0042BDE0, (void*)&Tsh_Mbde0);
    cm.mock(0x0042BE20, (void*)&Tsh_Mbe20);
    cm.sites({0x00413F47, 0x00413F52, 0x00413F5D, 0x00413F68, 0x00413F73, 0x00413F7E, 0x00413F89, 0x00413F94, 0x00413F9F, 0x00413FAA, 0x00413FB5, 0x00413FC0, 0x00413FCB, 0x00413FD6, 0x00413FE1, 0x00413FEF, 0x00413FFD});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tsh_svt.set(3, (void*)&Tsh_M3);
    lab::Scene sc;
    sc.add(Tsh_self, sizeof Tsh_self);
    sc.add(Tsh_stream, sizeof Tsh_stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, Tsh_self, sizeof Tsh_self);
        lab::fill(c.rng, Tsh_stream, sizeof Tsh_stream);
        lab::putp(Tsh_stream, 0, Tsh_svt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tsh_self, Tsh_stream); }, [&] { return h2::impl::FUN_00413f30(Tsh_self, nullptr, Tsh_stream); });
    }
}
