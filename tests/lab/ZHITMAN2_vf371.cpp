// Differential test: ZHITMAN2_vf371 (0x0051FD00) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, its own arena block here so that sys+0x38 can alias
// the four timers of `this`). The FULL EAX is compared.
// Mocks (pop counts from each callee's RET n, see the source header):
//   self (ZHITMAN2 vtable 0x00658B60) slots 319 375 138 (AL), 310 311 (zero / non-zero full EAX), 35 (&vec: logs the three input floats by value, writes three floats like the
//   real 0x0043D100 -> 0x005BD7A0 which transforms the vector in place), 196 367 194 344 291 242 131;
//   [sys+0x1704] ZInputActions vf11 (two args, AL); [this+0x122E] helper vf4 / vf5; [this+0x1159] action vf1 (returns 0x1000000F about half of the time, like 0x00472240
//   `mov eax,[ecx+4]` returns the action's type) and vf7;
//   direct 0x00520950 (1 arg), 0x0051CCC0, 0x0051C720 (random EAX); 0x005204F0 / 0x00520510 / 0x00520530 change the low bits of this+0x440 the way their helper slots can (below);
//   0x005208A0 and 0x0046FE10 behave like the real callees (rule (bd)):
//   0x005208A0 = "one of the five dwords this+0x11F0.. equals 1" (EAX = index with AL = 1, or 5 with AL = 0), 0x0046FE10 = `mov al,[ecx]`.
// Boundary values: the reset conditions, the mode dword this+0xD90 (0 / 1 / other), the bytes this+0x1160 / 0x1161, the five dwords this+0x11F0.. (0..3), the timer this+0xD46
// against now - 0xA3 / 0xA4 / 0x4CC / 0x4CD, small floats for the dot product against 5.0 (and NaN), and four alias layouts where sys+0x38 IS this+0xD62 / 0xD6E / 0x1014 / 0xD46.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf371.cpp"

namespace {

uint32_t ZHITMAN2_vf371_T_F(lab::Rng& r) {                     // a small float (or rarely a special value) as raw bits
    if (r.below(16) == 0) return lab::specialF32(r);
    const float f = (float)((int)r.below(1201) - 600) / 100.0f;   // -6.00 .. 6.00
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}

uint32_t __fastcall ZHITMAN2_vf371_T_M35(void* self, void*, uint32_t p) {
    uint32_t* v = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p));
    lab::rec(35, self, v[0], v[1], v[2]);                         // the vector is a frame local: logged by value
    for (int k = 0; k < 3; ++k) {
        const uint32_t r = lab::ret32();
        if ((r & 15) == 0) v[k] = 0x7FC00000u;                    // quiet NaN now and then
        else {
            const float f = (float)((int)(r >> 8) % 701 - 350) / 100.0f;
            memcpy(&v[k], &f, 4);
        }
    }
    return lab::ret32();
}

