// Differential test: ZCoverBlock_vf110 (0x0050F590) against the original code. Lab v2: the four direct calls are mocked (tests/lab/callmock.h):
//   0x0050ED50  base load, __thiscall, 1 stack arg (stream), RET 4: a full random EAX (ignored by the original)
//   0x005BF8E0  __thiscall on the stream, no stack args: the type byte in AL (junk above); equals 2 about half of the time
//   0x005C0150  __thiscall on the stream, 2 stack args (float* dest, count), RET 8: the destination is THIS+0x21 (UNALIGNED): the mock logs the pointer, the count and the 4 bytes that
//               are there at the call, then writes ONE float (4 bytes, incl. signalling NaNs / denormals) or, in about 1/4 of the cases, nothing; its result is a full random EAX that goes
//               straight into the last call
//   0x005BF900  naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF): the full EAX is compared; the partial case is only
//               right if the entry EAX was the result of the previous call of the matching path (0x005C0150 when the type was 2, else 0x005BF8E0)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCoverBlock_vf110.cpp"

namespace {
uint32_t __fastcall CB110_TypeByte(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    uint32_t r = lab::ret32();
    if (r & 1) r = (r & 0xFFFFFF00u) | 2u;                           // AL == 2 about half of the time; the junk above AL stays
    else if ((r & 0xFF) == 2) r ^= 1u;                               // keep AL != 2 on the other half
    return r;
}
uint32_t __fastcall CB110_ReadFloat(void* stream, void*, uint8_t* p, uint32_t count) {
    lab::rec(0x005C0150, stream, p, count);
    for (int k = 0; k < 4; ++k) lab::g_env.log.push_back(p[k]);      // the 4 bytes at the destination as they are at the call
    if (lab::ret32() & 3) {                                          // one float (count == 1)
        const uint32_t v = lab::specialF32(lab::g_env.ret);
        memcpy(p, &v, 4);
    }
    return lab::ret32();
}
uint32_t __cdecl CB110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                 // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void CB110_M5BF900() {      // __thiscall, no stack arguments, RET 0; calls CB110_H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call CB110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0050F590, 50, ZCoverBlock_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // RET 4
    const Fn original = (Fn)0x0050F590;
    lab::CallMocks cm;
    cm.mock(0x0050ED50, (void*)&lab::MockU32<0x0050ED50, uint32_t>::fn);
    cm.mock(0x005BF8E0, (void*)&CB110_TypeByte);
    cm.mock(0x005C0150, (void*)&CB110_ReadFloat);
    cm.mock(0x005BF900, (void*)&CB110_M5BF900);
    cm.sites({0x0050F599, 0x0050F5A0, 0x0050F5B1, 0x0050F5B8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t objs[2][0x48];                               // two different `this` objects: the destination pointer is this+0x21
    lab::Scene sc;
    sc.add(objs[0], sizeof objs[0]);
    sc.add(objs[1], sizeof objs[1]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, objs[0], sizeof objs[0]);
        lab::fill(c.rng, objs[1], sizeof objs[1]);
        void* const self = objs[c.rng.u32() & 1];
        const uint32_t stream = c.rng.u32();                         // never dereferenced (every callee is mocked)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZCoverBlock_vf110(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
