// Differential test: ZWaypointCover_vf110 (0x0050ED50) against the original code. Lab v2: the five direct calls are mocked (tests/lab/callmock.h):
//   0x0047E340  `ret 4` stub (ECX = this)                         0x005BF8E0  __thiscall on the stream, no stack args: the type byte in AL (junk above); equals 2 about half of the time
//   0x005C0150  __thiscall on the stream, 2 stack args (float*, count): writes ONE float into *p, or (about 1/4 of the cases) nothing at all
//   0x005C0460  __thiscall on the stream, 2 stack args (int*, count): writes ONE dword into *p, or nothing; its EAX goes straight into the last call
//   0x005BF900  naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF): the full EAX is compared
// The output slots are the original's own stack slots (the stream ARGUMENT slot for 0x005C0150, the `push ecx` slot = `this` for 0x005C0460); the mocks log the slot's INITIAL content,
// so a mock that does not write shows whether our locals start with the same values (stream pointer / this pointer). Written floats include signalling NaNs, denormals and huge
// values: the x87 FLD/FMUL/FSTP is compared bit for bit in the post-state (run the test at FNLAB_PC=24, 53 and 64).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointCover_vf110.cpp"

namespace {
uint32_t __fastcall V110_TypeByte(void* stream, void*) {
    lab::rec(0x005BF8E0, stream);
    uint32_t r = lab::ret32();
    if (r & 1) r = (r & 0xFFFFFF00u) | 2u;                           // AL == 2 about half of the time; the junk above AL stays
    return r;
}
uint32_t __fastcall V110_ReadFloat(void* stream, void*, uint32_t* p, uint32_t count) {
    lab::rec(0x005C0150, stream, count, *p);                         // the slot's initial content, not its address
    if (lab::ret32() & 3) *p = lab::specialF32(lab::g_env.ret);      // one dword (count == 1)
    return lab::ret32();
}
uint32_t __fastcall V110_ReadInt(void* stream, void*, uint32_t* p, uint32_t count) {
    lab::rec(0x005C0460, stream, count, *p);
    if (lab::ret32() & 3) *p = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H5BF900_v110(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                 // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900_v110() {      // __thiscall, no stack arguments, RET 0; calls H5BF900_v110(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900_v110
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0050ED50, 87, ZWaypointCover_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050ED50;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, uint32_t>::fn);
    cm.mock(0x005BF8E0, (void*)&V110_TypeByte);
    cm.mock(0x005C0150, (void*)&V110_ReadFloat);
    cm.mock(0x005C0460, (void*)&V110_ReadInt);
    cm.mock(0x005BF900, (void*)&M5BF900_v110);
    cm.sites({0x0050ED5A, 0x0050ED61, 0x0050ED73, 0x0050ED8E, 0x0050ED9C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t objs[2][0x40];                               // two different `this` objects: the unwritten-slot case stores the `this` pointer itself
    lab::Scene sc;
    sc.add(objs[0], sizeof objs[0]);
    sc.add(objs[1], sizeof objs[1]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, objs[0], sizeof objs[0]);
        lab::fill(c.rng, objs[1], sizeof objs[1]);
        void* const self = objs[c.rng.u32() & 1];
        uint32_t stream = c.rng.u32();                               // never dereferenced (every callee is mocked); the argument slot starts out as this value
        if (c.rng.below(3) == 0) stream = lab::specialF32(c.rng);    // stream bits that are special floats (SNaN, inf, denormal ...) when the callee leaves the slot alone
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZWaypointCover_vf110(self, nullptr, reinterpret_cast<void*>(static_cast<uintptr_t>(stream))); });
    }
}
