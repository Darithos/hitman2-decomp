// Differential test: CDoorBase_Command (0x004D00B0, __thiscall RET 8, EAX = 0) against the original code.
// Globals: g_pSysInterface 0x006A8C64 (lab::SysIf; the engine object at sys+0x98 is the ECX of 0x00424330 / 0x00422270 / 0x004206E0) and the message-id words
// 0x006AE378..0x006AE39D as one 0x26-byte random region. The message word is mostly set to one of the 17 ids (random upper 16 bits), sometimes a second id
// gets the same value (an id of the first group and one of the second group both match: the re-read path), sometimes it matches none.
// Direct-call mocks (all __fastcall, logging ECX and their stack arguments; arity from each callee's RET n):
//   0x00424330 (RET 4) returns geom A / B, or null on its FIRST call of a run a quarter of the time (the only result the original tests);
//   0x004CF320 / 0x004D0570 (RET 4) AL 0/1 with random upper bits; 0x004CF370, 0x004CF740, 0x004D05D0, 0x004D0660, 0x004CFC90, 0x004CFE70, 0x004CF790,
//   0x00592AF0 (RET 4); 0x0048A960, 0x0048A970, 0x004CF0D0, 0x004CE500 (RET 0); 0x00422270 (RET 0) returns the scene block; 0x004206E0 (RET 0x10).
// Vtable mocks: geom slot 115 (+0x1CC, 1 arg) and slot 257 (+0x404, 0 args) are naked pass-throughs that sometimes return their entry EAX (the reimplementation
// must enter them with the original's EAX); slot 72 (+0x120, 3 args) on geoms and on the owner; scene slot 34 (+0x88, 2 args) logs the dword BELOW the out
// pointer (the caller's first argument slot: proves the pointer is the caller's own 2nd argument slot) and the value there (0), then writes a scripted geom ref
// into it; this->vf2 (+0x8) returns the owner block.
#include <cstring>
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CDoorBase_Command.cpp"

