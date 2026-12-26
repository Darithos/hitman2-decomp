// Differential test: Z2DOBJ_vf110 (0x0042C8C0) against the original code. Lab v2: the three direct callees are mocked (tests/lab/callmock.h):
//   0x0047E340  __stdcall(stream), a bare `ret 4` in the game: logs the argument
//   0x005C0240  __thiscall on the stream (stream, int* dest, count) RET 8: logs the stream, the count and the dword in *dest AT the call (the original passes the address of its own
//               stack-argument slot, which holds the stream pointer: ours must start the buffer with the same value), then writes a scripted int into *dest (0, 1, 0x100, 2, 0x101,
//               0x80000001, random) or writes NOTHING (the real callee does that for a non-int record; the slot then still holds the stream pointer). The address of dest is a stack
//               address and is not logged. Returns a random EAX (ignored by the original).
//   0x005BF900  __thiscall(stream), no stack args, RET 0: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the dword read from the stream (preload thunk of the reimplementation).
// The byte at this+0x18 is the only post-state (0 / 1 / 0 for value 0 / 1 / other).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/Z2DOBJ_vf110.cpp"

namespace {
uint32_t __stdcall Z2DOBJ_vf110_M47E340(void* stream) {
    lab::rec(0x0047E340, nullptr, stream);
    return lab::ret32();
}
uint32_t __fastcall Z2DOBJ_vf110_M5C0240(void* stream, void*, uint32_t* dest, uint32_t count) {
    lab::rec(0x005C0240, stream, count);
    lab::g_env.log.push_back(*dest);                                      // the buffer AT the call (the stream pointer in the original)
    static const uint32_t k[] = {0u, 1u, 0x100u, 2u, 0x101u, 0x80000001u, 0xFFFFFFFFu};
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: *dest = k[(r >> 4) % 7]; break;
        case 1: *dest = (r >> 8) & 1;  break;                             // 0 or 1 a lot
        case 2: *dest = lab::ret32(); break;
        default: break;                                                   // nothing written: the slot keeps the stream pointer
    }
    return lab::ret32();
}
uint32_t __cdecl Z2DOBJ_vf110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                      // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void Z2DOBJ_vf110_M5BF900() {                           // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call Z2DOBJ_vf110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0042C8C0, 77, Z2DOBJ_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042C8C0;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&Z2DOBJ_vf110_M47E340);
    cm.mock(0x005C0240, (void*)&Z2DOBJ_vf110_M5C0240);
    cm.mock(0x005BF900, (void*)&Z2DOBJ_vf110_M5BF900);
    cm.sites({0x0042C8C9, 0x0042C8D7, 0x0042C8EF, 0x0042C903});           // the four calls inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x40];
    alignas(16) uint8_t stream[2][0x20];
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self[0], sizeof self[0]);
        lab::fill(c.rng, self[1], sizeof self[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const obj = self[c.rng.u32() & 1];
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, st); }, [&] { return h2::impl::Z2DOBJ_vf110(obj, nullptr, st); });
    }
}
