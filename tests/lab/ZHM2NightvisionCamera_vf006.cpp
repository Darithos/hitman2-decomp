// Differential test: ZHM2NightvisionCamera_vf006 (0x004EF0A0) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h). Full EAX compared.
//   0x00422270  GetSceneCom(ECX = sys+0x98) -> the mock object `com` (its vtable pointer is read before 0x00424300 and its slot 24 called afterwards);  0x00424300 (ECX = sys+0x98, this->0x8) -> random EAX
//   com slot 24 (0x0068C154 = the address of a global, ref, 0x10) RET 12 -> random;  0x00435940 (this, stream) RET 4: AL = 0 in a quarter of the cases (returned unchanged, 32 bits)
//   stream slot 6 (pointer, 4) RET 8: fills the 4 bytes behind the pointer (the three blocks of this);  0x0042BDE0 (stream, &local) RET 4: writes the local int;  0x00424330 (sys+0x98, local) -> random EAX
//   0x004EEE90 (this): a NAKED mock like the original: logs ECX, stores 0x444D0000 at this+0x193 and leaves EAX alone (the original returns (EAX at the call & ~0xFF) | 1 = the 0x00424330 result)
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2NightvisionCamera_vf006.cpp"

namespace {
uint32_t __fastcall M435940(void* self, void*, void* stream) {
    lab::rec(0x00435940, self, stream);
    uint32_t r = lab::ret32();
    if ((lab::ret32() & 3) == 0) r &= 0xFFFFFF00u;
    return r;
}
uint32_t __fastcall M42BDE0(void* stream, void*, uint32_t* dest) {
    lab::rec(0x0042BDE0, stream);                                        // dest is a stack slot: compared by the value written and later passed on
    *dest = lab::ret32();
    return lab::ret32();
}
void __cdecl R4EEE90(void* ecxv) {
    lab::rec(0x004EEE90, ecxv);
    lab::put32(ecxv, 0x193, 0x444D0000u);
}
__declspec(naked) void M4EEE90() {                                       // plain RET, EAX untouched
    __asm {
        push eax
        push ecx
        call R4EEE90
        add  esp, 4
        pop  eax
        ret
    }
}
}

LAB_TEST(0x004EF0A0, 189, ZHM2NightvisionCamera_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EF0A0;
    lab::MockVT vtStream, vtCom;
    vtStream.set(6, (void*)&lab::MockBytesIn<6>::fn);
    vtCom.set(24, (void*)&lab::MockU32<24, const void*, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&lab::MockPtr<0x00422270>::fn);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.mock(0x00435940, (void*)&M435940);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x004EEE90, (void*)&M4EEE90);
    cm.sites({0x004EF0B5, 0x004EF0CD, 0x004EF0E4, 0x004EF12C, 0x004EF141, 0x004EF14E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1E0];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t com[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(com, sizeof com);
    sys.declare(sc);
    lab::g_retPtrs = {com};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, com, sizeof com);
        sys.fill(c.rng);
        lab::putp(stream, 0, vtStream.slot);
        lab::putp(com, 0, vtCom.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2NightvisionCamera_vf006(self, nullptr, stream); });
    }
}
