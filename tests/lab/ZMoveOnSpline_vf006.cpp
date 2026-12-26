// Differential test: ZMoveOnSpline_vf006 (0x005922B0) against the original code (RET 4; a long serialiser built from mocked operator>> helpers).
//
// Every direct callee is mocked and logs its `this` (ECX) and its argument: 0x0043F130 (ZGROUP_vf006, __thiscall(this, stream), AL zero about a third of the time with junk in bits 8..31: the
// function must return that FULL EAX untouched), 0x00597090 / 0x005CAA20 (__thiscall, 1 arg), the operator>> helpers 0x0042BDE0 / 0x0042BE20 / 0x0042BEA0 / 0x0042BEE0 / 0x0042C0E0 (__thiscall(stream, ptr))
// and 0x0042C010 (the argument is the pointer VALUE stored in the object at +0xE2 / +0xE6). The stream is an object with a vtable whose slot 6 (0x18, args (ptr, 4), RET 8) is a mock. All 35 call
// sites of decomp/lab/005922B0.calls.txt are patched, so the log checks the ORDER, the receiver and the exact field offset of every call. The result on the normal path is
// (EAX of the last 0x0042BDE0 call & 0xFFFFFF00) | 1: the mocks return random full EAX values, so a missing `| 1` or a wrong mask shows. The object is filled with random bytes (the unaligned
// fields at +0xE2 / +0xE6 are random 32-bit values).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZMoveOnSpline_vf006.cpp"

namespace {
uint32_t __fastcall M43F130(void* self, void*, void* stream) {
    lab::rec(0x0043F130u, self, (uint32_t)(uintptr_t)stream);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? (lab::ret32() & 0xFFFFFF00u) : (lab::ret32() | 1u);
}
} // namespace

LAB_TEST(0x005922B0, 501, ZMoveOnSpline_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                    // RET 4
    const Fn original = (Fn)0x005922B0;
    lab::CallMocks cm;
    cm.mock(0x0043F130, (void*)&M43F130);
    cm.mock(0x00597090, (void*)&lab::MockU32<0x00597090, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, void*>::fn);
    cm.mock(0x0042BEA0, (void*)&lab::MockU32<0x0042BEA0, void*>::fn);
    cm.mock(0x0042BEE0, (void*)&lab::MockU32<0x0042BEE0, void*>::fn);
    cm.mock(0x0042C0E0, (void*)&lab::MockU32<0x0042C0E0, void*>::fn);
    cm.mock(0x0042C010, (void*)&lab::MockU32<0x0042C010, uint32_t>::fn);
    cm.mock(0x005CAA20, (void*)&lab::MockU32<0x005CAA20, void*>::fn);
    cm.sites({0x005922B9, 0x005922CB, 0x005922D9, 0x005922F7, 0x00592305, 0x00592313, 0x00592321, 0x0059232F, 0x0059233D, 0x0059234B, 0x00592359, 0x00592367, 0x00592375,
              0x00592381, 0x0059238F, 0x0059239D, 0x005923AB, 0x005923B9, 0x005923C7, 0x005923D5, 0x005923E3, 0x005923F1, 0x005923FF, 0x0059240D, 0x0059241B, 0x00592429,
              0x00592437, 0x00592445, 0x00592453, 0x00592461, 0x0059246F, 0x0059247D, 0x0059248B, 0x00592499});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockU32<6, void*, uint32_t>::fn);

    alignas(16) uint8_t self[0x200], sub[0x40], stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(sub, sizeof sub); sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, sub, sizeof sub); lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::putp(self, 0x5C, c.rng.coin() ? (void*)sub : (void*)(self + 0x100));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZMoveOnSpline_vf006(self, nullptr, stream); });
    }
}