uint32_t __fastcall ZHITMAN2_vf371_T_Act1(void* self, void*) {
    lab::rec(1, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0x1000000Fu : r;
}

uint32_t __fastcall ZHITMAN2_vf371_T_M8A0(void* self, void*) {   // the real 0x005208A0: xor eax,eax; scan five dwords at this+0x11F0 for 1
    lab::rec(0x005208A0, self);
    const uint8_t* p = static_cast<const uint8_t*>(self) + 0x11F0;
    for (uint32_t i = 0; i < 5; ++i)
        if (lab::get32(p, 4 * i) == 1) return 1u;                     // EAX = i (0..4), then `mov al,1`: 1
    return 0u;                                                        // EAX = 5, then `xor al,al`: 0
}

uint32_t __fastcall ZHITMAN2_vf371_T_M46FE10(void* self, void*) {  // the real 0x0046FE10: mov al,[ecx]; ret
    lab::rec(0x0046FE10, self);
    return (lab::ret32() & 0xFFFFFF00u) | *static_cast<const uint8_t*>(self);
}

// 0x005204F0 / 0x00520510 run the helper [this+0x122E]'s slots 1 and 0 (0x00528A00 ORs bits 1 / 2 / 4 / 8 .. into the OWNER's dword this+0x440, 0x00528C50 ORs 0x20 / 0x40):
// the mocks OR scripted low bits into this+0x440 like that (rule (bd): only what the real callee can do)
uint32_t __fastcall ZHITMAN2_vf371_T_M4F0(void* self, void*) {
    lab::rec(0x005204F0, self);
    uint8_t* s = static_cast<uint8_t*>(self);
    lab::put32(s, 0x440, lab::get32(s, 0x440) | (lab::ret32() & 0x7Fu));
    return lab::ret32();
}
uint32_t __fastcall ZHITMAN2_vf371_T_M510(void* self, void*) {
    lab::rec(0x00520510, self);
    uint8_t* s = static_cast<uint8_t*>(self);
    lab::put32(s, 0x440, lab::get32(s, 0x440) | (lab::ret32() & 0x7Fu));
    return lab::ret32();
}
// 0x00520530: this+0x440 &= 0xFFFE1A00, helper slot 0 (ORs low bits), bit 1 then replaced by 8 / 0x10 / 1, helper slots 5 and 1 (0x20 / 0x40): bit 1 never stays set
uint32_t __fastcall ZHITMAN2_vf371_T_M530(void* self, void*) {
    lab::rec(0x00520530, self);
    uint8_t* s = static_cast<uint8_t*>(self);
    lab::put32(s, 0x440, (lab::get32(s, 0x440) & 0xFFFE1A00u) | (lab::ret32() & 0x7Du));
    return lab::ret32();
}

} // namespace