namespace {
alignas(16) uint8_t Door_geomA[0x40];
alignas(16) uint8_t Door_geomB[0x40];
alignas(16) uint8_t Door_scene[0x40];
alignas(16) uint8_t Door_owner[0x40];
int Door_n424 = 0;

void* __fastcall Door_M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    if (Door_n424++ == 0 && (r & 3) == 0) return nullptr;
    return (r & 4) ? Door_geomB : Door_geomA;
}
void* __fastcall Door_M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return Door_scene;
}
uint32_t __fastcall Door_H115(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(115, self, a);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                   // returns without writing EAX
    return (r & 0xFFFFFF00u) | ((r >> 8) & 1u);
}
__declspec(naked) void Door_M115() {
    __asm {
        push dword ptr [esp + 4]
        mov  edx, eax
        call Door_H115
        ret  4
    }
}
uint32_t __fastcall Door_H257(void* self, uint32_t eaxIn) {
    lab::rec(257, self);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
    case 0: return eaxIn;                                             // returns without writing EAX
    case 1: case 2: return 0u;
    default: return r | 1u;
    }
}
__declspec(naked) void Door_M257() {
    __asm {
        mov  edx, eax
        call Door_H257
        ret
    }
}
uint32_t __fastcall Door_M34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name, out[-1], out[0]);
    out[0] = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D00B0, 1202, CDoorBase_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D00B0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&Door_M424330);
    cm.mock(0x00422270, (void*)&Door_M422270);
    cm.mock(0x004CF320, (void*)&lab::MockBool<0x004CF320, void*>::fn);
    cm.mock(0x004D0570, (void*)&lab::MockBool<0x004D0570, void*>::fn);
    cm.mock(0x004CF370, (void*)&lab::MockU32<0x004CF370, void*>::fn);
    cm.mock(0x004CF740, (void*)&lab::MockU32<0x004CF740, void*>::fn);
    cm.mock(0x004D05D0, (void*)&lab::MockU32<0x004D05D0, void*>::fn);
    cm.mock(0x004D0660, (void*)&lab::MockU32<0x004D0660, void*>::fn);
    cm.mock(0x004CFC90, (void*)&lab::MockU32<0x004CFC90, void*>::fn);
    cm.mock(0x004CFE70, (void*)&lab::MockU32<0x004CFE70, void*>::fn);
    cm.mock(0x004CF790, (void*)&lab::MockU32<0x004CF790, uint32_t>::fn);
    cm.mock(0x00592AF0, (void*)&lab::MockU32<0x00592AF0, uint32_t>::fn);
    cm.mock(0x0048A960, (void*)&lab::MockU32<0x0048A960>::fn);
    cm.mock(0x0048A970, (void*)&lab::MockU32<0x0048A970>::fn);
    cm.mock(0x004CF0D0, (void*)&lab::MockU32<0x004CF0D0>::fn);
    cm.mock(0x004CE500, (void*)&lab::MockU32<0x004CE500>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004D00D8, 0x004D00F8, 0x004D0104, 0x004D0110, 0x004D016A, 0x004D019B, 0x004D01C6, 0x004D01DD, 0x004D01FD, 0x004D0205,
              0x004D021E, 0x004D0234, 0x004D024E, 0x004D026C, 0x004D028D, 0x004D0299, 0x004D02E4, 0x004D02EC, 0x004D0316, 0x004D0325,
              0x004D032D, 0x004D0365, 0x004D036F, 0x004D039D, 0x004D03A5, 0x004D03B1, 0x004D03EB, 0x004D03F3, 0x004D0403, 0x004D040B,
              0x004D0458, 0x004D0472, 0x004D04AF, 0x004D04E2, 0x004D0510, 0x004D0538, 0x004D0554});
    if (!cm.ok()) c.fail("call mock setup failed");

    lab::MockVT gvt, svt, tvt, ovt;
    gvt.set(115, (void*)&Door_M115);
    gvt.set(257, (void*)&Door_M257);
    gvt.set(72, (void*)&lab::MockU32<72, void*, uint32_t, uint32_t>::fn);
    svt.set(34, (void*)&Door_M34);
    tvt.set(2, (void*)&lab::MockPtr<2>::fn);
    ovt.set(72, (void*)&lab::MockU32<0x1072, void*, uint32_t, uint32_t>::fn);
    lab::g_retPtrs = {Door_owner};

    alignas(16) uint8_t self[0x280];
    alignas(16) uint8_t data[0x10];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    sc.add(Door_geomA, sizeof Door_geomA);
    sc.add(Door_geomB, sizeof Door_geomB);
    sc.add(Door_scene, sizeof Door_scene);
    sc.add(Door_owner, sizeof Door_owner);
    sys.declare(sc);
    sc.global(0x006AE378, 0x26);
    static const uint32_t ids[17] = {0x006AE39C, 0x006AE39A, 0x006AE398, 0x006AE396, 0x006AE394, 0x006AE392, 0x006AE38E, 0x006AE38C, 0x006AE38A,
                                     0x006AE378, 0x006AE37C, 0x006AE386, 0x006AE382, 0x006AE384, 0x006AE37E, 0x006AE39A, 0x006AE39C};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        lab::fill(c.rng, Door_geomA, sizeof Door_geomA);
        lab::fill(c.rng, Door_geomB, sizeof Door_geomB);
        lab::fill(c.rng, Door_scene, sizeof Door_scene);
        lab::fill(c.rng, Door_owner, sizeof Door_owner);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, tvt.slot);
        lab::putp(Door_geomA, 0, gvt.slot);
        lab::putp(Door_geomB, 0, gvt.slot);
        lab::putp(Door_scene, 0, svt.slot);
        lab::putp(Door_owner, 0, ovt.slot);

        // the message: one of the ids (the open id about a third of the time), a second id equal to it a quarter of the time, or none
        uint32_t msg = c.rng.u32();
        uint32_t pick = c.rng.u32() % 26;
        if (pick >= 20) pick = 0;                                         // the open id about a third of the time (its deep path needs four branches)
        if (pick < 17) {
            msg = (msg & 0xFFFF0000u) | sc.getG<uint16_t>(ids[pick]);
            if ((c.rng.u32() & 3) == 0) sc.setG<uint16_t>(ids[3 + c.rng.u32() % 12], static_cast<uint16_t>(msg));
        }
        // boundary values of the fields the branches test
        const uint32_t r = c.rng.u32();
        self[0x261] = (r & 1) ? 0 : static_cast<uint8_t>(1 + (r >> 8) % 255);
        if ((r & 6) == 0) lab::put32(self, 0x31, 0);
        if ((r & 0x18) == 0) lab::put32(self, 0x5F, 0);
        if ((r & 0x20) == 0) self[0x4D] = 0;
        if ((r & 0xC0) == 0) lab::put32(self, 0x53, 0); else if ((r & 0xC0) == 0x40) lab::put32(self, 0x53, 2);
        if ((r & 0x100) == 0) data[5] = 0;
        if ((r & 0x600) == 0) lab::put32(self, 0x1F7, 0);
        if ((r & 0x1800) != 0) lab::put32(self, 0x1FB, 1);
        static const uint32_t snd[4] = {0x1DF, 0x1E7, 0x1E3, 0x1EB};
        if ((r & 0x6000) != 0) lab::put32(data, 4, lab::get32(self, snd[(r >> 15) & 3]));

        lab::Both(c, sc, c.rng.u32(),
                  [&] { Door_n424 = 0; return original(self, msg, data); },
                  [&] { Door_n424 = 0; return h2::impl::CDoorBase_Command(self, nullptr, msg, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data))); });
    }
    lab::g_retPtrs.clear();
}
