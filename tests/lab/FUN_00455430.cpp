// Differential test: FUN_00455430 (0x00455430): __fastcall(id ECX, list EDX), plain RET, true register convention; EAX compared in full.
// g_pSysInterface via sysif.h (engine object = sys.engine). 0x00424320 (thiscall, RET 4; site 0x0045543F) is mocked: logs ECX (the engine) and the id, returns 0
// or the object block (flags [obj+0x3C] drawn so that the mask test and the 0xC00 test go both ways). The list lives in one arena block with its dword array:
// count 0..6, end = base + 4*k (k 0..7: below / equal / above the append slot); 1 case in 8 the array base is placed so that the append slot IS list+0x50 (the
// count field): the store then overwrites the count and the `inc` must re-read it.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00455430.cpp"

namespace {
uint8_t* g455430Obj = nullptr;
uint32_t __fastcall t455430_M4320(void* self, void*, uint32_t id) {
    lab::rec(0x00424320, self, id);
    return (lab::ret32() % 5 == 0) ? 0u : (uint32_t)(uintptr_t)g455430Obj;
}
} // namespace

LAB_TEST(0x00455430, 72, FUN_00455430) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x00455430;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&t455430_M4320);
    cm.sites({0x0045543F});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    alignas(16) static uint8_t arena[0x100];
    alignas(16) static uint8_t obj[0x40];
    g455430Obj = obj;
    uint8_t* const list = arena;
    uint8_t* const arr = arena + 0x80;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        uint32_t flags = c.rng.u32();
        if (c.rng.coin()) flags &= ~0x0C00u;
        lab::put32(obj, 0x3C, flags);
        uint32_t mask = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: mask &= ~flags; break;                   // no common bit
            case 1: mask = flags & (1u << c.rng.below(32)); if (!mask) mask = flags & 0x8u; break;
            default: break;
        }
        lab::put32(list, 0x44, mask);
        const uint32_t cnt = c.rng.below(7);
        uint32_t base = (uint32_t)(uintptr_t)arr;
        if (c.rng.below(8) == 0) base = (uint32_t)(uintptr_t)(list + 0x50) - 4u * cnt;
        lab::put32(list, 0x48, base);
        lab::put32(list, 0x50, cnt);
        lab::put32(list, 0x4C, base + 4u * c.rng.below(8));
        const uint32_t id = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(id, (uint32_t)(uintptr_t)list); },
                  [&] { return h2::impl::FUN_00455430(id, (uint32_t)(uintptr_t)list); });
    }
}
