// Differential test: ZTRACKLNKHM2_ctor (0x005092B0) against the original code (RET 0xC; MSVC 6 EH frame; g_pSysInterface; two byte globals written).
//
// The base constructor 0x004635A0 (__thiscall, 3 stack args), the sub-object initialiser 0x00503C40 (__thiscall, no args) and the ten 0x004206E0 calls (RegisterZMsg: __thiscall on g_pSysInterface->0x98,
// four stack args (name, 0, file, line), RET 16) are mocked: the 0x004206E0 mock logs every argument and returns a full EAX with random junk in bits 16..31 (only AX is stored by the function: the
// stored word at each of the ten offsets and the neighbouring bytes show a wrong width or a wrong offset). The base-constructor mock scribbles over every field the ctor later overwrites (so the stores
// and their order after the call are proven) and over the neighbours of the byte fields. The object arena is 0x900 bytes of random data; the globals 0x006AFB6D / 0x006AFB6E (written as bytes) are
// declared as one 2-byte fixture and randomised. EAX must be `this` (full compare).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_ctor.cpp"

namespace {
uint32_t __fastcall M4635A0(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004635A0u, self, a1, a2, a3);
    uint8_t* p = (uint8_t*)self;
    for (uint32_t off = 0x6CA; off < 0x6CA + 0x30; off += 4) lab::put32(p, off, lab::ret32());
    for (uint32_t off : {0x00u, 0x54u, 0x417u, 0x41Bu, 0x42Bu, 0x752u, 0x762u, 0x76Au, 0x76Eu, 0x772u, 0x776u, 0x7A3u, 0x7A5u, 0x7A9u}) lab::put32(p, off, lab::ret32());
    for (uint32_t off = 0x730; off < 0x748; off += 4) lab::put32(p, off, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M503C40(void* sub, void*) {
    lab::rec(0x00503C40u, sub);
    return lab::ret32();
}
uint32_t __fastcall M4206E0(void* eng, void*, uint32_t name, uint32_t zero, uint32_t file, uint32_t line) {
    lab::rec(0x004206E0u, eng, name, zero, file, line);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005092B0, 719, ZTRACKLNKHM2_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);          // RET 0xC
    const Fn original = (Fn)0x005092B0;
    lab::CallMocks cm;
    cm.mock(0x004635A0, (void*)&M4635A0);
    cm.mock(0x00503C40, (void*)&M503C40);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x005092E1, 0x0050937C, 0x005093AB, 0x005093D0, 0x005093F5, 0x00509419, 0x0050943E, 0x00509463, 0x00509487, 0x005094AC, 0x005094D1, 0x005094F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t arena[0x900];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.global(0x006AFB6D, 2);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        uint8_t* const self = arena + (i % 7 == 0 ? 1 : 0) + (i % 5 == 0 ? 2 : 0);          // aligned and unaligned `this`
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZTRACKLNKHM2_ctor(self, nullptr, a1, a2, a3); });
    }
}
