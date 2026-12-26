// Differential test: ZVertAnim_Init (0x004B8850, __thiscall RET 8: stdobj (unread), DBREAD* rd) against the original code.
// self and the g_pSysInterface block live in ONE arena so the self-assignment guard `&this[0x80] == &sys[0x38]` runs both ways (sys at arena+0x48 = alias, or at
// arena+0x2000); sys[0x18A0] -> p, p[0x18] -> o (mock object, slot 43). The reader's dword 0 is a pointer to a type byte (or 0: the no-data path); every DBREAD
// operator mock rewrites the type byte from the script (2, 0x42, 3, 0x43, 0xFF, 0x0A, 0x83). 0x005C1330 (int, zero half of the time), 0x005C1430 (uint), 0x005C1530
// (word) are __fastcall mocks logging ECX; 0x005C1240 is a naked mock leaving a scripted float in ST0 (zero, NaN, normal values).
// Naked pass-through mocks (log ECX, entry EAX and the arguments; return their entry EAX half of the time, else a scripted value): this->vf19, geom->vf16 (RET 4),
// o->vf43 (RET 16; writes scripted dwords into its three pointer arguments; AL zero about half of the time). this->vf23 (RET 8) is a pass-through that does not log
// its entry EAX (its first call site has an unrelated EAX that the original then overwrites). geom->vf17 logs ECX. EAX compared in full. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZVertAnim_Init.cpp"

