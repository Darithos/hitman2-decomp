// Differential test: ZPANEL_vf110 (0x004C0E00) against the original code. Lab v2: both direct callees are mocked (tests/lab/callmock.h):
//  * 0x0042F6C0 (ZBOXGATEGROUP_vf110: __thiscall(this = the panel, stream), RET 4) logs `this` and the stream and returns a random full EAX (the EAX that reaches 0x005BF900);
//  * 0x005BF900 (stream->SkipRecord, __thiscall, no stack args) is a NAKED mock that, like the real callee, sometimes returns WITHOUT writing all of EAX
//    (EAX = (entry EAX & 0xFFFFFF00) | 0xFF) and otherwise a fresh scripted value; it also LOGS its entry EAX, so a missing/wrong EAX preload shows up in the call log and in the
//    returned value. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPANEL_vf110.cpp"

namespace {
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                           // first record byte 0xFF: only AL written
    if (r & 2) return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);               // another AL-only path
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

LAB_TEST(0x004C0E00, 22, ZPANEL_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C0E00;
    lab::CallMocks cm;
    cm.mock(0x0042F6C0, (void*)&lab::MockU32<0x0042F6C0, void*>::fn);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004C0E06, 0x004C0E0D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZPANEL_vf110(self, nullptr, stream); });
    }
}
