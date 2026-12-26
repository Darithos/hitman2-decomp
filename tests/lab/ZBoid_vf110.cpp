// Differential test: ZBoid_vf110 (0x004F5730) against the original code. Lab v2: the direct calls are mocked (tests/lab/callmock.h):
//   0x0047C440  __thiscall(this, stream), RET 4; logs and returns a random full EAX (unused by the original)
//   0x005C0150  __thiscall on the stream, RET 8, args (dest, count); writes a scripted dword into dest and returns a random full EAX (unused)
//   0x005C0240  (a `jmp 0x005C0460` stub) __thiscall on the stream, RET 8, args (dest, count); writes a scripted dword into dest and returns a random full EAX (the value that is in EAX
//               when the original calls 0x005BF900 on the type-0x0B path)
//   0x005BF8E0  __thiscall on the stream, no stack args: returns a random full EAX whose AL is 0x0B about half of the time (the value that is in EAX when the original calls 0x005BF900 on
//               the other path; upper bits random so that an AL-only compare is distinguished from a full compare)
//   0x005BF900  __thiscall on the stream, no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing all of EAX (first record byte 0xFF:
//               EAX = (entry EAX & 0xFFFFFF00) | 0xFF; other early exits: only AL), otherwise a full random EAX. The full EAX is compared; the partial cases are only right if the
//               entry EAX was the right earlier result (preload thunk of the reimplementation), on BOTH paths.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoid_vf110.cpp"

namespace {
uint32_t __fastcall M5C0150(void* st, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0150, st, dest, count);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* st, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0240, st, dest, count);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5BF8E0(void* st, void*) {
    lab::rec(0x005BF8E0, st);
    uint32_t r = lab::ret32();
    switch (lab::ret32() & 3) {
        case 0: case 1: r = (r & 0xFFFFFF00u) | 0x0Bu; break;                         // type 0x0B
        case 2: r = (r & 0xFFFFFF00u) | ((lab::ret32() & 1) ? 0x0Au : 0x0Cu); break;  // neighbours of 0x0B
        default: break;                                                                // random AL
    }
    return r;
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    switch (lab::ret32() & 3) {
        case 0: return (eaxIn & 0xFFFFFF00u) | 0xFFu;                                   // first record byte 0xFF: only AL written
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                  // another early exit: only AL written
        default: return lab::ret32();
    }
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

LAB_TEST(0x004F5730, 155, ZBoid_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F5730;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x0047C440, (void*)&lab::MockU32<0x0047C440, U>::fn);
    cm.mock(0x005C0150, (void*)&M5C0150);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF8E0, (void*)&M5BF8E0);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004F5739, 0x004F5749, 0x004F5759, 0x004F5769, 0x004F5779, 0x004F5789, 0x004F5790, 0x004F57A4, 0x004F57AB, 0x004F57C1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x130];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        if ((i & 3) == 0) lab::put32(self, 0x121, 0u);                                // already zero: the clearing store changes nothing
        void* const st = (c.rng.u32() & 3) ? (void*)stream : (void*)(uintptr_t)c.rng.u32();   // the stream is only passed on, never dereferenced by the mocks
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); }, [&] { return h2::impl::ZBoid_vf110(self, nullptr, st); });
    }
}