namespace {
uint8_t* s_uie8850_tb;
float s_uie8850_f;
void uie8850_Type() {
    static const uint8_t t[] = {0x02, 0x42, 0x03, 0x43, 0xFF, 0x0A, 0x83, 0x03};
    s_uie8850_tb[0] = t[lab::ret32() % sizeof t];
}
uint32_t __fastcall uie8850_M1330(void* ecx, void*) { lab::rec(0x005C1330, ecx); uie8850_Type(); const uint32_t r = lab::ret32(); return (r & 1) ? r : 0u; }
uint32_t __fastcall uie8850_M1430(void* ecx, void*) { lab::rec(0x005C1430, ecx); uie8850_Type(); return lab::ret32(); }
uint32_t __fastcall uie8850_M1530(void* ecx, void*) { lab::rec(0x005C1530, ecx); uie8850_Type(); return lab::ret32(); }
void __fastcall uie8850_H1240(void* ecx, void*) {
    lab::rec(0x005C1240, ecx);
    uie8850_Type();
    const uint32_t k = lab::ret32() % 10;
    const float f = lab::retF();
    if (k == 0) s_uie8850_f = 0.0f;
    else if (k == 1) { const uint32_t nb = 0x7FC00000u; memcpy(&s_uie8850_f, &nb, 4); }
    else s_uie8850_f = f;
}
__declspec(naked) void uie8850_M1240() {
    __asm {
        call uie8850_H1240
        fld  dword ptr [s_uie8850_f]
        ret
    }
}
uint32_t __cdecl uie8850_HPass(uint32_t slot, void* self, uint32_t eaxIn, uint32_t n, uint32_t a, uint32_t b) {
    lab::rec(slot, self, eaxIn, n, a, b);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void uie8850_V19() {          // __thiscall, no stack argument
    __asm {
        push 0
        push 0
        push 0
        push eax
        push ecx
        push 19
        call uie8850_HPass
        add  esp, 24
        ret
    }
}
__declspec(naked) void uie8850_V16() {          // __thiscall, one stack argument, RET 4
    __asm {
        push 0
        push 0
        push dword ptr [esp + 0xC]
        push eax
        push ecx
        push 16
        call uie8850_HPass
        add  esp, 24
        ret  4
    }
}
uint32_t __cdecl uie8850_H23(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(23, self, a1, a2);
    return (lab::ret32() & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void uie8850_V23() {          // __thiscall, two stack args, RET 8; entry EAX passed through, not logged
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call uie8850_H23
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl uie8850_H43(void* self, uint32_t eaxIn, uint32_t a, uint32_t* p1, uint32_t* p2, uint32_t* p3) {
    lab::rec(43, self, eaxIn, a);
    const uint32_t k = lab::ret32() % 4;
    *p1 = (k == 0) ? 0u : (k == 1 ? lab::ret32() % 1000u : lab::ret32());
    *p2 = lab::ret32();
    *p3 = lab::ret32();
    const uint32_t r = (lab::ret32() & 1) ? eaxIn : lab::ret32();
    return (lab::ret32() & 1) ? (r & 0xFFFFFF00u) : (r | 1u);
}
__declspec(naked) void uie8850_V43() {          // __thiscall, four stack args, RET 16
    __asm {
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x10]
        push eax
        push ecx
        call uie8850_H43
        add  esp, 24
        ret  16
    }
}
__declspec(noinline) void uie8850_Clear() { __asm { fnclex } }
} // namespace

LAB_TEST(0x004B8850, 486, ZVertAnim_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004B8850;
    lab::CallMocks cm;
    cm.mock(0x005C1330, (void*)&uie8850_M1330);
    cm.mock(0x005C1430, (void*)&uie8850_M1430);
    cm.mock(0x005C1530, (void*)&uie8850_M1530);
    cm.mock(0x005C1240, (void*)&uie8850_M1240);
    cm.sites({0x004B889C, 0x004B88C9, 0x004B88E4, 0x004B88F1, 0x004B8903, 0x004B8915, 0x004B8920, 0x004B8947, 0x004B8959, 0x004B8965, 0x004B896F});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtGeom, vtO;
    vtSelf.set(19, (void*)&uie8850_V19);
    vtSelf.set(23, (void*)&uie8850_V23);
    vtGeom.set(17, (void*)&lab::MockU32<17>::fn);
    vtGeom.set(16, (void*)&uie8850_V16);
    vtO.set(43, (void*)&uie8850_V43);
    alignas(16) static uint8_t arena[0x4000];
    alignas(16) uint8_t rdr[0x10];
    alignas(16) uint8_t tb[0x10];
    alignas(16) uint8_t geom[0x20];
    alignas(16) uint8_t g10[0x20];
    alignas(16) uint8_t g8[0x70];
    alignas(16) uint8_t p[0x20];
    alignas(16) uint8_t o[0x10];
    s_uie8850_tb = tb;
    uint8_t* const self = arena;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(rdr, sizeof rdr);
    sc.add(tb, sizeof tb);
    sc.add(geom, sizeof geom);
    sc.add(g10, sizeof g10);
    sc.add(g8, sizeof g8);
    sc.add(p, sizeof p);
    sc.add(o, sizeof o);
    sc.globalPtr(0x006A8C64, arena + 0x2000, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, 0x100);
        lab::fill(c.rng, arena + 0x2000, 0x100);
        lab::fill(c.rng, rdr, sizeof rdr);
        lab::fill(c.rng, tb, sizeof tb);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, g10, sizeof g10);
        lab::fill(c.rng, g8, sizeof g8);
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, o, sizeof o);
        uint8_t* const sys = c.rng.below(4) == 0 ? arena + 0x48 : arena + 0x2000;   // alias: sys+0x38 == this+0x80
        sc.globalPtr(0x006A8C64, sys, 0);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x6E, geom);
        lab::putp(geom, 0, vtGeom.slot);
        lab::putp(geom, 0x10, g10);
        lab::putp(geom, 8, g8);
        lab::putp(sys, 0x18A0, p);
        lab::putp(p, 0x18, o);
        lab::putp(o, 0, vtO.slot);
        lab::putp(rdr, 0, c.rng.below(5) == 0 ? nullptr : (void*)tb);
        static const uint8_t t0[] = {0x02, 0x42, 0x03, 0x0A, 0xFF};
        tb[0] = t0[c.rng.below(sizeof t0)];
        uie8850_Clear();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, nullptr, rdr); },
                  [&] { return h2::impl::ZVertAnim_Init(self, nullptr, nullptr, rdr); });
    }
}
