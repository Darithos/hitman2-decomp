// Differential test: ZSaveGame_AddSafePointer (0x0042B070) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h): +0x98 = the engine object whose dword at +0x1C47
// (unaligned) and +0x40 are the bases of two memory regions (each base points into a mock block `regN` whose header dword at base-8 holds the size in its low 29 bits and junk above), and
// whose +0x18A0 -> +0x18 is a `holder` with mock slots 5 (AL result) and 4 (NAKED: sometimes returns its entry EAX = the sys pointer, like a real method that writes no EAX). Mocked: the
// direct calls 0x0041C1B0 / 0x0041C1C0 (random results: the stream offset is p minus that result), this slots 3 (the stream writer, RET 4; its second result is returned). The holder
// mock slot 5 sometimes switches g_pSysInterface to a second block with another holder (the original re-reads the whole chain for the second holder call and loads EAX from the global).
// Bases that are 0 or garbage-high are used only where the original does not dereference them (the header is read only when p >= base and base != 0).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZSaveGame_AddSafePointer.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* blk2 = nullptr;
    void apply(uint32_t r) { if (r & 1) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2); }
} g_ch;

template <unsigned V> struct HolderM {
    static uint32_t __fastcall m5(void* s, void*, uint32_t p) {                // RET 4, only AL is tested
        lab::rec(5 + V * 0x1000, s, p);
        g_ch.apply(lab::ret32() & lab::ret32());
        const uint32_t r = lab::ret32();
        return (lab::ret32() & 0xFFFFFF00u) | ((r & 1) ? ((r >> 8) | 1u) & 0xFFu : 0u);
    }
};
uint32_t __cdecl H4(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t p) {
    lab::rec(id, ecxv, p);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                            // returns without writing EAX (the sys pointer)
    return lab::ret32();
}
__declspec(naked) void M4a() {                                                 // __thiscall, 1 stack arg, RET 4: H4(ecx, eax, id, arg)
    __asm {
        push dword ptr [esp + 4]
        push 4
        push eax
        push ecx
        call H4
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M4b() {
    __asm {
        push dword ptr [esp + 4]
        push 0x1004
        push eax
        push ecx
        call H4
        add  esp, 16
        ret  4
    }
}
uint32_t __fastcall M3(void* s, void*, uint32_t a) { lab::rec(3, s, a); return lab::ret32(); }                 // ZSaveGame_Add (RET 4)
} // namespace

LAB_TEST(0x0042B070, 212, ZSaveGame_AddSafePointer) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                            // EAX = the result of the last vf3 call
    const Fn original = (Fn)0x0042B070;
    lab::CallMocks cm;
    cm.mock(0x0041C1B0, (void*)&lab::MockU32<0x0041C1B0>::fn);
    cm.mock(0x0041C1C0, (void*)&lab::MockU32<0x0041C1C0>::fn);
    cm.sites({0x0042B0BE, 0x0042B0E8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSave, vtH1, vtH2;
    vtSave.set(3, (void*)&M3);
    vtH1.set(5, (void*)&HolderM<0>::m5); vtH1.set(4, (void*)&M4a);
    vtH2.set(5, (void*)&HolderM<1>::m5); vtH2.set(4, (void*)&M4b);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t reg1[0x200], reg2[0x200];
    alignas(16) uint8_t mgr1[0x40], holder1[0x40], mgr2[0x40], holder2[0x40];
    alignas(16) uint8_t blk2[0x1A00];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reg1, sizeof reg1); sc.add(reg2, sizeof reg2);
    sc.add(mgr1, sizeof mgr1); sc.add(holder1, sizeof holder1); sc.add(mgr2, sizeof mgr2); sc.add(holder2, sizeof holder2);
    sc.add(blk2, sizeof blk2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.blk2 = blk2;
    auto garbageHigh = [&] { return 0xFFFFFFE0u | (c.rng.u32() & 0x1Fu); };
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reg1, sizeof reg1); lab::fill(c.rng, reg2, sizeof reg2);
        lab::fill(c.rng, mgr1, sizeof mgr1); lab::fill(c.rng, holder1, sizeof holder1); lab::fill(c.rng, mgr2, sizeof mgr2); lab::fill(c.rng, holder2, sizeof holder2);
        lab::fill(c.rng, blk2, sizeof blk2);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSave.slot);
        lab::putp(sys.blk, 0x18A0, mgr1); lab::putp(mgr1, 0x18, holder1); lab::putp(holder1, 0, vtH1.slot);
        lab::putp(blk2, 0x18A0, mgr2);    lab::putp(mgr2, 0x18, holder2);    lab::putp(holder2, 0, vtH2.slot);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);               // a mock may have switched the global to blk2 in the previous case
        const uint32_t size1 = 4 + c.rng.below(0x80), size2 = 4 + c.rng.below(0x80);
        const uint32_t R1 = (uint32_t)(uintptr_t)reg1 + 0x20, R2 = (uint32_t)(uintptr_t)reg2 + 0x20;
        lab::put32(reg1, 0x20 - 8, (c.rng.u32() & 0xE0000000u) | size1);           // header: size in the low 29 bits, junk above
        lab::put32(reg2, 0x20 - 8, (c.rng.u32() & 0xE0000000u) | size2);
        uint32_t base1 = 0, base2 = 0, p = 0;
        auto anyBase = [&](uint32_t R) { switch (c.rng.below(3)) { case 0: return 0u; case 1: return R; default: return garbageHigh(); } };
        switch (c.rng.below(8)) {
            case 0: p = 0; base1 = anyBase(R1); base2 = anyBase(R2); break;                                                       // null pointer
            case 1: base1 = R1; p = R1 + c.rng.below(size1); base2 = anyBase(R2); break;                                          // region 1 hit
            case 2: { base1 = R1; const uint32_t k = c.rng.below(4); p = k == 0 ? R1 + size1 : k == 1 ? R1 - 1 : k == 2 ? R1 + size1 - 1 : R1;
                      base2 = anyBase(R2); if (c.rng.coin() && k < 2) { base2 = R2; } break; }                                    // region 1 edges (a miss falls through to region 2)
            case 3: base1 = (c.rng.coin()) ? 0u : garbageHigh(); base2 = R2; p = R2 + c.rng.below(size2); if (base1 == 0xFFFFFFE0u) p = R2; break;   // region 2 hit, region 1 unusable
            case 4: { base1 = c.rng.coin() ? R1 : 0u; base2 = R2; const uint32_t k = c.rng.below(4); p = k == 0 ? R2 + size2 : k == 1 ? R2 - 1 : k == 2 ? R2 + size2 - 1 : R2; break; }   // region 2 edges
            case 5: base1 = R1; base2 = R2; p = R1 + size1 + 4 + c.rng.below(0x40); break;                                       // between / beyond both regions
            case 6: base1 = anyBase(R1); base2 = anyBase(R2); p = 1 + c.rng.below(0xFFFFFF00u); break;                           // random pointer
            default: base1 = 0; base2 = 0; p = (uint32_t)(uintptr_t)self + c.rng.below(0x40); break;                              // neither region: the holder decides
        }
        lab::put32(sys.engine, 0x1C47, base1);
        lab::put32(sys.engine, 0x40, base2);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::ZSaveGame_AddSafePointer(self, nullptr, p); });
    }
}
