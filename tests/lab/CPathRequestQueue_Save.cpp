// Differential test: CPathRequestQueue_Save (0x00599660) against the original code. __thiscall, one argument (the stream), RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the virtual call's result.
// 0x0042BDC0 (thiscall on the stream, RET 4) is mocked three times; slot 4 of the stream's vtable (2 stack arguments, RET 8) is a NAKED mock that logs ECX, both arguments and the entry EAX
// and sometimes returns without writing EAX / writes only AL / all of EAX, so a missing preload thunk shows up.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CPathRequestQueue_Save.cpp"

namespace {
uint32_t srh_9660_Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl srh_9660_H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(0x00599697u, self, a, b, eaxIn);
    return srh_9660_Partial(eaxIn);
}
__declspec(naked) void srh_9660_M4() { __asm { push dword ptr [esp + 8]
                                               push dword ptr [esp + 8]
                                               push ecx
                                               push eax
                                               call srh_9660_H
                                               add  esp, 16
                                               ret  8 } }
} // namespace

LAB_TEST(0x00599660, 65, CPathRequestQueue_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00599660;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x0059966E, 0x00599679, 0x00599684});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&srh_9660_M4);                       // [vtable+0x10]: stream write(buffer, byteCount)
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CPathRequestQueue_Save(self, nullptr, stream); });
    }
}
