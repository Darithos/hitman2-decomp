// Differential test: CBriefingMenu_SetObjectiveCompleted (0x0052FCB0, __thiscall, 1 stack arg, RET 4) against the original, called through lab::EaxThunk (the early exit
// returns the caller's EAX). g_pSysInterface (0x006A8C64) = the SysIf fixture (blk+0x38 = the time compared with this+0x614, slot 64 of its vtable returns the formatter object).
// Mocked: 0x00422270 (scene block, slot 34 writes a scripted ref), 0x00424330 (one of two geometry blocks), 0x004206E0 (RET 16, naked pass-through: entry EAX / AX only / full),
// geometry slot 70 (3 args), formatter slot 66 (__cdecl, 4 args: fills the 0x20-byte buffer), [this+0x6E] slot 144 (2 args: logs the buffer contents, returns the text object),
// text object slot 150 (2 args, naked pass-through: entry EAX / AL only / full; that EAX is the function's result). n is driven over <1, 1..31 and random; obj[1] equal / not equal
// to the current bit; the time above / not above this+0x614. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/ui/CBriefingMenu_SetObjectiveCompleted.cpp"

namespace {
alignas(16) uint8_t T52FCB0_scene[0x40];
alignas(16) uint8_t T52FCB0_geom[2][0x40];
alignas(16) uint8_t T52FCB0_fmt[0x40];
alignas(16) uint8_t T52FCB0_win[0x40];
alignas(16) uint8_t T52FCB0_txt[0x40];
lab::MockVT T52FCB0_svt, T52FCB0_gvt, T52FCB0_fvt, T52FCB0_wvt, T52FCB0_tvt;

uint32_t __fastcall T52FCB0_M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return (uint32_t)(uintptr_t)T52FCB0_scene;
}
uint32_t __fastcall T52FCB0_M34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name, *out);
    *out = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall T52FCB0_M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    return (uint32_t)(uintptr_t)T52FCB0_geom[lab::ret32() & 1];
}
uint32_t __cdecl T52FCB0_H4206E0(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, ecxv, a, b, c, d);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T52FCB0_M4206E0() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call T52FCB0_H4206E0
        add  esp, 24
        ret  16
    }
}
uint32_t __fastcall T52FCB0_M64(void* self, void*) {
    lab::rec(64, self);
    return (uint32_t)(uintptr_t)T52FCB0_fmt;
}
uint32_t __cdecl T52FCB0_M66(void* obj, uint32_t* buf, uint32_t fmt, uint32_t n) {
    lab::rec(66, obj, fmt, n);
    for (int i = 0; i < 8; ++i) buf[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall T52FCB0_M144(void* self, void*, const uint32_t* buf, uint32_t z) {
    lab::rec(144, self, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7], z);
    return (uint32_t)(uintptr_t)T52FCB0_txt;
}
uint32_t __cdecl T52FCB0_H150(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b) {
    lab::rec(150, ecxv, a, b, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T52FCB0_M150() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call T52FCB0_H150
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0052FCB0, 324, CBriefingMenu_SetObjectiveCompleted) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*);
    lab::EaxThunk th(0x0052FCB0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&T52FCB0_M422270);
    cm.mock(0x00424330, (void*)&T52FCB0_M424330);
    cm.mock(0x004206E0, (void*)&T52FCB0_M4206E0);
    cm.sites({0x0052FD24, 0x0052FD55, 0x0052FD82});
    if (!cm.ok()) c.fail("call mock setup failed");
    T52FCB0_svt.set(34, (void*)&T52FCB0_M34);
    T52FCB0_gvt.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);
    T52FCB0_fvt.set(66, (void*)&T52FCB0_M66);
    T52FCB0_wvt.set(144, (void*)&T52FCB0_M144);
    T52FCB0_tvt.set(150, (void*)&T52FCB0_M150);
    alignas(16) uint8_t self[0x620];
    alignas(16) uint32_t obj[2];
    lab::SysIf sys;
    sys.vt.set(64, (void*)&T52FCB0_M64);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(T52FCB0_scene, sizeof T52FCB0_scene);
    sc.add(T52FCB0_geom[0], sizeof T52FCB0_geom[0]);
    sc.add(T52FCB0_geom[1], sizeof T52FCB0_geom[1]);
    sc.add(T52FCB0_fmt, sizeof T52FCB0_fmt);
    sc.add(T52FCB0_win, sizeof T52FCB0_win);
    sc.add(T52FCB0_txt, sizeof T52FCB0_txt);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T52FCB0_scene, sizeof T52FCB0_scene);
        lab::fill(c.rng, T52FCB0_geom[0], sizeof T52FCB0_geom[0]);
        lab::fill(c.rng, T52FCB0_geom[1], sizeof T52FCB0_geom[1]);
        lab::fill(c.rng, T52FCB0_fmt, sizeof T52FCB0_fmt);
        lab::fill(c.rng, T52FCB0_win, sizeof T52FCB0_win);
        lab::fill(c.rng, T52FCB0_txt, sizeof T52FCB0_txt);
        lab::putp(T52FCB0_scene, 0, T52FCB0_svt.slot);
        lab::putp(T52FCB0_geom[0], 0, T52FCB0_gvt.slot);
        lab::putp(T52FCB0_geom[1], 0, T52FCB0_gvt.slot);
        lab::putp(T52FCB0_fmt, 0, T52FCB0_fvt.slot);
        lab::putp(T52FCB0_win, 0, T52FCB0_wvt.slot);
        lab::putp(T52FCB0_txt, 0, T52FCB0_tvt.slot);
        sys.fill(c.rng);
        lab::putp(self, 0x6E, T52FCB0_win);
        // objective number: < 1, 1..31, or random
        const uint32_t pick = c.rng.below(8);
        uint32_t n;
        if (pick == 0) n = 0;
        else if (pick == 1) n = 0u - c.rng.below(3) - 1u;
        else if (pick == 2) n = c.rng.u32();
        else n = 1u + c.rng.below(31);
        obj[0] = n;
        const uint32_t sh = n & 31u;
        const uint32_t f610 = *(uint32_t*)(self + 0x610);
        const int32_t cur = ((int32_t)(f610 & (1u << sh))) >> sh;
        obj[1] = c.rng.below(2) ? (uint32_t)cur : (c.rng.below(2) ? (uint32_t)cur ^ 1u : c.rng.u32());
        // time vs this+0x614
        const int32_t f614 = (int32_t)c.rng.below(0x10000) - 0x8000;
        *(int32_t*)(self + 0x614) = f614;
        const uint32_t tsel = c.rng.below(3);
        *(int32_t*)(sys.blk + 0x38) = tsel == 0 ? f614 : (tsel == 1 ? f614 + 1 + (int32_t)c.rng.below(100) : f614 - 1 - (int32_t)c.rng.below(100));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::CBriefingMenu_SetObjectiveCompleted(self, k, obj); });
    }
}
