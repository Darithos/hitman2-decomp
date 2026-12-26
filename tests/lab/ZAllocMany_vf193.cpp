// Differential test: ZAllocMany_vf193 (0x0042C3A0) against the original code. Lab v2: the direct call 0x00422AC0 is mocked by a NAKED EAX pass-through: like the real
// RemoveEventFromUpdateLists it sometimes returns WITHOUT writing EAX (the entry EAX comes back), sometimes writes only AL, sometimes a full EAX. Only the naked thunk
// ZAllocMany_vf193_CallEax (EAX preloaded with ~s) gives the same result. Global fixture: 0x006A8C64 -> the lab::SysIf block. The field bits and a1 are driven so that
// all three branches run (s == 0, a2 low byte zero / non-zero).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf193.cpp"

namespace {
uint32_t __cdecl HR(uint32_t eaxIn, void* ecx, uint32_t a1, uint32_t a2) {
    lab::rec(0x00422AC0, ecx, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                              // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);     // only AL written
        default: return lab::ret32();                                      // full EAX written
    }
}
__declspec(naked) void MR() {               // __thiscall (a1, a2), RET 8: calls HR(eax, ecx, a1, a2) and returns its result in EAX
    __asm {
        push dword ptr [esp + 8]            // a2
        push dword ptr [esp + 8]            // a1
        push ecx
        push eax
        call HR
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0042C3A0, 64, ZAllocMany_vf193) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042C3A0;
    lab::CallMocks cm;
    cm.mock(0x00422AC0, (void*)&MR);
    cm.sites({0x0042C3D7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = (i % 5 == 0) ? 0u : c.rng.u32();                  // s == 0 in about one case in five (plus the random ones)
        const uint32_t a2 = (i % 3 == 0) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();   // only the low byte is tested: zero about a third of the time
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZAllocMany_vf193(self, nullptr, a1, a2); });
    }
}
