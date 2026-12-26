// Differential test: ZHITMAN2_ApplyHitZoneDamage (0x0051ABE0) against the original code (x87 FMUL + FSTP of a float result of 0x00484990; RET 0x10; globals g_pSysInterface and g_pSysInput).
//
// Direct callees mocked (tests/lab/callmock.h): 0x004206E0 (RegisterZMsg, thiscall on [g_pSysInterface+0x98], 4 stack args, RET 0x10, random full EAX; it also swaps the vtable of `this`
// sometimes: the original keeps the vtable pointer it read BEFORE that call in EDI / EBX for the vf71 call), 0x00422270 (GetSceneCom, returns one of two com blocks), 0x00484990 (a NAKED
// mock: logs `this` and only the LOW BYTE of its argument (the real callee reads only that byte; the two upper bytes of the dword are uninitialised stack in the original), float in ST0 =
// a scripted 80-bit value; a1 == +-1.0 half of the time so that the crafted just-above-a-float-tie values show a rounding of ST0 before the FMUL / the FSTP), 0x0051AD90 (random EAX).
// Virtual on `this`: slots 319 (AL only, junk upper bits), 71 (3 args), 344, 217 (the callee writes a 2-byte pair through its FIRST argument = the address of the a4 stack slot and returns
// that pointer or the address of another word), 359 (reads the two L0 bytes, may rewrite them: the original re-reads L0.byte0 after the calls), 298; on the com object: slot 34 (writes the
// local dword L1); on g_pSysInput: slot 18. The mocks scribble on what the original re-reads after calls (flags +0x440, byte +0x1160, +0xC97, +0xD14/+0xD18, +0x1218, g_pSysInterface,
// [g_pSysInterface+0x98], g_pSysInput). ST0 handling is checked at FNLAB_PC=24, 53 and 64.
#include <float.h>
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_ApplyHitZoneDamage.cpp"

