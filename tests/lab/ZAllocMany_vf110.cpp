// Differential test: ZAllocMany_vf110 (0x0045FEF0) against the original code. All six direct calls are mocked (tests/lab/callmock.h):
//   0x0043F860  __thiscall(this, stream), RET 4: the base load; result ignored
//   0x005C0460  __thiscall on the stream (stream, int* dest, count): writes a scripted dword into dest (this+0x5C); result ignored
//   0x005C0250  (jmp -> 0x005C0330) __thiscall on the stream (stream, short* dest, count): writes a scripted WORD into dest (this+0x70); result ignored
//   0x005C0240  (jmp -> 0x005C0460) two call sites: dest = the original's own stack argument slot / this+0x73. The mock writes a scripted dword into dest (zero a third of the
//               time, with the interesting patterns where only the upper bytes are non-zero) and returns a random full EAX; for the second site that EAX is what is in EAX
//               when 0x005BF900 is called. The dest pointer is logged as an offset into `self` or as a "stack" marker (the original passes its argument slot, we pass a local).
//   0x005BF900  __thiscall(stream), no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX
//               (EAX = (entry EAX & 0xFFFFFF00) | 0xFF), otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the
//               second 0x005C0240 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf110.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];

uint32_t destId(const void* dest) {                                                 // an offset into g_self, or a marker for anything else (a stack slot)
    const uint8_t* d = static_cast<const uint8_t*>(dest);
    return (d >= g_self && d < g_self + sizeof g_self) ? (uint32_t)(d - g_self) : 0xA11CA11Cu;
}
uint32_t scripted() {                                                               // a dword for the stream mocks
    const uint32_t r = lab::ret32();
    switch (r % 6) {
        case 0: return 0u;
        case 1: return 0x00000100u;
        case 2: return 0x80000000u;
        case 3: return 0x01000000u;
        default: return lab::ret32();
    }
}
uint32_t __fastcall ZAllocMany_vf110_M5C0460(void* stream, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0460, stream, destId(dest), count);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall ZAllocMany_vf110_M5C0250(void* stream, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0250, stream, destId(dest), count);
    const uint16_t v = (uint16_t)lab::ret32();
    memcpy(dest, &v, 2);
    return lab::ret32();
}
uint32_t __fastcall ZAllocMany_vf110_M5C0240(void* stream, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0240, stream, destId(dest), count);
    lab::put32(dest, 0, scripted());
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                                // early exit: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {                                                   // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0045FEF0, 91, ZAllocMany_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                // RET 4
    const Fn original = (Fn)0x0045FEF0;
    lab::CallMocks cm;
    cm.mock(0x0043F860, (void*)&lab::MockU32<0x0043F860, uint32_t>::fn);
    cm.mock(0x005C0460, (void*)&ZAllocMany_vf110_M5C0460);
    cm.mock(0x005C0250, (void*)&ZAllocMany_vf110_M5C0250);
    cm.mock(0x005C0240, (void*)&ZAllocMany_vf110_M5C0240);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x0045FEF9, 0x0045FF06, 0x0045FF13, 0x0045FF21, 0x0045FF3A, 0x0045FF41});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t stream[2][0x40];
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const st = stream[c.rng.u32() & 1];                                    // two different streams: ECX of the stream calls must follow the argument
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, st); }, [&] { return h2::impl::ZAllocMany_vf110(g_self, nullptr, st); });
    }
}
