// Differential test: ZBaseGeom_MakeInactive (0x005BB160, __thiscall, no stack argument, plain RET) against the original. Every direct callee is mocked at its call site with the
// arity of its own RET n (005BAD80 RET 4, 005BBFA0 RET 8, 005BDA20 RET 0, 005BB0F0 RET 0, 005BA940 RET 4, 005BA8E0 RET 4, 005BB120 RET 4, the recursive 005BB160 RET 0), all
// __thiscall mocks that log ECX. Scripted side effects: 005BAD80 decrements the room list's count byte [list+0x1C] (the FreeRoomList loop ends only through it, rule (z));
// 005BBFA0 (SetControl) sometimes flips bit 0x40000 of [this+0x3C] so the re-read after it matters. 005BB0F0 returns the list block or null, 005BDA20 / container vf9 return a
// container block or null (so the container walk ends). AL-tested results (vf115, vf188, vf189, 005BA940) come from MockBool (AL 0 / 1, random upper bits).
// Virtual slots: extra geom vf10 (1 arg), container vf115 (1), vf188 (0), vf189 (0), vf9 (0, pointer), vf193 (1), room vf210 (1), and the engine-object helper at
// [[g_pSysInterface+0x98]+4] vf21 (1); g_pSysInterface is reached through the .rdata cell 0x006643D8 (it holds 0x006A8C64) and declared with lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBaseGeom_MakeInactive.cpp"

namespace {
uint8_t* gMiList = nullptr;
uint8_t* gMiCont[2] = {nullptr, nullptr};

uint32_t __fastcall MiAD80(void* self, void*, uint32_t a) {
    lab::rec(0x005BAD80, self, a);
    if (gMiList && gMiList[0x1C] != 0) gMiList[0x1C]--;
    return lab::ret32();
}
uint32_t __fastcall MiBFA0(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005BBFA0, self, a, b);
    if (lab::ret32() & 1) lab::put32(self, 0x3C, lab::get32(self, 0x3C) ^ 0x40000u);
    return lab::ret32();
}
void* __fastcall MiB0F0(void* self, void*) {
    lab::rec(0x005BB0F0, self);
    return (lab::ret32() % 3 == 0) ? nullptr : gMiList;
}
void* MiPickCont() {
    const uint32_t r = lab::ret32() % 3;
    return r == 2 ? nullptr : gMiCont[r];
}
void* __fastcall MiDA20(void* self, void*) {
    lab::rec(0x005BDA20, self);
    return MiPickCont();
}
void* __fastcall MiVf9(void* self, void*) {
    lab::rec(9, self);
    return MiPickCont();
}
} // namespace

