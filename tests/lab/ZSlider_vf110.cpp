// Differential test: ZSlider_vf110 (0x004C3040) against the original code. All direct calls are mocked (tests/lab/callmock.h):
//   0x004BEFD0  ZCONTROL base read, __thiscall(this, stream), RET 4, random EAX (ignored)
//   0x005C0460  stream.read(ptr, count), __thiscall(stream, ptr, 1), RET 8: logs the pointer and writes a scripted dword through it, random EAX (ignored)
//   0x005C0240  the `jmp 0x005C0460` thunk, same signature; the pointer it gets is the address of the original's own stack ARGUMENT SLOT (a different stack address for each side), so
//               the log shows the count only. 3 times out of 4 it writes a scripted dword (0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0x01000001, 0x00FFFFFF, random) through the pointer,
//               otherwise it writes nothing (the original's slot then still holds the stream pointer, which is converted to float: this is what `slot` starts with in the reimplementation)
//   0x005BF8E0  record type, __thiscall(stream), no stack args: AL == 9 about a third of the time, RANDOM upper 24 bits (they reach EAX at the 0x005BF900 call)
//   0x005C08F0  __thiscall(stream, ptr), RET 4: logs the pointer (this+0xC8), random FULL EAX (the EAX at the 0x005BF900 call when AL was 9)
//   0x005BF900  skip-record, __thiscall(stream), no stack args: a NAKED pass-through mock that, like the real callee, sometimes (first record byte 0xFF) returns WITHOUT writing EAX:
//               EAX = (entry EAX & 0xFFFFFF00) | 0xFF; otherwise a full random EAX. The full EAX is compared: the partial case is only right when the reimplementation reproduces the entry EAX.
// The float written at this+0xB8 is compared bit for bit (post-state). Run at FNLAB_PC=24, 53 and 64.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_vf110.cpp"

namespace {
uint32_t __fastcall M5C0460(void* self, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0460, self, dest, count);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* self, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0240, self, count);                       // not the pointer: it is a stack address
    const uint32_t r = lab::ret32();
    if (r & 3) {                                             // 3 of 4: write a dword
        static const uint32_t k[] = {0u, 1u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x01000001u, 0x00FFFFFFu, 0x01000003u, 0x4B000001u};
        const uint32_t s = lab::ret32();
        lab::put32(dest, 0, ((s & 7) < 7) ? k[(s >> 3) % (sizeof k / sizeof k[0])] : lab::ret32());
    }
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? ((r & 0xFFFFFF00u) | 9u) : ((r & 0xFF) == 9 ? (r ^ 1u) : r);
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;         // first record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void M5BF900() {                           // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004C3040, 145, ZSlider_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C3040;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x004BEFD0, (void*)&lab::MockU32<0x004BEFD0, U>::fn);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005C08F0, (void*)&lab::MockU32<0x005C08F0, U>::fn);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004C304C, 0x004C305C, 0x004C306C, 0x004C307C, 0x004C308A, 0x004C3091, 0x004C30A3, 0x004C30AA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZSlider_vf110(self, nullptr, stream); });
    }
}
