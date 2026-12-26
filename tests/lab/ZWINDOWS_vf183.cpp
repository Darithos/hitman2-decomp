// Differential test: ZWINDOWS_vf183 (0x004BDEC0) against the original code. Global fixture: 0x006A8C64 (lab::SysIf). 0x00424330 is mocked (random full EAX, which is passed to this->vf184).
// this->vf184 (RET 4) is a naked EAX pass-through that sometimes returns its entry EAX (= the 0x00424330 result) unchanged / only AL / zero / a full value.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf183.cpp"

namespace {
uint32_t __cdecl HV1(void* ecxv, uint32_t eaxIn, uint32_t /*edxIn*/, uint32_t id, uint32_t a) {
    lab::rec(id, ecxv, a);
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M184() { __asm { push dword ptr [esp + 4]
                                       push 184
                                       push edx
                                       push eax
                                       push ecx
                                       call HV1
                                       add  esp, 20
                                       ret  4 } }
} // namespace

LAB_TEST(0x004BDEC0, 40, ZWINDOWS_vf183) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BDEC0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004BDED4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::MockVT vt;
    vt.set(184, (void*)&M184);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZWINDOWS_vf183(self, nullptr, a); });
    }
}