LAB_TEST(0x005BB160, 417, ZBaseGeom_MakeInactive) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BB160;
    lab::CallMocks cm;
    cm.mock(0x005BAD80, (void*)&MiAD80);
    cm.mock(0x005BBFA0, (void*)&MiBFA0);
    cm.mock(0x005BDA20, (void*)&MiDA20);
    cm.mock(0x005BB0F0, (void*)&MiB0F0);
    cm.mock(0x005BA940, (void*)&lab::MockBool<0x005BA940, uint32_t>::fn);
    cm.mock(0x005BA8E0, (void*)&lab::MockU32<0x005BA8E0, uint32_t>::fn);
    cm.mock(0x005BB120, (void*)&lab::MockU32<0x005BB120, uint32_t>::fn);
    cm.mock(0x005BB160, (void*)&lab::MockU32<0x005BB160>::fn);
    cm.sites({0x005BB176, 0x005BB184, 0x005BB1E4, 0x005BB246, 0x005BB262, 0x005BB26E, 0x005BB275, 0x005BB281, 0x005BB288, 0x005BB29B, 0x005BB2C2, 0x005BB2F2});
    if (!cm.ok()) { c.fail("callmock setup"); return; }

    lab::MockVT vtE, vtS, vtR, vtX;
    vtE.set(10, (void*)&lab::MockU32<10, uint32_t>::fn);
    vtS.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtS.set(188, (void*)&lab::MockBool<188>::fn);
    vtS.set(189, (void*)&lab::MockBool<189>::fn);
    vtS.set(9, (void*)&MiVf9);
    vtS.set(193, (void*)&lab::MockU32<193, uint32_t>::fn);
    vtR.set(210, (void*)&lab::MockU32<210, uint32_t>::fn);
    vtX.set(21, (void*)&lab::MockU32<21, uint32_t>::fn);

    alignas(16) uint8_t self[0x80], a0[0x60], a1[0x60], a2[0x60], s0[0x20], s1[0x20], cls[0x40], list[0x20], room[0x10], xobj[0x10];
    alignas(16) uint8_t ext[0x60], clsE[0x40], ch0[0x70], ch1[0x70];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(a0, sizeof a0); sc.add(a1, sizeof a1); sc.add(a2, sizeof a2);
    sc.add(s0, sizeof s0); sc.add(s1, sizeof s1); sc.add(cls, sizeof cls); sc.add(list, sizeof list);
    sc.add(room, sizeof room); sc.add(xobj, sizeof xobj); sc.add(ext, sizeof ext); sc.add(clsE, sizeof clsE);
    sc.add(ch0, sizeof ch0); sc.add(ch1, sizeof ch1);
    sys.declare(sc);
    gMiList = list; gMiCont[0] = s0; gMiCont[1] = s1;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, a0, sizeof a0); lab::fill(c.rng, a1, sizeof a1); lab::fill(c.rng, a2, sizeof a2);
        lab::fill(c.rng, s0, sizeof s0); lab::fill(c.rng, s1, sizeof s1); lab::fill(c.rng, cls, sizeof cls); lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, room, sizeof room); lab::fill(c.rng, xobj, sizeof xobj); lab::fill(c.rng, ext, sizeof ext); lab::fill(c.rng, clsE, sizeof clsE);
        lab::fill(c.rng, ch0, sizeof ch0); lab::fill(c.rng, ch1, sizeof ch1);
        sys.fill(c.rng);
        lab::putp(sys.engine, 4, xobj);
        lab::putp(xobj, 0, vtX.slot);
        // this
        uint32_t ctl = c.rng.u32();
        if (c.rng.below(5) != 0) ctl &= ~0x400u;
        if (c.rng.below(4) != 0) ctl |= 0x40000u;
        if (c.rng.below(4) == 0) ctl &= ~0xFFu;
        lab::put32(self, 0x3C, ctl);
        lab::putp(self, 0x54, c.rng.below(4) == 0 ? nullptr : (void*)ext);
        if (c.rng.below(4) == 0) lab::put32(self, 0x64, 0);
        lab::putp(self, 0x50, (void*)a0);                                         // [this+0x50] == 0 is the original's page-0 read of [8] (not driven)
        lab::putp(a0, 0x54, a1);
        lab::putp(a1, 8, a2);
        lab::putp(a2, 0x54, c.rng.below(3) == 0 ? nullptr : (void*)s0);
        lab::putp(s0, 0, vtS.slot); lab::putp(s1, 0, vtS.slot);
        lab::putp(s0, 0xC, cls); lab::putp(s1, 0xC, cls);
        lab::put32(cls, 0x23, c.rng.u32() ^ (c.rng.below(2) ? 0x100000u : 0u));
        // room list
        list[0x1C] = (uint8_t)c.rng.below(5);
        lab::putp(list, 0, room);
        lab::putp(room, 0, vtR.slot);
        // extra geom and its children
        lab::putp(ext, 0, vtE.slot);
        lab::putp(ext, 0xC, clsE);
        lab::put32(clsE, 0x23, c.rng.u32() ^ (c.rng.below(2) ? 0x100000u : 0u));
        const uint32_t nch = c.rng.below(3);
        lab::putp(ext, 0x50, nch == 0 ? nullptr : (void*)ch0);
        lab::putp(ch0, 0x60, nch == 2 ? (void*)ch1 : nullptr);
        lab::putp(ch1, 0x60, nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBaseGeom_MakeInactive(self, nullptr); });
    }
}
