// Differential test: ZDebugGeom_vf110 (0x00439ED0) against the original code. The three direct callees are mocked (tests/lab/callmock.h):
//   0x0047E340  __stdcall(stream), RET 4, no ECX (a `ret 4` stub; the mock logs the argument)
//   0x005C0460  __thiscall on the stream (stream, int* dest, count): the original passes the address of its OWN STACK ARGUMENT, so the pointer is logged BY VALUE (*dest as the
//               callee sees it: must be `stream`) and the count; the mock then writes ONE scripted dword into dest (as the real reader does for count = 1) and returns a random
//               full EAX (the value that is in EAX when the original calls 0x005BF900)
//   0x005BF900  __thiscall(stream), no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the 0x005C0460 result (preload thunk of the reimplementation).
// `this` (ECX at entry) is unused by the original: it gets a different junk value in every case.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZDebugGeom_vf110.cpp"

namespace {
void __stdcall M47E340(void* a) {
    lab::rec(0x0047E340, nullptr, a);
}
uint32_t __fastcall M5C0460(void* self, void*, uint32_t* dest, uint32_t count) {
    lab::rec(0x005C0460, self, *dest, count);                                    // the dword the original's stack slot holds at the call
    *dest = lab::ret32();                                                        // writes exactly one dword (count = 1)
    return lab::ret32();
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                             // first record byte 0xFF: only AL written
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

LAB_TEST(0x00439ED0, 36, ZDebugGeom_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                             // RET 4; `this` unused
    const Fn original = (Fn)0x00439ED0;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00439ED6, 0x00439EE4, 0x00439EEB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t streams[2][0x20];                                        // two stream objects (never dereferenced by the mocks)
    alignas(16) uint8_t junkThis[0x10];
    lab::Scene sc;
    sc.add(streams[0], sizeof streams[0]);
    sc.add(streams[1], sizeof streams[1]);
    sc.add(junkThis, sizeof junkThis);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, streams[0], sizeof streams[0]);
        lab::fill(c.rng, streams[1], sizeof streams[1]);
        lab::fill(c.rng, junkThis, sizeof junkThis);
        void* const st = streams[c.rng.u32() & 1];
        void* const self = (i & 1) ? static_cast<void*>(junkThis) : reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // unused by the original
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); },
                  [&] { return h2::impl::ZDebugGeom_vf110(self, nullptr, st); });
    }
}
