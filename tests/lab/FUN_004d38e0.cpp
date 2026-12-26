// Differential test: FUN_004d38e0 (0x004D38E0, __thiscall, RET 8; the first stack argument is never read, the second is the stream). Mocked: 0x005C1630 (site 4D38E9, __thiscall on the stream, no stack argument: returns the
// pointer to a test string of random length 0..0x60, NUL-terminated), 0x004DFA10 (site 4D38FC, __cdecl allocator, ONE argument = strlen+1 (logged), returns a test buffer), 0x004206E0 (site 4D3931,
// RET 0x10, four stack arguments, full-32-bit random result: low word stored at this+0x76). The owner [this+0x6E] has a mock vtable: slot 48 (one argument) is a NAKED pass-through that enters with
// EAX = the 0x004206E0 result and sometimes returns it unchanged / only AL replaced / all of EAX. The copied string (written through the allocator's buffer) is compared as post-state.
// Global fixture: g_pSysInterface 0x006A8C64 (sysif.h) and the dword global 0x0068B60C (input).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d38e0.cpp"

namespace {
alignas(16) uint8_t g_src[0x100], g_dst[0x100];
uint32_t __fastcall stf_38e0_M5C1630(void* ecxv, void*) {
    lab::rec(0x005C1630, ecxv);
    lab::ret32();
    return reinterpret_cast<uint32_t>(g_src);
}
uint32_t __cdecl stf_38e0_M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    lab::ret32();
    return reinterpret_cast<uint32_t>(g_dst);
}
uint32_t __cdecl stf_38e0_H48(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(48, ecxv, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void stf_38e0_M48() { __asm { push dword ptr [esp + 4]
                                                push eax
                                                push ecx
                                                call stf_38e0_H48
                                                add  esp, 12
                                                ret  4 } }
} // namespace

LAB_TEST(0x004D38E0, 109, FUN_004d38e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D38E0;
    lab::CallMocks cm;
    cm.mock(0x005C1630, (void*)&stf_38e0_M5C1630);
    cm.mock(0x004DFA10, (void*)&stf_38e0_M4DFA10);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004D38E9, 0x004D38FC, 0x004D3931});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT ownerVt;
    ownerVt.set(48, (void*)&stf_38e0_M48);
    alignas(16) uint8_t self[0x100], stream[0x20], owner[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(owner, sizeof owner);
    sc.add(g_src, sizeof g_src);
    sc.add(g_dst, sizeof g_dst);
    sc.global(0x0068B60C, 4);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, g_src, sizeof g_src);
        lab::fill(c.rng, g_dst, sizeof g_dst);
        for (int k = 0; k < 0x100; ++k) if (g_src[k] == 0) g_src[k] = 1;      // random bytes without NUL, then the terminator at a scripted position
        const uint32_t len = (i % 7 == 0) ? 0u : c.rng.u32() % 0x61u;
        g_src[len] = 0;
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(owner, 0, ownerVt.slot);
        lab::putp(self, 0x6E, owner);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, stream); }, [&] { return h2::impl::FUN_004d38e0(self, nullptr, a1, stream); });
    }
}
