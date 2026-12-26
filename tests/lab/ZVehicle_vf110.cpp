// Differential test: ZVehicle_vf110 (0x00595400) against the original code. Lab v2: all four direct calls are mocked (tests/lab/callmock.h):
//   0x00592530 __thiscall RET 4 (this, stream)       0x005C0240 __thiscall RET 8 (stream, this+0x25A, 1), only when the chunk type is 8
//   0x005BF8E0 __thiscall, no stack args: the chunk type in AL (junk in bits 8..31; 8 about half of the time)
//   0x005BF900 __thiscall, no stack args: naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF) and otherwise a
//              full random EAX. Its entry EAX is the 0x005C0240 result when the type is 8, else the 0x005BF8E0 result (both with random upper bits): the full-EAX compare proves
//              the preload (a plain callThis fails this test).
// The log records `this`/stream and every argument of every call, so the pointer this+0x25A and the call order are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZVehicle_vf110.cpp"

namespace {
uint32_t __fastcall ZVehicle_vf110_TypeMock(void* self, void*) {     // chunk type in AL: 8 about half of the time, otherwise anything else; EAX bits 8..31 are junk
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    uint32_t al = (r >> 8) & 0xFF;
    if (r & 1) al = 8;
    else if (al == 8) al = 9;
    return (r & 0xFFFF0000u) | ((r * 0x9E3779B1u) & 0xFF00u) | al;
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                          // first record byte 0xFF: only AL written, bits 8..31 are the entry EAX's
    return lab::ret32();
}
__declspec(naked) void M5BF900() {          // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
}

LAB_TEST(0x00595400, 53, ZVehicle_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX = 0x005BF900's result
    const Fn original = (Fn)0x00595400;
    lab::CallMocks cm;
    cm.mock(0x00592530, (void*)&lab::MockU32<0x00592530, uint32_t>::fn);
    cm.mock(0x005BF8E0, (void*)&ZVehicle_vf110_TypeMock);
    cm.mock(0x005C0240, (void*)&lab::MockU32<0x005C0240, uint32_t, uint32_t>::fn);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00595409, 0x00595410, 0x00595424, 0x0059542B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x300];                               // two different `this` objects (the pointer this+0x25A is passed on, never dereferenced)
    alignas(16) uint8_t stm[2][0x40];                                // two different stream objects (only ever passed on)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(stm[0], sizeof stm[0]);
    sc.add(stm[1], sizeof stm[1]);
    for (int i = 0; i < 4000; ++i) {
        for (auto& o : obj) lab::fill(c.rng, o, sizeof o);
        for (auto& s : stm) lab::fill(c.rng, s, sizeof s);
        void* const self = obj[c.rng.u32() & 1];
        void* const stream = stm[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZVehicle_vf110(self, nullptr, stream); });
    }
}
