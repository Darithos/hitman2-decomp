// Differential test: ZPlayer_vf110 (0x0045BE50) against the original code. Lab v2: all six direct call sites are mocked (tests/lab/callmock.h) and the two virtual slots are mocked:
//  * 0x00480730  __thiscall, 1 stack arg (the stream)                      * 0x005C0460  __thiscall, 2 stack args (pointer, count); writes one scripted dword through the pointer
//  * 0x005BF8E0  __thiscall, no args: returns a FULL scripted EAX whose AL is 0x0B about half of the time (the original compares only AL; the other bits are junk)
//  * 0x005BF900  __thiscall, no args (result dead: overwritten by 0x005BBFA0)  * 0x005BBFA0  __thiscall, 2 stack args (0, 1); its result is the function's EAX (full 32 bits compared)
//  * vtable slot 17 (offset 0x44): no args, result ignored;  slot 9 (offset 0x24): no args, returns a pointer to one of the test blocks (the original reads its dword at +8)
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf110.cpp"

namespace {
uint32_t __fastcall M5C0460(void* stream, void*, void* p, uint32_t count) {
    lab::rec(0x005C0460, stream, p, count);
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
}

LAB_TEST(0x0045BE50, 99, ZPlayer_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                             // RET 4
    const Fn original = (Fn)0x0045BE50;
    lab::CallMocks cm;
    cm.mock(0x00480730, (void*)&lab::MockU32<0x00480730, void*>::fn);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0045BE5A, 0x0045BE6D, 0x0045BE7B, 0x0045BE82, 0x0045BE8E, 0x0045BEA8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(17, (void*)&lab::MockU32<17>::fn);
    vt.set(9, (void*)&lab::MockPtr<9>::fn);
    alignas(16) uint8_t self[0xC00];                                             // this->0xB2E is written: the object is big
    alignas(16) uint8_t other[2][0x40];                                          // what slot 9 may return (besides `self` itself)
    alignas(16) uint8_t stream[2][0x20];                                         // two different streams: ECX of the stream calls must follow the pointer
    lab::g_retPtrs = {self, other[0], other[1]};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other[0], sizeof other[0]);
    sc.add(other[1], sizeof other[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other[0], sizeof other[0]);
        lab::fill(c.rng, other[1], sizeof other[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        lab::putp(self, 0, vt.slot);
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); },
                  [&] { return h2::impl::ZPlayer_vf110(self, nullptr, st); });
    }
    lab::g_retPtrs.clear();
}
