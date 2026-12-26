// Differential test: FUN_00408a60 (0x00408A60, __thiscall, no stack arguments, plain RET) against the original code. EAX compared in full.
// Globals: g_pSysInterface 0x006A8C64 (lab::SysIf; byte [+0x61] zero / non-zero) and the controller pointer 0x006A8C68 (a mock object, declared with globalPtr).
// Mocks: the controller's vf13 (+0x34, no argument) is NAKED: logs ECX and its entry EAX (must be the g_pSysInterface value) and returns its entry EAX (callee-EAX rule), or
// a value with AL = 0 / AL != 0 and random upper bits; vf12 (+0x30, no argument) returns the record block or null; 0x00409150 (__stdcall(name), RET 4, reads no ECX: logs the
// name pointer, returns a block whose dword 0 points at the output buffer); _ftol 0x005A145C (NAKED: pops ST0 like the real one, logs the double, returns a scripted value).
// The output slot index [this+0x1324] is 0..0x100 (the buffer is 0x180 bytes, scene-compared).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00408a60.cpp"

namespace {
uint8_t* a6_rec = nullptr;
uint8_t* a6_slot = nullptr;
uint32_t __cdecl a6_V13H(uint32_t ecxIn, uint32_t eaxIn) {
    lab::rec(13u, (void*)(uintptr_t)ecxIn, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32() | 1u;
    }
}
__declspec(naked) void a6_V13() { __asm { push eax
                                          push ecx
                                          call a6_V13H
                                          add  esp, 8
                                          ret } }
uint32_t __fastcall a6_V12(void* self, void*) { lab::rec(12u, self); return (lab::ret32() % 5 == 0) ? 0u : (uint32_t)(uintptr_t)a6_rec; }
uint32_t __stdcall a6_9150(uint32_t name) { lab::rec(0x00409150u, nullptr, name); return (uint32_t)(uintptr_t)a6_slot; }
uint32_t __cdecl a6_FtolH(uint32_t lo, uint32_t hi) { lab::rec(0x005A145Cu, nullptr, lo, hi); return lab::ret32(); }
__declspec(naked) void a6_Ftol() { __asm { sub  esp, 8
                                           fstp qword ptr [esp]
                                           call a6_FtolH
                                           add  esp, 8
                                           ret } }
uint32_t a6_fb(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
}

LAB_TEST(0x00408A60, 759, FUN_00408a60) {
    lab::CallMocks cm;
    cm.mock(0x00409150, (void*)&a6_9150);
    cm.mock(0x005A145C, (void*)&a6_Ftol);
    cm.sites({0x00408A8F, 0x00408AD3, 0x00408AE5, 0x00408AF7, 0x00408B09, 0x00408B1B, 0x00408B2D, 0x00408B3F, 0x00408B51, 0x00408B63});
    if (!cm.ok()) c.fail("call mock setup failed");
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00408A60;
    lab::MockVT vt;
    vt.set(13, (void*)&a6_V13);
    vt.set(12, (void*)&a6_V12);
    static lab::SysIf sys;
    static uint8_t self[0x1330];
    alignas(16) static uint8_t OBJ[0x20], REC[0x80], SLOT[0x10], BUF[0x180];
    a6_rec = REC; a6_slot = SLOT;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(REC, sizeof REC);
    sc.add(SLOT, sizeof SLOT);
    sc.add(BUF, sizeof BUF);
    sys.declare(sc);
    sc.globalPtr(0x006A8C68, OBJ, sizeof OBJ);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self + 0x1300, 0x30);
        lab::fill(c.rng, OBJ, sizeof OBJ);
        lab::fill(c.rng, REC, sizeof REC);
        lab::fill(c.rng, SLOT, sizeof SLOT);
        lab::fill(c.rng, BUF, sizeof BUF);
        sys.fill(c.rng);
        sys.blk[0x61] = (c.rng.below(6) == 0) ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::putp(OBJ, 0, vt.slot);
        lab::putp(SLOT, 0, BUF);
        lab::put32(self, 0x1324, c.rng.below(0x101));
        for (int k = 0; k < 9; ++k) lab::put32(REC, 0xC + 4 * k, a6_fb(c.rng.f(-300.0f, 300.0f)));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00408a60(self, nullptr); });
    }
}
