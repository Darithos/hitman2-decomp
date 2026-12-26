// Differential test: ZItemSpawn_TimeUpdate (0x0049D870) against the original code. Plain RET, `this` unused. g_pSysInterface (0x006A8C64, tests/lab/sysif.h) holds at +0x170C an object
// pointer (null in a quarter of the cases: EAX = the pointer loaded from the global) whose virtual slot 33 (RET 4: the argument 0) is a NAKED EAX pass-through (logs ECX, its entry EAX
// = the sys pointer, the argument; sometimes returns the entry EAX unchanged, sometimes only AL, sometimes a full random EAX) and which re-points sys+0x98 (the engine object) at a second block,
// so a reimplementation that read the engine pointer before the call differs. The direct call 0x00424330 (GeomRefToPtr: __thiscall, 1 argument, RET 4) is mocked (logs ECX + argument,
// random full EAX). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemSpawn_TimeUpdate.cpp"

namespace {
uint8_t* g_sysBlk = nullptr;
uint8_t* g_engine2 = nullptr;
uint32_t __cdecl H33(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(33, self, eaxIn, a[0]);
    const uint32_t r = lab::ret32();
    if (r & 4) lab::putp(g_sysBlk, 0x98, g_engine2);
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M33() {              // __thiscall, one stack argument (RET 4)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H33
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0049D870, 43, ZItemSpawn_TimeUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0049D870;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0049D895});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT ovt;
    ovt.set(33, (void*)&M33);
    alignas(16) uint8_t obj[0x40], engine2[0x2000], self[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_sysBlk = sys.blk;
    g_engine2 = engine2;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(obj, 0, ovt.slot);
        lab::putp(sys.blk, 0x170C, (c.rng.below(4) == 0) ? nullptr : static_cast<void*>(obj));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemSpawn_TimeUpdate(self, nullptr); });
    }
}
