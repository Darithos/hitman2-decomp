// Differential test: CIngameMap_OnCommand (0x005416B0, __thiscall, 1 stack arg, RET 4) against the original. Only AL is defined (xor al,al on every exit): AL compared.
// g_pSysInterface = the SysIf fixture (only [sys+0x98] is read: the db handed to GeomRefToPtr).
// Mocked: 0x00542100 (thiscall RET 0), 0x00424330 GeomRefToPtr (thiscall RET 4: returns one of three button blocks, null for ref 0, which the test gives only to [this+0xB2]),
// 0x0053F760 (RET 4), 0x005423B0 (RET 8). The embedded tables at this+0xBA / this+0x18E share one mock vtable: slot 5 (count -1..4), slot 18 (fills the 12-byte run),
// slot 20 (logs the run, ends the walk by writing run[0] = 0 about a third of the time: rule (z)), slot 21 (logs the run, returns a group block or 0).
// Buttons: slots 48 / 115 (1 arg) and 175 / 176 (0 args); this.vf33 returns the window block (slots 180 (1 arg) / 185 (0 args)).
// cmd driven over 1, 2, 3, 4, 101..111, 0, 112, random; [this+0x2EE] bit 1, [this+0x2F7] zero / non-zero, the group field +0xC equal to cmd-0x65 or not.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CIngameMap_OnCommand.cpp"

namespace {
alignas(16) uint8_t T5416B0_btn[3][0x20];
alignas(16) uint8_t T5416B0_win[0x20];
alignas(16) uint8_t T5416B0_grp[3][0x20];
lab::MockVT T5416B0_tvt, T5416B0_bvt, T5416B0_wvt, T5416B0_svt;

void* __fastcall T5416B0_Geom(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    if (ref == 0) return nullptr;
    return T5416B0_btn[lab::ret32() % 3];
}
uint32_t __fastcall T5416B0_Count(void* self, void*) {
    lab::rec(5, self);
    return (uint32_t)((int32_t)(lab::ret32() % 6) - 1);
}
uint32_t __fastcall T5416B0_Init(void* self, void*, uint32_t* run) {
    lab::rec(18, self);
    run[0] = lab::ret32(); run[1] = lab::ret32(); run[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall T5416B0_Next(void* self, void*, uint32_t* run) {
    lab::rec(20, self, run[0], run[1], run[2]);
    run[0] = (lab::ret32() % 3 == 0) ? 0u : (lab::ret32() | 1u);
    run[1] = lab::ret32();
    return lab::ret32() | 1u;
}
void* __fastcall T5416B0_NextPtr(void* self, void*, uint32_t* run) {
    lab::rec(21, self, run[0], run[1], run[2]);
    run[1] = lab::ret32();
    const uint32_t r = lab::ret32() % 4;
    return r == 3 ? nullptr : T5416B0_grp[r];
}
void* __fastcall T5416B0_Win(void* self, void*) {
    lab::rec(33, self);
    return T5416B0_win;
}
} // namespace

LAB_TEST(0x005416B0, 903, CIngameMap_OnCommand) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005416B0;
    lab::CallMocks cm;
    cm.mock(0x00542100, (void*)&lab::MockVoid<0x00542100>::fn);
    cm.mock(0x00424330, (void*)&T5416B0_Geom);
    cm.mock(0x0053F760, (void*)&lab::MockVoid<0x0053F760, uint32_t>::fn);
    cm.mock(0x005423B0, (void*)&lab::MockVoid<0x005423B0, uint32_t, uint32_t>::fn);
    cm.sites({0x005416E8, 0x00541700, 0x0054171A, 0x0054178D, 0x0054184B, 0x00541883, 0x005418A0, 0x005418D2, 0x00541916, 0x0054192F, 0x00541985,
              0x005419EF, 0x00541A16});
    if (!cm.ok()) c.fail("call mock setup failed");
    T5416B0_tvt.set(5, (void*)&T5416B0_Count);
    T5416B0_tvt.set(18, (void*)&T5416B0_Init);
    T5416B0_tvt.set(20, (void*)&T5416B0_Next);
    T5416B0_tvt.set(21, (void*)&T5416B0_NextPtr);
    T5416B0_bvt.set(48, (void*)&lab::MockVoid<48, uint32_t>::fn);
    T5416B0_bvt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    T5416B0_bvt.set(175, (void*)&lab::MockVoid<175>::fn);
    T5416B0_bvt.set(176, (void*)&lab::MockVoid<176>::fn);
    T5416B0_wvt.set(180, (void*)&lab::MockVoid<180, uint32_t>::fn);
    T5416B0_wvt.set(185, (void*)&lab::MockVoid<185>::fn);
    T5416B0_svt.set(33, (void*)&T5416B0_Win);
    alignas(16) uint8_t self[0x300];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& b : T5416B0_btn) sc.add(b, sizeof b);
    for (auto& b : T5416B0_grp) sc.add(b, sizeof b);
    sc.add(T5416B0_win, sizeof T5416B0_win);
    sys.declare(sc);
    static const uint32_t kCmd[] = {1, 1, 1, 2, 2, 2, 4, 3, 0, 112, 101, 111};
    for (int i = 0; i < 4500; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& b : T5416B0_btn) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, T5416B0_bvt.slot); }
        for (auto& b : T5416B0_grp) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, T5416B0_win, sizeof T5416B0_win);
        lab::putp(T5416B0_win, 0, T5416B0_wvt.slot);
        sys.fill(c.rng);
        lab::putp(self, 0, T5416B0_svt.slot);
        lab::putp(self, 0xBA, T5416B0_tvt.slot);
        lab::putp(self, 0x18E, T5416B0_tvt.slot);
        const uint32_t pick = c.rng.below(16);
        uint32_t cmd;
        if (pick < 12) cmd = kCmd[pick];
        else if (pick < 15) cmd = 101 + c.rng.below(11);
        else cmd = c.rng.u32();
        // refs read unchecked by the original must give a non-null block: [this+0xA2] / [this+0xA6] non-zero; [this+0xB2] zero half of the time
        lab::put32(self, 0xA2, c.rng.u32() | 1u);
        lab::put32(self, 0xA6, c.rng.u32() | 1u);
        lab::put32(self, 0xB2, c.rng.coin() ? 0u : (c.rng.u32() | 1u));
        if (c.rng.coin()) lab::put32(self, 0x2F7, 0u);
        const uint32_t want = cmd - 0x65u;
        for (auto& g : T5416B0_grp) lab::put32(g, 0xC, c.rng.below(3) == 0 ? want : (c.rng.coin() ? want + 1u : c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cmd); },
                  [&] { return (uint32_t)h2::impl::CIngameMap_OnCommand(self, nullptr, cmd); }, 0xFFu);
    }
}
