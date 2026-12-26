// Differential test: FUN_005314e0 (0x005314E0, __thiscall, four stack arguments (the first is unused), RET 0x10) against the original. Direct callees mocked: 0x0042C0E0 (ECX = the stream object
// `src`, one argument = this+8, which the mock fills with a random dword; at 0x005314FD), 0x0042BDE0 (ECX = src, one argument = the address of the local dword, which the mock fills; the pointer itself
// is a stack address and is not logged; at 0x00531517) and 0x00424330 (thiscall on [g_pSysInterface+0x98], one argument, full EAX result; at 0x0053152D). g_pSysInterface is the sysif.h fixture.
// The object block (stores to this+0..+0x1C) is compared as object memory; EAX = this in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005314e0.cpp"

namespace {
uint32_t __fastcall st_m1(void* ecx, void*, uint32_t* out) { lab::rec(0x0042C0E0u, ecx); *out = lab::ret32(); return lab::ret32(); }
uint32_t __fastcall st_m2(void* ecx, void*, uint32_t* out) { lab::rec(0x0042BDE0u, ecx); *out = lab::ret32(); return lab::ret32(); }
} // namespace

LAB_TEST(0x005314E0, 99, FUN_005314e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, void*);
    const Fn original = (Fn)0x005314E0;
    lab::CallMocks cm;
    cm.mock(0x0042C0E0, (void*)&st_m1);
    cm.mock(0x0042BDE0, (void*)&st_m2);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x005314FD, 0x00531517, 0x0053152D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        void* const src = (void*)(uintptr_t)(0x1000u + (c.rng.u32() & 0xFFFF0u));           // only passed on as ECX
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, src); }, [&] { return h2::impl::FUN_005314e0(self, nullptr, a1, a2, a3, src); });
    }
}
