// Differential test: GetFreeSpriteArraysList (0x004B9C30), __cdecl, no argument. eng = [g_pSysInterface+0x98] (sysif.h pointer fixture); com = 0x00422270(eng) (__thiscall, plain RET, mocked at site
// 0x004B9C3E, returns one of two COM blocks); com.vf34(0x0068AAD0, &local) (slot 34 = 0x88/4, __thiscall with TWO stack arguments, the mock pops 8; it logs the string pointer and the value the
// local had before the call, and stores 0 or a scripted reference into *local); rec = 0x00424330(eng, local) (__thiscall RET 4, mocked at site 0x004B9C70, returns 0 or one of two records);
// local == 0 -> the null-handler pattern `call [0x006A8C88]` (a plain no-argument call: the global holds a mock handler that logs; the INT3 path for a null handler is NOT driven); EAX = 0 when
// rec == 0 else [rec+0x18] (full EAX compared). Globals: g_pSysInterface (read twice, fixture) and 0x006A8C88 (declared as a 4-byte global holding the handler address).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/GetFreeSpriteArraysList.cpp"

namespace {
uint8_t* g_comA = nullptr;
uint8_t* g_comB = nullptr;
uint8_t* g_entA = nullptr;
uint8_t* g_entB = nullptr;
uint32_t __fastcall gfs_M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return (uint32_t)(uintptr_t)((lab::ret32() & 1) ? g_comA : g_comB);
}
uint32_t __fastcall gfs_M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    switch (lab::ret32() % 3) {
        case 0: return 0u;
        case 1: return (uint32_t)(uintptr_t)g_entA;
        default: return (uint32_t)(uintptr_t)g_entB;
    }
}
void __fastcall gfs_M34(void* self, void*, uint32_t str, uint32_t* p) {          // com vtable slot 34: two stack arguments, RET 8
    lab::rec(34, self, str, *p);
    const uint32_t r = lab::ret32();
    *p = (r % 3 == 0) ? 0u : lab::ret32();
}
void __cdecl gfs_handler() { lab::rec(0x006A8C88, nullptr); }
} // namespace

LAB_TEST(0x004B9C30, 106, GetFreeSpriteArraysList) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004B9C30;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&gfs_M422270);
    cm.mock(0x00424330, (void*)&gfs_M424330);
    cm.sites({0x004B9C3E, 0x004B9C70});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT cvt;
    cvt.set(34, (void*)&gfs_M34);
    alignas(16) uint8_t comA[0x40];
    alignas(16) uint8_t comB[0x40];
    alignas(16) uint8_t entA[0x40];
    alignas(16) uint8_t entB[0x40];
    g_comA = comA; g_comB = comB; g_entA = entA; g_entB = entB;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(comA, sizeof comA);
    sc.add(comB, sizeof comB);
    sc.add(entA, sizeof entA);
    sc.add(entB, sizeof entB);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, comA, sizeof comA);
        lab::fill(c.rng, comB, sizeof comB);
        lab::fill(c.rng, entA, sizeof entA);
        lab::fill(c.rng, entB, sizeof entB);
        sys.fill(c.rng);
        lab::putp(comA, 0, cvt.slot);
        lab::putp(comB, 0, cvt.slot);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&gfs_handler);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::GetFreeSpriteArraysList(); });
    }
}
