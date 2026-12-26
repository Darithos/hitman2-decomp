// Differential test: CSelectListDraw_Save (0x0055C6D0, thiscall, RET 4; full EAX compared) against the original code.
// Mocks (thiscall RET 4, ECX and the argument logged, random full EAX): 0x0042BDC0 (dword writer), 0x0042BE80 (vector writer: the pointer and the 12 bytes behind
// it logged), 0x0042BE00 (byte writer), 0x00424310 (GeomPtrToRef on the engine object of g_pSysInterface: lab::SysIf).
// The count this[0x275A] is -1, 0, 1 .. 6 or a big negative value (loop skipped, run 1..6 times). Post-state: this (bit 6 of this[8]) and the stream block.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CSelectListDraw_Save.cpp"

namespace {
uint32_t __fastcall csld_save_MBE80(void* self, void*, const uint32_t* p) {
    lab::rec(0x0042BE80, self, p, p[0], p[1], p[2]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0055C6D0, 492, CSelectListDraw_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0055C6D0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&csld_save_MBE80);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x0055C6E4, 0x0055C6F3, 0x0055C721, 0x0055C729, 0x0055C735, 0x0055C75C, 0x0055C76A, 0x0055C778, 0x0055C786, 0x0055C794,
              0x0055C7A2, 0x0055C7B0, 0x0055C7BE, 0x0055C7CC, 0x0055C7DA, 0x0055C7E8, 0x0055C7F6, 0x0055C804, 0x0055C814, 0x0055C824,
              0x0055C834, 0x0055C844, 0x0055C854, 0x0055C864, 0x0055C874, 0x0055C884, 0x0055C892, 0x0055C8A0, 0x0055C8AE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x2800];
    alignas(16) uint8_t S[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(S, sizeof S);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, S, sizeof S);
        sys.fill(c.rng);
        const uint32_t r = c.rng.u32() % 9u;
        const int32_t n = r == 0 ? -1 : r == 1 ? 0 : r == 2 ? (int32_t)(0x80000000u | c.rng.u32()) : (int32_t)(r - 2);
        lab::put32(self, 0x275A, (uint32_t)n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, S); }, [&] { return h2::impl::CSelectListDraw_Save(self, nullptr, S); });
    }
}
