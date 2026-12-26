// Differential test: ZFRAME_vf006 (0x004C10B0) against the original code. Lab v2: the direct calls 0x004B9980 (ZWINOBJ part, __thiscall, RET 4), 0x0042BDE0 (operator>>(int*) on the STREAM,
// __thiscall, RET 4) and 0x004C1120 (__thiscall, no stack args), the stream's virtual slot 6 (raw read: pointer, byte count) and this's slot 138 (no args) are mocked.
//  * the 0x004B9980 mock returns AL == 0 about half of the time with RANDOM upper 24 bits in both cases: the original tests only AL and on the early path returns the whole EAX.
//  * the operator>> and slot-6 mocks write scripted bytes through the pointers they get (this+0xC0, this+0xC4, this+0x98 .. +0xBC): the post-state shows the right pointers.
//  * they also rewrite the stream's vtable pointer (read by the original after the second 0x0042BDE0 call) and this's vtable pointer (read after the stream's slot-6 call).
//  * 0x004C1120 returns a random full EAX; the original returns (that & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZFRAME_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_stream = nullptr;
lab::MockVT* g_svt2 = nullptr;      // second vtable for the stream
lab::MockVT* g_tvt2 = nullptr;      // second vtable for `this`
void perturbStream() { if ((lab::ret32() & 3) == 0) lab::putp(g_stream, 0, g_svt2->slot); }
void perturbThis() { if ((lab::ret32() & 3) == 0) lab::putp(g_self, 0, g_tvt2->slot); }
uint32_t __fastcall M4B9980(void* self, void*, void* stream) {
    lab::rec(0x004B9980, self, stream);
    const uint32_t r = lab::ret32();
    if (r & 1) return r & 0xFFFFFF00u;                         // AL == 0, upper 24 bits random
    return (r & 0xFF) == 0 ? (r | 0x55u) : r;                  // AL != 0 (any non-zero byte), upper 24 bits random
}
uint32_t __fastcall M42BDE0(void* stream, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, stream, p);
    if (lab::ret32() & 1) *p = lab::ret32();                   // scripted data through the pointer (this+0xC0 / this+0xC4)
    perturbStream();
    perturbThis();
    return lab::ret32();
}
uint32_t __fastcall S6(void* stream, void*, uint8_t* p, uint32_t n) {
    lab::rec(6, stream, p, n);
    for (uint32_t i = 0; i + 4 <= n; i += 4) lab::put32(p, i, lab::ret32());      // the whole 0x24-byte region is written
    perturbThis();
    return lab::ret32();
}
uint32_t __fastcall S6b(void* stream, void*, uint8_t* p, uint32_t n) {            // slot 6 of the second stream vtable
    lab::rec(0xB006, stream, p, n);
    for (uint32_t i = 0; i + 4 <= n; i += 4) lab::put32(p, i, lab::ret32());
    perturbThis();
    return lab::ret32();
}
uint32_t __fastcall T138(void* self, void*) { lab::rec(138, self); return lab::ret32(); }
uint32_t __fastcall T138b(void* self, void*) { lab::rec(0xB138, self); return lab::ret32(); }
uint32_t __fastcall M4C1120(void* self, void*) { lab::rec(0x004C1120, self); return lab::ret32(); }
}

LAB_TEST(0x004C10B0, 91, ZFRAME_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                // RET 4
    const Fn original = (Fn)0x004C10B0;
    lab::MockVT svt, svt2, tvt, tvt2;
    svt.set(6, (void*)&S6);
    svt2.set(6, (void*)&S6b);
    tvt.set(138, (void*)&T138);
    tvt2.set(138, (void*)&T138b);
    g_svt2 = &svt2;
    g_tvt2 = &tvt2;
    lab::CallMocks cm;
    cm.mock(0x004B9980, (void*)&M4B9980);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x004C1120, (void*)&M4C1120);
    cm.sites({0x004C10B9, 0x004C10D0, 0x004C10DE, 0x004C10FF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x100];                                             // two different `this` objects: the accesses must follow the pointer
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
        lab::putp(me, 0, tvt.slot);
        lab::putp(st, 0, svt.slot);
        g_self = me;
        g_stream = st;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(me, st); }, [&] { return h2::impl::ZFRAME_vf006(me, nullptr, st); });
    }
}
