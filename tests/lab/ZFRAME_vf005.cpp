// Differential test: ZFRAME_vf005 (0x004C1060) against the original code. Lab v2: the direct calls 0x004B98F0 (ZWINOBJ part, __thiscall, RET 4) and 0x0042BDC0 (operator<<,
// __thiscall on the STREAM, RET 4) are mocked, and so is the stream's virtual slot 4 (raw write: pointer, byte count).
//  * the 0x004B98F0 mock returns AL == 0 about half of the time with RANDOM upper 24 bits in both cases: the original tests only AL and on the early path returns the whole EAX.
//  * the mocks rewrite this+0xC0 / this+0xC4 and the stream's vtable pointer in some cases: the original reads +0xC0 after the first callee, +0xC4 after the first 0x0042BDC0 call
//    and the stream's vtable pointer after the second 0x0042BDC0 call (a version that reads any of them earlier is caught).
//  * the slot-4 mock returns a random full EAX; the original returns (that & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZFRAME_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_stream = nullptr;
lab::MockVT* g_vt2 = nullptr;
void perturbSelf() {
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(g_self, 0xC0, lab::ret32());
    if ((r & 0x30) == 0x10) lab::put32(g_self, 0xC4, lab::ret32());
}
void perturbVt() {
    if ((lab::ret32() & 3) == 0) lab::putp(g_stream, 0, g_vt2->slot);
}
uint32_t __fastcall M4B98F0(void* self, void*, void* stream) {
    lab::rec(0x004B98F0, self, stream);
    perturbSelf();
    const uint32_t r = lab::ret32();
    if (r & 1) return r & 0xFFFFFF00u;                         // AL == 0, upper 24 bits random
    return (r & 0xFF) == 0 ? (r | 0x55u) : r;                  // AL != 0 (any non-zero byte), upper 24 bits random
}
uint32_t __fastcall M42BDC0(void* stream, void*, uint32_t v) {
    lab::rec(0x0042BDC0, stream, v);
    perturbSelf();
    perturbVt();
    return lab::ret32();
}
uint32_t __fastcall S4(void* stream, void*, uint32_t p, uint32_t n) { lab::rec(4, stream, p, n); return lab::ret32(); }
uint32_t __fastcall S4b(void* stream, void*, uint32_t p, uint32_t n) { lab::rec(0xB004, stream, p, n); return lab::ret32(); }   // slot 4 of the second vtable
}

LAB_TEST(0x004C1060, 74, ZFRAME_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                // RET 4
    const Fn original = (Fn)0x004C1060;
    lab::MockVT vt, vt2;
    vt.set(4, (void*)&S4);
    vt2.set(4, (void*)&S4b);
    g_vt2 = &vt2;
    lab::CallMocks cm;
    cm.mock(0x004B98F0, (void*)&M4B98F0);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.sites({0x004C1069, 0x004C1080, 0x004C108E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x100];                                             // two different `this` objects: the reads must follow the pointer
    alignas(16) uint8_t stream[2][0x40];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 4000; ++i) {
        for (int k = 0; k < 2; ++k) { lab::fill(c.rng, self[k], sizeof self[k]); lab::fill(c.rng, stream[k], sizeof stream[k]); }
        uint8_t* const me = self[c.rng.u32() & 1];
        uint8_t* const st = stream[c.rng.u32() & 1];
        lab::putp(st, 0, vt.slot);
        g_self = me;
        g_stream = st;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(me, st); }, [&] { return h2::impl::ZFRAME_vf005(me, nullptr, st); });
    }
}
