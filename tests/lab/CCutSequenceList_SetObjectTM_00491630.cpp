// Differential test: CCutSequenceList_SetObjectTM_00491630 (0x00491630, __thiscall, two stack arguments, RET 8) against the original code. Direct callees (mocked, all __thiscall):
// 0x00424320 (RET 4, sites 0x00491648 / 0x004916B3, random full EAX = the "geom" pointer, only passed on as ECX), 0x005BD0E0 (RET 8, GetRootTM: fills mat (36 bytes) and pos (12 bytes) through its
// two pointer arguments), 0x005BCC90 / 0x005BCC70 (RET 4: fill mat / pos), 0x005BCED0 (RET 8: logs the CONTENTS of mat and pos, then rewrites mat), 0x004916F0 (RET 0xC: logs the contents of
// mat and pos through its pointers, returns a random full EAX). No stack address is ever logged; the buffers' contents carry the data flow. this+0xAA is zero in half of the cases.
// Global g_pSysInterface (lab::SysIf) holds the engine object at +0x98.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CCutSequenceList_SetObjectTM_00491630.cpp"

namespace {
uint32_t* syb_1630_p(uint32_t v) { return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(v)); }
void syb_1630_fill(uint32_t* p, unsigned n) { for (unsigned i = 0; i < n; ++i) p[i] = lab::ret32(); }
void syb_1630_dump(const uint32_t* p, unsigned n) { for (unsigned i = 0; i < n; ++i) lab::rec(0xD0 + i, nullptr, p[i]); }
uint32_t __fastcall syb_1630_RootTM(void* self, void*, uint32_t mat, uint32_t pos) { lab::rec(0x005BD0E0, self); syb_1630_fill(syb_1630_p(mat), 9); syb_1630_fill(syb_1630_p(pos), 3); return lab::ret32(); }
uint32_t __fastcall syb_1630_GetMat(void* self, void*, uint32_t mat) { lab::rec(0x005BCC90, self); syb_1630_fill(syb_1630_p(mat), 9); return lab::ret32(); }
uint32_t __fastcall syb_1630_GetPos(void* self, void*, uint32_t pos) { lab::rec(0x005BCC70, self); syb_1630_fill(syb_1630_p(pos), 3); return lab::ret32(); }
uint32_t __fastcall syb_1630_Xform(void* self, void*, uint32_t mat, uint32_t pos) { lab::rec(0x005BCED0, self); syb_1630_dump(syb_1630_p(mat), 9); syb_1630_dump(syb_1630_p(pos), 3); syb_1630_fill(syb_1630_p(mat), 9); return lab::ret32(); }
uint32_t __fastcall syb_1630_Set(void* self, void*, uint32_t a0, uint32_t mat, uint32_t pos) { lab::rec(0x004916F0, self, a0); syb_1630_dump(syb_1630_p(mat), 9); syb_1630_dump(syb_1630_p(pos), 3); return lab::ret32(); }
} // namespace

LAB_TEST(0x00491630, 183, CCutSequenceList_SetObjectTM_00491630) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00491630;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&lab::MockU32<0x00424320, uint32_t>::fn);
    cm.mock(0x005BD0E0, (void*)&syb_1630_RootTM);
    cm.mock(0x005BCC90, (void*)&syb_1630_GetMat);
    cm.mock(0x005BCC70, (void*)&syb_1630_GetPos);
    cm.mock(0x005BCED0, (void*)&syb_1630_Xform);
    cm.mock(0x004916F0, (void*)&syb_1630_Set);
    cm.sites({0x00491648, 0x00491665, 0x0049167B, 0x0049168F, 0x0049169B, 0x004916B3, 0x004916C4, 0x004916DA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(2) == 0) lab::put32(self, 0xAA, 0);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1); }, [&] { return h2::impl::CCutSequenceList_SetObjectTM_00491630(self, nullptr, a0, a1); });
    }
}
