// Differential test: ZIKLNKOBJ_vf110 (0x004704A0) against the original code. The two direct callees are mocked (tests/lab/callmock.h):
//   0x0047C440  __thiscall(this, stream), RET 4: returns a random full EAX (the value that is in EAX when the original calls 0x005BF900)
//   0x005BF900  __thiscall(stream), no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the 0x0047C440 result (preload thunk of the reimplementation).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf110.cpp"

namespace {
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

LAB_TEST(0x004704A0, 22, ZIKLNKOBJ_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004704A0;
    lab::CallMocks cm;
    cm.mock(0x0047C440, (void*)&lab::MockU32<0x0047C440, uint32_t>::fn);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004704A6, 0x004704AD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZIKLNKOBJ_vf110(self, nullptr, stream); });
    }
}