LAB_TEST(0x0051FD00, 2020, ZHITMAN2_vf371) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051FD00;

    lab::MockVT vtSelf, vtIa, vtHelp, vtAct;
    vtSelf.set(319, (void*)&lab::MockBool<319>::fn);
    vtSelf.set(310, (void*)&lab::MockZ<310>::fn);
    vtSelf.set(311, (void*)&lab::MockZ<311>::fn);
    vtSelf.set(375, (void*)&lab::MockBool<375>::fn);
    vtSelf.set(35, (void*)&ZHITMAN2_vf371_T_M35);
    vtSelf.set(138, (void*)&lab::MockBool<138, uint32_t, uint32_t>::fn);
    vtSelf.set(196, (void*)&lab::MockU32<196, uint32_t>::fn);
    vtSelf.set(367, (void*)&lab::MockU32<367>::fn);
    vtSelf.set(194, (void*)&lab::MockU32<194>::fn);
    vtSelf.set(344, (void*)&lab::MockU32<344, uint32_t>::fn);
    vtSelf.set(291, (void*)&lab::MockU32<291, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtSelf.set(242, (void*)&lab::MockU32<242, uint32_t>::fn);
    vtSelf.set(131, (void*)&lab::MockU32<131>::fn);
    vtIa.set(11, (void*)&lab::MockBool<11, uint32_t, uint32_t>::fn);
    vtHelp.set(4, (void*)&lab::MockU32<4>::fn);
    vtHelp.set(5, (void*)&lab::MockU32<5>::fn);
    vtAct.set(1, (void*)&ZHITMAN2_vf371_T_Act1);
    vtAct.set(7, (void*)&lab::MockU32<7>::fn);

    lab::CallMocks cm;
    cm.mock(0x00520950, (void*)&lab::MockU32<0x00520950, uint32_t>::fn);
    cm.mock(0x0051CCC0, (void*)&lab::MockU32<0x0051CCC0>::fn);
    cm.mock(0x005208A0, (void*)&ZHITMAN2_vf371_T_M8A0);
    cm.mock(0x005204F0, (void*)&ZHITMAN2_vf371_T_M4F0);
    cm.mock(0x00520510, (void*)&ZHITMAN2_vf371_T_M510);
    cm.mock(0x00520530, (void*)&ZHITMAN2_vf371_T_M530);
    cm.mock(0x0046FE10, (void*)&ZHITMAN2_vf371_T_M46FE10);
    cm.mock(0x0051C720, (void*)&lab::MockU32<0x0051C720>::fn);
    cm.sites({0x0051FD77, 0x0051FD89, 0x0051FFC7, 0x0051FFD2, 0x0052003F, 0x0052004A, 0x005200A4, 0x005200F5,
              0x0052018C, 0x0052019A, 0x00520316, 0x005203EE, 0x00520422});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t arena[0x3400];                   // self at +0, the system interface at +0x1400 (or inside self for the alias layouts)
    alignas(16) uint8_t ia[0x40];
    alignas(16) uint8_t o170c[0x100];
    alignas(16) uint8_t helper[0x40];
    alignas(16) uint8_t act[0x40];
    uint8_t* const self = arena;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(ia, sizeof ia);
    sc.add(o170c, sizeof o170c);
    sc.add(helper, sizeof helper);
    sc.add(act, sizeof act);
    static const uint32_t aliasOff[4] = {0xD62, 0xD6E, 0x1014, 0xD46};

    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, ia, sizeof ia);
        lab::fill(c.rng, o170c, sizeof o170c);
        lab::fill(c.rng, helper, sizeof helper);
        lab::fill(c.rng, act, sizeof act);
        uint8_t* sys = arena + 0x1400;
        if (c.rng.below(10) == 0) sys = self + aliasOff[c.rng.below(4)] - 0x38;
        sc.globalPtr(0x006A8C64, sys, 0);
        lab::putp(sys, 0x1704, ia);
        lab::putp(sys, 0x170C, o170c);
        lab::putp(ia, 0, vtIa.slot);
        lab::putp(helper, 0, vtHelp.slot);
        lab::putp(act, 0, vtAct.slot);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x122E, helper);
        lab::putp(self, 0x1159, c.rng.below(4) ? (const void*)act : nullptr);

        // reset conditions: mostly off
        if (c.rng.below(6)) lab::put32(o170c, 0xF5, 0);
        if (c.rng.below(6)) self[0x70] = 0;
        if (c.rng.coin()) self[0x293] = 0;
        // mode dword, mode bytes
        { const uint32_t k = c.rng.below(4); lab::put32(self, 0xD90, k == 3 ? c.rng.u32() : k); }
        { const uint32_t k = c.rng.below(3); if (k < 2) self[0x1160] = (uint8_t)k; }
        { const uint32_t k = c.rng.below(3); if (k < 2) self[0x1161] = (uint8_t)k; }
        // the five dwords 0x005208A0 scans (and this+0x11F0 itself: 1 / 2 / 3 tested)
        {
            const bool none = c.rng.coin();
            for (uint32_t k = 0; k < 5; ++k) {
                uint32_t v = c.rng.below(5);
                if (v == 4) v = c.rng.u32();
                if (none && v == 1) v = 0;
                lab::put32(self, 0x11F0 + 4 * k, v);
            }
        }
        if (c.rng.coin()) self[0x1018] = 0;
        // floats of the dot product
        lab::put32(self, 0x591, ZHITMAN2_vf371_T_F(c.rng));
        lab::put32(self, 0x595, ZHITMAN2_vf371_T_F(c.rng));
        lab::put32(self, 0x599, ZHITMAN2_vf371_T_F(c.rng));
        // the timer this+0xD46 against now
        {
            const uint32_t now = lab::get32(sys, 0x38);
            static const uint32_t dk[4] = {0xA3, 0xA4, 0x4CC, 0x4CD};
            const uint32_t k = c.rng.below(7);
            if (k < 4) lab::put32(self, 0xD46, now - dk[k]);
            else if (k == 4) lab::put32(self, 0xD46, 0);
            else if (k == 5) lab::put32(self, 0xD46, now - c.rng.below(0x600));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf371(self, nullptr); });
    }
}
