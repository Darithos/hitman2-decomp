// Differential test: ZGROUP_vf110 (0x0043F860) against the original code. Lab v2: every direct call is mocked.
//   0x0047E340  __stdcall, 1 stack arg (the original's callee is an empty `ret 4`)
//   0x005BF8E0  __thiscall, no stack args: the stream's mode in AL (bits 8..31 random junk); 5 calls per run, the mode drawn fresh each time
//   0x005C0460  __thiscall, (pointer, count): writes one scripted dword (zero about half of the time) through the pointer; the destination is a STACK slot
//               (the original's argument slot / locals), so the pointer is not logged, but the slot's value BEFORE the write is logged for the two calls
//               whose slot the original initialises (1st: the argument slot = 1, 5th: the local l1 = 0)
//   0x005C0150  __thiscall, (pointer into `this`, count): writes one scripted dword through the pointer
//   0x005BF900  naked __thiscall mock, no args: like the real callee it returns, about half of the time, WITHOUT writing EAX fully (EAX = (entry EAX & 0xFFFFFF00) | 0xFF, the real
//               callee's `mov al,[edx]` early exit), else a full random EAX. The entry EAX the original carries into it is the fifth 0x005C0460's result (fifth mode 3) or the fifth
//               0x005BF8E0's result: the full 32-bit EAX is compared, so a plain C++ call (or a truncated mode result) makes the partial cases differ.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf110.cpp"

namespace {
int g_vf110Modes = 0;                                                // number of 0x005BF8E0 calls so far in this run (= which block the next 0x005C0460 call belongs to)
uint32_t __stdcall ZGROUP_vf110_Empty(uint32_t a) {
    lab::rec(0x0047E340, nullptr, a);
    return lab::ret32();
}
uint32_t __fastcall ZGROUP_vf110_Mode(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    ++g_vf110Modes;
    static const uint32_t k[] = {3, 3, 3, 3, 2, 2, 0, 1, 4, 0xFF};  // mostly the two modes the function tests
    const uint32_t r = lab::ret32();
    const uint32_t m = k[(r >> 8) % (sizeof k / sizeof k[0])];
    return (lab::ret32() & 0xFFFFFF00u) | m;
}
uint32_t __fastcall ZGROUP_vf110_Read(void* self, void*, void* dst, uint32_t n) {
    lab::rec(0x005C0460, self, n);
    if (g_vf110Modes == 1 || g_vf110Modes == 5) lab::g_env.log.push_back(lab::get32(dst, 0));   // the slot the original initialised
    const uint32_t r = lab::ret32();
    lab::put32(dst, 0, (r & 1) ? 0u : (lab::ret32() | 1u));
    return lab::ret32();
}
uint32_t __fastcall ZGROUP_vf110_ReadFloat(void* self, void*, void* dst, uint32_t n) {
    lab::rec(0x005C0150, self, dst, n);                              // dst points into the `this` block: identical for both runs
    lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl ZGROUP_vf110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                 // first record byte 0xFF: only AL written, the rest is the entry EAX
    return lab::ret32();
}
__declspec(naked) void ZGROUP_vf110_M5BF900() {   // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call ZGROUP_vf110_H5BF900
        add  esp, 8
        ret
    }
}
}

LAB_TEST(0x0043F860, 222, ZGROUP_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX = the result of 0x005BF900
    const Fn original = (Fn)0x0043F860;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&ZGROUP_vf110_Empty);
    cm.mock(0x005BF8E0, (void*)&ZGROUP_vf110_Mode);
    cm.mock(0x005C0460, (void*)&ZGROUP_vf110_Read);
    cm.mock(0x005C0150, (void*)&ZGROUP_vf110_ReadFloat);
    cm.mock(0x005BF900, (void*)&ZGROUP_vf110_M5BF900);
    cm.sites({0x0043F86C, 0x0043F87B, 0x0043F88D, 0x0043F89E, 0x0043F8AC, 0x0043F8BF, 0x0043F8D2, 0x0043F8E8, 0x0043F8FA, 0x0043F918, 0x0043F92A, 0x0043F931});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_vf110Modes = 0; return original(self, stream); },
                  [&] { g_vf110Modes = 0; return h2::impl::ZGROUP_vf110(self, nullptr, stream); });
    }
}
