// Differential test: ZParamAnim_Save (0x004B6670, __thiscall, one stack argument, RET 4) against the original code. Mocks (callmock.h): 0x0042BE00 / 0x0042BD80 / 0x0042BDC0 (stream writers,
// __thiscall on the stream, one argument, RET 4, random full EAX; sites 0x004B6689 / 0x004B669A / 0x004B66A9, 0x004B66B8, 0x004B66C3, 0x004B66CE). The embedded member (vtable pointer stored at
// this+0x83, ECX = this+0x83) has slot 6 (0x18, one argument = the stream): NAKED pass-through mock (logs ECX, entry EAX = the last write's result, the argument). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZParamAnim_Save.cpp"

namespace {
uint32_t __cdecl fpa_H6(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(6, self, eaxIn, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void fpa_M6() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call fpa_H6
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B6670, 122, ZParamAnim_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B6670;
    lab::CallMocks cm;
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BD80, (void*)&lab::MockU32<0x0042BD80, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004B6689, 0x004B669A, 0x004B66A9, 0x004B66B8, 0x004B66C3, 0x004B66CE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT mvt;
    mvt.set(6, (void*)&fpa_M6);
    alignas(16) uint8_t self[0x160];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0x83, mvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZParamAnim_Save(self, nullptr, stream); });
    }
}
