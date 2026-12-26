// Differential test: ZHITMAN2_vf110 (0x00513340) against the original code. Lab v2: the three direct calls are mocked (tests/lab/callmock.h):
//  * 0x0045BE50 (__thiscall on `this`, 1 stack dword) and 0x005C0240 (__thiscall on the stream, 2 stack dwords: the destination this+0xC91 and 1) log their arguments and return a
//    random EAX (the second one is what 0x005BF900 sees in EAX on entry);
//  * 0x005BF900 is a naked mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF): the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf110.cpp"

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

LAB_TEST(0x00513340, 42, ZHITMAN2_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00513340;
    lab::CallMocks cm;
    cm.mock(0x0045BE50, (void*)&lab::MockU32<0x0045BE50, void*>::fn);
    cm.mock(0x005C0240, (void*)&lab::MockU32<0x005C0240, void*, uint32_t>::fn);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00513349, 0x00513359, 0x00513360});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD00];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHITMAN2_vf110(self, nullptr, stream); });
    }
}
