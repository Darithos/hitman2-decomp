// Differential test: ZMoveOnSpline_vf110 (0x00592530) against the original code. Lab v2: all seven call sites are mocked (tests/lab/callmock.h).
//  * 0x0043F860  __thiscall, 1 stack arg (the stream)                       * 0x005C0240  __thiscall, 2 stack args (pointer, count); writes one scripted dword through the pointer
//  * 0x005BF8E0  __thiscall, no args: returns a FULL scripted EAX whose AL is 0x0B about half of the time (the original compares only AL; the other bits are junk)
//  * 0x005BF900  naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF): the full EAX is compared, so the
//                EAX the original has at the call (0x005C0240's result on the mode==0x0B path, 0x005BF8E0's full result on the other path) must be reproduced exactly.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZMoveOnSpline_vf110.cpp"

namespace {
uint32_t __fastcall M5C0240(void* stream, void*, void* p, uint32_t count) {
    lab::rec(0x005C0240, stream, p, count);
    lab::put32(p, 0, lab::ret32());                                            // the real callee reads `count` dwords from the stream into p
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    const uint32_t r = lab::ret32();
    const uint32_t k = lab::ret32();
    uint32_t al = (k & 1) ? 0x0Bu : (r & 0xFFu);
    if (al == 0x0Bu && !(k & 1)) al = 0x0Au + ((k >> 1) & 1) * 2;               // never 0x0B on the "other" half; 0x0A / 0x0C sit next to it
    return (r & 0xFFFFFF00u) | al;
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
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
} // namespace

LAB_TEST(0x00592530, 107, ZMoveOnSpline_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                             // RET 4
    const Fn original = (Fn)0x00592530;
    lab::CallMocks cm;
    cm.mock(0x0043F860, (void*)&lab::MockU32<0x0043F860, void*>::fn);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00592539, 0x00592549, 0x00592559, 0x00592560, 0x00592574, 0x0059257B, 0x00592591});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t stream[2][0x20];                                         // two different streams: ECX of the stream calls must follow the pointer
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); },
                  [&] { return h2::impl::ZMoveOnSpline_vf110(self, nullptr, st); });
    }
}