namespace {

struct W {
    uint8_t* self = nullptr;
    uint8_t* comA = nullptr;
    uint8_t* comB = nullptr;
    uint8_t* wordBlk = nullptr;
    uint8_t* inp = nullptr;
    uint8_t* inpB = nullptr;
    uint8_t* engine2 = nullptr;
    uint8_t* sysB = nullptr;
    lab::SysIf* sys = nullptr;
    lab::MockVT* vt2 = nullptr;
    uint32_t a1bits = 0;
};
W E;
alignas(16) uint8_t g_st0[16];

__declspec(noinline) void setFloat80(float f) { __asm { fld dword ptr f
                                                        fstp tbyte ptr g_st0 } }

uint32_t zoneByte(uint32_t r) {
    static const uint32_t k[] = {0, 1, 2, 3, 2, 3, 4, 5, 9, 10, 0xFF, 0x80};
    return (r & 1) ? k[(r >> 1) % (sizeof k / sizeof k[0])] : ((r >> 8) & 0xFF);
}

void pickSt0(uint32_t k) {
    uint16_t se;
    uint64_t m;
    switch (k) {
        case 0: case 1: {                                   // just above a float rounding tie
            const uint64_t top24 = (uint64_t)(0x800000u | (lab::ret32() & 0x7FFFFFu)) & ~(lab::ret32() & 1 ? 0ull : 1ull);
            m = (top24 << 40) | (1ull << 39) | (uint64_t)(1 + lab::ret32() % 0x3FF);
            se = (uint16_t)(((lab::ret32() & 1) << 15) | (0x3F90 + lab::ret32() % 0xE0));
            memcpy(g_st0, &m, 8); memcpy(g_st0 + 8, &se, 2);
            break;
        }
        case 2: setFloat80(lab::specialF32(lab::g_env.ret)); break;
        case 3: setFloat80(lab::retF()); break;
        case 4: { m = ((uint64_t)lab::ret32() << 32) | lab::ret32() | 0x8000000000000000ull; se = (uint16_t)(((lab::ret32() & 1) << 15) | (0x3F70 + lab::ret32() % 0x100)); memcpy(g_st0, &m, 8); memcpy(g_st0 + 8, &se, 2); break; }
        default: setFloat80(1.0f); break;
    }
}

void scribble() {
    const uint32_t r = lab::ret32();
    if ((r % 5) != 0) return;
    const uint32_t s = lab::ret32();
    switch ((r >> 4) & 7) {
        case 0: lab::put32(E.self, 0x440, lab::ret32() | ((s & 1) ? 0x800u : 0u) | ((s & 2) ? 0x400u : 0u)); break;
        case 1: E.self[0x1160] = (uint8_t)lab::ret32(); break;
        case 2: lab::put32(E.self, 0xC97, (s & 1) ? 1u : lab::ret32()); break;
        case 3: lab::put32(E.self, (s & 1) ? 0xD14 : 0xD18, lab::ret32()); break;
        case 4: lab::putp((void*)0x006A8C64, 0, (s & 1) ? (void*)E.sys->blk : (void*)E.sysB); break;
        case 5: lab::putp(E.sys->blk, 0x98, (s & 1) ? (void*)E.sys->engine : (void*)E.engine2); break;
        case 6: lab::putp((void*)0x006A8C68, 0, (s & 1) ? (void*)E.inp : (void*)E.inpB); break;
        default: lab::put32(E.self, 0x1218, lab::ret32()); break;
    }
}

uint32_t __fastcall V319(void* self, void*) {
    lab::rec(319, self);
    const uint32_t r = lab::ret32();
    static const uint32_t al[] = {0, 1, 0x80, 0xFF, 0, 2};
    return (lab::ret32() & 0xFFFFFF00u) | al[r % 6];
}
uint32_t __fastcall M4206E0(void* self, void*, void* name, uint32_t z, void* file, uint32_t line) {
    lab::rec(0x004206E0, self, name, z, file, line);
    if ((lab::ret32() & 3) == 0) lab::putp(E.self, 0, E.vt2->slot);         // swap the vtable behind the original's back
    scribble();
    return lab::ret32();
}
uint32_t __fastcall V71(void* self, void*, uint32_t a, uint32_t b, uint32_t c) { lab::rec(71, self, a, b, c); scribble(); return lab::ret32(); }
uint32_t __fastcall V71b(void* self, void*, uint32_t a, uint32_t b, uint32_t c) { lab::rec(0x1071, self, a, b, c); scribble(); return lab::ret32(); }
void* __fastcall M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return (lab::ret32() & 1) ? (void*)E.comA : (void*)E.comB;
}
uint32_t __fastcall C34(void* self, void*, void* str, uint32_t* out) {
    lab::rec(34, self, str, *out);                                          // the original initialises L1 to 0 before the call
    const uint32_t r = lab::ret32();
    if (r & 1) *out = (r & 2) ? lab::ret32() : 0u;
    scribble();
    return lab::ret32();
}
uint32_t __fastcall V344(void* self, void*, uint32_t a) { lab::rec(344, self, a); scribble(); return lab::ret32(); }
uint32_t __fastcall V217(void* self, void*, uint16_t* out, uint32_t a2, uint32_t a3) {
    lab::rec(217, self, a2, a3, *(uint32_t*)out);                           // the a4 stack slot's value (0 on this path)
    uint32_t w = lab::ret32();
    w = (w & 0xFFFF0000u) | zoneByte(w) | (((w >> 4) & 1) ? 0x0100u : (w & 0xFF00u));
    scribble();
    if (lab::ret32() & 1) { *out = (uint16_t)w; return (uint32_t)(uintptr_t)out; }              // like the real callee: write the pair through the argument and return it
    lab::put32(E.wordBlk, 0, w);
    return (uint32_t)(uintptr_t)E.wordBlk;
}
uint32_t __fastcall V359(void* self, void*, uint8_t* l0, uint32_t b, uint32_t c) {
    lab::rec(359, self, l0[0], l0[1], b, c);                                // the two bytes of L0 BY VALUE (the address is on the stack)
    const uint32_t r = lab::ret32();
    if (r & 1) l0[0] = (uint8_t)zoneByte(lab::ret32());                     // the callee may rewrite L0 (the original re-reads byte 0 afterwards)
    if ((r & 6) == 0) for (int i = 0; i < 8; ++i) l0[i] = (uint8_t)lab::ret32();     // or the whole 8-byte room up to the return address
    scribble();
    return lab::ret32();
}
uint32_t __fastcall V298(void* self, void*, uint32_t a) { lab::rec(298, self, a); scribble(); return lab::ret32(); }
uint32_t __fastcall I18(void* self, void*, uint32_t a, uint32_t b) { lab::rec(18, self, a, b); scribble(); return lab::ret32(); }
uint32_t __fastcall M51AD90(void* self, void*, uint32_t bits) { lab::rec(0x0051AD90, self, bits); return lab::ret32(); }
void __cdecl H484990(void* self, uint32_t zoneLow) {
    lab::rec(0x00484990, self, zoneLow);
    scribble();
    uint32_t k = lab::ret32() % 6u;
    if ((E.a1bits == 0x3F800000u || E.a1bits == 0xBF800000u) && (lab::ret32() & 1)) k = 0;      // a1 == +-1: the product is ST0 itself, so the crafted tie value is rounded only by the FSTP
    pickSt0(k);
}
__declspec(naked) void M484990() {                          // __thiscall, one stack arg (RET 4), float in ST0
    __asm {
        mov  edx, [esp + 4]
        and  edx, 0xFF
        push edx
        push ecx
        call H484990
        add  esp, 8
        fld  tbyte ptr g_st0
        ret  4
    }
}

} // namespace

