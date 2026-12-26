// Differential test: ZHITMAN2_vf394 (0x0051F200) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h; sys+0x38 is the compared tick, sys+0x193C is WRITTEN, sys+0x189C holds
// an object or null, sys+0x98 the engine object). The FULL EAX is compared; the original is called through an EaxThunk (entry EAX is returned on the first early exit).
//   exits: this+0xD87 == 0 (entry EAX & ~0xFF); sys+0x38 <= this+0xD88 (signed, incl. 0x80000000 vs 1: the sys pointer); this+0xD8C != 0 (that dword); the main path (0x004242C0 result, or 0).
//   this slots 258 (0), 71 (c91, r1, b), 336 (0x0068F92C: NAKED pass-through mock, returns its ENTRY EAX = the vtable pointer in a third of the cases) ; obj189c slot 71 (2) ; com slot 34 (0x00686370, &local: writes the local)
//   entity slot 72 (e, r2, 0); 0x004206E0 (ECX = engine, 4 args, RET 16, random full EAX) twice; 0x00422270 -> com; 0x00424330 -> the entity or null; 0x004242C0 (ECX = engine, r) -> a block or 0.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf394.cpp"

namespace {
uint32_t __cdecl H336(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(336, ecxv, a[0]);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();
    }
}
__declspec(naked) void M336() {                                                // __thiscall, 1 stack arg (RET 4): H336(ecx, eax, &args)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H336
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall S34(void* self, void*, const void* name, uint32_t* out) {
    lab::rec(34, self, name);
    *out = lab::ret32();
    return lab::ret32();
}
uint8_t* g_com = nullptr;
uint8_t* g_tgt = nullptr;
uint32_t __fastcall M422270(void* self, void*) { lab::rec(0x00422270, self); return (uint32_t)(uintptr_t)g_com; }
uint32_t __fastcall M4242C0(void* self, void*, uint32_t r) {
    lab::rec(0x004242C0, self, r);
    return (lab::ret32() & 3) ? (uint32_t)(uintptr_t)g_tgt : 0u;
}
}

LAB_TEST(0x0051F200, 339, ZHITMAN2_vf394) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0051F200);
    const Fn original = th.as<Fn>();
    typedef uint32_t U;
    lab::MockVT vtSelf, vtObj, vtCom, vtEnt;
    vtSelf.set(258, (void*)&lab::MockU32<258, U>::fn);
    vtSelf.set(71, (void*)&lab::MockU32<71, U, U, U>::fn);
    vtSelf.set(336, (void*)&M336);
    vtObj.set(71, (void*)&lab::MockU32<71, U>::fn);
    vtCom.set(34, (void*)&S34);
    vtEnt.set(72, (void*)&lab::MockU32<72, U, U, U>::fn);
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, const void*, U, const void*, U>::fn);
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, U>::fn);
    cm.mock(0x004242C0, (void*)&M4242C0);
    cm.sites({0x0051F268, 0x0051F2B4, 0x0051F2E5, 0x0051F309, 0x0051F342});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xE00];
    alignas(16) uint8_t obj189c[0x40];
    alignas(16) uint8_t com[0x40];
    alignas(16) uint8_t entity[0x40];
    alignas(16) uint8_t tgt[0x80];
    g_com = com; g_tgt = tgt;
    lab::g_retPtrs = {entity, nullptr};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj189c, sizeof obj189c);
    sc.add(com, sizeof com);
    sc.add(entity, sizeof entity);
    sc.add(tgt, sizeof tgt);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj189c, sizeof obj189c);
        lab::fill(c.rng, com, sizeof com);
        lab::fill(c.rng, entity, sizeof entity);
        lab::fill(c.rng, tgt, sizeof tgt);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(obj189c, 0, vtObj.slot);
        lab::putp(com, 0, vtCom.slot);
        lab::putp(entity, 0, vtEnt.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) ? (const void*)obj189c : nullptr);
        if (c.rng.below(6) == 0) self[0xD87] = 0; else if (self[0xD87] == 0) self[0xD87] = 1;
        if (c.rng.below(3) == 0) lab::put32(self, 0xD8C, 0);                      // the "not yet created" case (main path), else a random non-zero dword (early exit) most of the time
        else if (lab::get32(self, 0xD8C) == 0) lab::put32(self, 0xD8C, 1);
        if (c.rng.below(4) != 0) lab::put32(self, 0xD8C, 0);                      // mostly the main path
        const uint32_t d88 = lab::get32(self, 0xD88);
        switch (c.rng.below(7)) {                                                  // the signed compare sys+0x38 <= this+0xD88
            case 0: lab::put32(sys.blk, 0x38, d88); break;                          // equal: exits
            case 1: lab::put32(sys.blk, 0x38, d88 - 1u); break;                     // less: exits
            case 2: lab::put32(sys.blk, 0x38, d88 + 1u); break;                     // greater: main path (unless d88 + 1 wraps)
            case 3: lab::put32(self, 0xD88, 1u); lab::put32(sys.blk, 0x38, 0x80000000u); break;   // signed less, unsigned greater: exits
            case 4: lab::put32(self, 0xD88, 0x80000000u); lab::put32(sys.blk, 0x38, 1u); break;    // signed greater, unsigned less: main path
            default: lab::put32(self, 0xD88, 0u); lab::put32(sys.blk, 0x38, 1u + c.rng.below(100000)); break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf394(self, k); });
    }
}
