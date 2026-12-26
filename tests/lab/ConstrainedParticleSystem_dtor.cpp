// Differential test: ConstrainedParticleSystem_dtor (0x004E0BB0) against the original code. Direct calls mocked (callmock.h):
//  * 0x004E3E20 (DeleteConsoleCommand, thiscall-style, no stack args): logs ECX (= this, the original passes it along);
//  * 0x004029D0 (free helper, __cdecl, 1 stack arg) and 0x005CB8A0 (thiscall, no stack args): NAKED mocks that, like the real callees may, sometimes return their ENTRY EAX unchanged
//    (`mov eax,[ecx]`... paths that never write EAX): the full EAX of the destructor is compared, so the original's EAX at each call (the pointer being freed, the 0x005CB8A0 result)
//    has to be reproduced.
// Every pointer field is zero about half of the time (all 2^7 combinations occur), the others are random (never dereferenced: every callee is mocked).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_dtor.cpp"

namespace {
uint32_t __cdecl H4029D0(uint32_t arg, uint32_t eaxIn) {
    lab::rec(0x004029D0, nullptr, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                   // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M4029D0() {                             // __cdecl, 1 stack arg: H4029D0(arg, eax)
    __asm {
        push eax
        push dword ptr [esp + 8]
        call H4029D0
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H5CB8A0(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005CB8A0, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M5CB8A0() {                             // __thiscall, no stack args: H5CB8A0(ecx, eax)
    __asm {
        push eax
        push ecx
        call H5CB8A0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004E0BB0, 200, ConstrainedParticleSystem_dtor) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004E0BB0;
    lab::CallMocks cm;
    cm.mock(0x004E3E20, (void*)&lab::MockU32<0x004E3E20>::fn);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.mock(0x005CB8A0, (void*)&M5CB8A0);
    cm.sites({0x004E0BDB, 0x004E0BE8, 0x004E0BF8, 0x004E0C08, 0x004E0C18, 0x004E0C28, 0x004E0C38, 0x004E0C49, 0x004E0C4F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][0x80];                          // object is 0x65 bytes; the tail and a second object are guards (the object pointer must follow ECX)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    static const uint32_t kOffs[7] = {0x1C, 0x20, 0x24, 0x0F, 0x13, 0x17, 0x5D};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t mask = c.rng.u32();
        for (int k = 0; k < 7; ++k) {
            if (mask & (1u << k)) lab::put32(self, kOffs[k], 0u);
            else if (lab::get32(self, kOffs[k]) == 0u) lab::put32(self, kOffs[k], 0x1000u + 8u * k);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ConstrainedParticleSystem_dtor(self, nullptr); });
    }
}
