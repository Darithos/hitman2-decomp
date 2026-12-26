// Differential test: ZCONTROL_vf110 (0x004BEFD0) against the original code. Lab v2: every direct callee is mocked:
//   0x0042F6C0  __thiscall(this, stream), RET 4          (base vf110, ECX = the control)       0x005BF900  __thiscall, no stack args (ECX = stream)
//   0x005C0460 / 0x005C0240 (a `jmp` thunk to it)  __thiscall(stream, ptr, 1), RET 8: the mock logs `ptr` as an offset into the control (or a "stack" marker
//        for the original's own stack slots, whose addresses differ between the two runs) and stores a scripted dword through it (zero, non-zero, or NOTHING:
//        the real reader stores nothing on its error path, so the local slot must still hold `this` and the argument slot the stream pointer)
//   0x005BF8E0  __thiscall, no stack args; only AL is tested (== 8): the mock returns AL = 8 half of the time and random junk in EAX bits 8..31.
// The returned EAX must be the original's local dword (full 32 bits).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZCONTROL_vf110.cpp"

namespace {
uint8_t* g_ctl = nullptr;
uint32_t g_ctlSize = 0;

template <unsigned SLOT> struct ReadMock {
    static uint32_t __fastcall fn(void* stream, void*, uint32_t* p, uint32_t n) {
        const uint8_t* b = reinterpret_cast<const uint8_t*>(p);
        uint32_t kind;
        if (b >= g_ctl && b < g_ctl + g_ctlSize) kind = static_cast<uint32_t>(b - g_ctl);               // a field of the control
        else {
            int probe = 0;                                                                              // somewhere near the stack?
            const intptr_t d = reinterpret_cast<const uint8_t*>(&probe) - b;
            kind = (d > -0x10000 && d < 0x10000) ? 0xFFFF0000u : 0xDEADBEEFu;
        }
        lab::rec(SLOT, stream, kind, n);
        const uint32_t r = lab::ret32();
        if ((r & 7u) != 0) *p = (r & 8u) ? 0u : lab::ret32();                                            // 1 time in 8: store nothing
        return lab::ret32();
    }
};
uint32_t __fastcall Mock5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 0x10u) ? 8u : ((r >> 5) & 0xFFu));
}
}

LAB_TEST(0x004BEFD0, 169, ZCONTROL_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                       // RET 4; EAX = the local dword
    const Fn original = (Fn)0x004BEFD0;
    lab::CallMocks cm;
    cm.mock(0x0042F6C0, (void*)&lab::MockU32<0x0042F6C0, uint32_t>::fn);
    cm.mock(0x005C0460, (void*)&ReadMock<0x005C0460>::fn);
    cm.mock(0x005C0240, (void*)&ReadMock<0x005C0240>::fn);
    cm.mock(0x005BF8E0, (void*)&Mock5BF8E0);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.sites({0x004BEFDA, 0x004BEFE8, 0x004BEFF6, 0x004BF003, 0x004BF00A, 0x004BF01B, 0x004BF028, 0x004BF038, 0x004BF048, 0x004BF04F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t ctl[2][0xB0];
    alignas(16) uint8_t strm[0x40];
    lab::Scene sc;
    sc.add(ctl[0], sizeof ctl[0]);
    sc.add(ctl[1], sizeof ctl[1]);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, ctl[0], sizeof ctl[0]);
        lab::fill(c.rng, ctl[1], sizeof ctl[1]);
        lab::fill(c.rng, strm, sizeof strm);
        if ((i & 3) == 0) { lab::put32(ctl[0], 0x6C, 0); lab::put32(ctl[1], 0x6C, 0); }                // bits 0/1 of 0x6C start clear sometimes
        if ((i & 7) == 1) { lab::put32(ctl[0], 0x6C, 0xFFFFFFFFu); lab::put32(ctl[1], 0x6C, 0xFFFFFFFFu); }
        void* const self = ctl[c.rng.u32() & 1];
        g_ctl = static_cast<uint8_t*>(self);
        g_ctlSize = sizeof ctl[0];
        uint32_t stream = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(strm));
        switch (c.rng.below(6)) {
            case 0: stream = 0; break;                                        // a zero stream pointer (kept in EDI; the argument slot starts out 0)
            case 1: stream = c.rng.u32(); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZCONTROL_vf110(self, nullptr, stream); });
    }
}
