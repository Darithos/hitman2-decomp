// Differential test: FUN_005bf8a0 (0x005BF8A0) against the original code (__thiscall, 2 stack arguments, RET 8; this unused).
// g_pSysInterface (0x006A8C64, reached through the .rdata dword 0x006643D8) is the lab::SysIf fixture; its slot 49 is a __fastcall mock that pops
// 2 dwords and logs ECX (the sysinterface object) and both arguments, returning a random EAX (must not reach the result). ECX is a random junk
// pointer (not read). Full EAX compared (= the first argument).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005bf8a0.cpp"

LAB_TEST(0x005BF8A0, 42, FUN_005bf8a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005BF8A0;
    lab::SysIf sys;
    sys.vt.set(49, (void*)&lab::MockU32<0xB0000031u, uint32_t, uint32_t>::fn);
    lab::Scene sc;
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        sys.fill(c.rng);
        void* junk = (void*)(uintptr_t)c.rng.u32();
        const uint32_t ret = c.rng.u32(), a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(junk, ret, a); }, [&] { return h2::impl::FUN_005bf8a0(junk, nullptr, ret, a); });
    }
}