LAB_TEST(0x0051ABE0, 417, ZHITMAN2_ApplyHitZoneDamage) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0051ABE0;

    lab::MockVT vt, vt2, vtCom, vtIn;
    for (lab::MockVT* v : {&vt, &vt2}) {
        v->set(319, (void*)&V319);
        v->set(344, (void*)&V344);
        v->set(217, (void*)&V217);
        v->set(359, (void*)&V359);
        v->set(298, (void*)&V298);
    }
    vt.set(71, (void*)&V71);
    vt2.set(71, (void*)&V71b);
    vtCom.set(34, (void*)&C34);
    vtIn.set(18, (void*)&I18);
    E.vt2 = &vt2;

    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00484990, (void*)&M484990);
    cm.mock(0x0051AD90, (void*)&M51AD90);
    cm.sites({0x0051AC15, 0x0051AC35, 0x0051AC7B, 0x0051AD64, 0x0051AD73});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0x1300];
    alignas(16) uint8_t comA[0x40], comB[0x40];
    alignas(16) uint8_t wordBlk[8];
    alignas(16) uint8_t inp[0x40], inpB[0x40];
    alignas(16) uint8_t engine2[0x40];
    alignas(16) uint8_t sysB[0x200];
    lab::SysIf sys;
    E.self = self; E.comA = comA; E.comB = comB; E.wordBlk = wordBlk; E.inp = inp; E.inpB = inpB; E.engine2 = engine2; E.sysB = sysB; E.sys = &sys;

    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(comA, sizeof comA);
    sc.add(comB, sizeof comB);
    sc.add(wordBlk, sizeof wordBlk);
    sc.add(inpB, sizeof inpB);
    sc.add(engine2, sizeof engine2);
    sc.add(sysB, sizeof sysB);
    sys.declare(sc);
    sc.globalPtr(0x006A8C68, inp, sizeof inp);

    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, comA, sizeof comA);
        lab::fill(c.rng, comB, sizeof comB);
        lab::fill(c.rng, wordBlk, sizeof wordBlk);
        lab::fill(c.rng, inp, sizeof inp);
        lab::fill(c.rng, inpB, sizeof inpB);
        lab::fill(c.rng, engine2, sizeof engine2);
        lab::fill(c.rng, sysB, sizeof sysB);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(comA, 0, vtCom.slot);
        lab::putp(comB, 0, vtCom.slot);
        lab::putp(inp, 0, vtIn.slot);
        lab::putp(inpB, 0, vtIn.slot);
        lab::putp(sysB, 0x98, (c.rng.u32() & 1) ? (void*)sys.engine : (void*)engine2);
        lab::put32(self, 0xC97, c.rng.below(2) ? 1u : c.rng.u32());
        self[0x1160] = c.rng.below(2) ? 0 : (uint8_t)(1 + c.rng.below(255));
        {
            uint32_t f = c.rng.u32();
            if (c.rng.below(2)) f |= 0x800u;
            if (c.rng.below(2)) f |= 0x400u;
            if (c.rng.below(5) == 0) f &= ~0x800u;
            lab::put32(self, 0x440, f);
        }
        uint32_t a1;
        switch (c.rng.below(5)) {
            case 0: a1 = 0x3F800000u; break;
            case 1: a1 = 0xBF800000u; break;
            case 2: a1 = lab::specialF32(c.rng); break;
            default: { const float f = c.rng.f(-5.0f, 5.0f); memcpy(&a1, &f, 4); break; }
        }
        E.a1bits = a1;
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        uint32_t a4;
        switch (c.rng.below(6)) {
            case 0: case 1: case 2: a4 = 0; break;
            case 3: a4 = zoneByte(c.rng.u32()); break;
            case 4: a4 = 0x100u * (1 + c.rng.below(0xFFFFFF)); break;          // non-zero but low byte 0
            default: a4 = c.rng.u32() | 1u; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); },
                  [&] { return h2::impl::ZHITMAN2_ApplyHitZoneDamage(self, nullptr, a1, a2, a3, a4); });
    }
}
