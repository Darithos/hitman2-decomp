// Differential test: FUN_005bf550 (0x005BF550) against the original code. __thiscall, 1 stack argument (the stream), RET 4.
// The stream s: MockVT slot 6 (2 arguments: buffer, n) logs the buffer as an offset into `self` (or "a stack slot"), and n, and writes n scripted bytes into it:
// the flags dword (bits 0x100000 / 0x40000 driven), the room index word (0..3 or 0xFFFF). g_pSysInterface (lab::SysIf): engine+4 -> rooms manager with slots
// 19 (no argument: returns a 4 x 0x70 table), 20 (none: non-zero), 22 / 23 (1 argument; slot 23 returns 0 for words with bit 15 set, else a record).
// [this+0x54]: 0 or an extra geom with slot 6 (1 argument) as a NAKED pass-through mock (returns its entry EAX unchanged / AL replaced / random, AL = 0 often).
// 0x005BBFA0 (SetControl, RET 8) is a naked pass-through as well (callee-EAX rule). EAX compared in full.
// cov_waiver +0x171..+0x176 (0x005BF6C1) and +0x19B..+0x19C (0x005BF6EB): they lead to `mov [eax+0x18],ebx` with EAX = 0 (the original's own page-0 store when
// slot 20 or slot 22 gives 0): not driven.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005bf550.cpp"

namespace {
uint8_t* bf550_self = nullptr;
uint8_t* bf550_tab = nullptr;
uint8_t* bf550_rec = nullptr;
uint32_t __fastcall bf550_read(void* s, void*, uint8_t* p, uint32_t n) {
    const uint32_t d = (uint32_t)(p - bf550_self);
    lab::rec(6, s, d < 0x80 ? d : 0x57AC0000u, n);
    if (n == 4) { const uint32_t f = lab::ret32(); std::memcpy(p, &f, 4); }   // flags: all bits random (0x100000 / 0x40000 / 0x40000000 included)
    else if (n == 2) { const uint16_t v = (lab::ret32() % 5 == 0) ? (uint16_t)0xFFFF : (uint16_t)(lab::ret32() % 4); std::memcpy(p, &v, 2); }
    else for (uint32_t i = 0; i < n; ++i) p[i] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall bf550_r19(void* self, void*) { lab::rec(19, self); return (uint32_t)(uintptr_t)bf550_tab; }
uint32_t __fastcall bf550_r20(void* self, void*) { lab::rec(20, self); return lab::ret32() | 1u; }
uint32_t __fastcall bf550_r22(void* self, void*, uint32_t x) { lab::rec(22, self, x); return (lab::ret32() & 0xFFFF0000u) | (1u + lab::ret32() % 0x7FFEu); }
uint32_t __fastcall bf550_r23(void* self, void*, uint32_t w) { lab::rec(23, self, w); return (w & 0x8000u) ? 0u : (uint32_t)(uintptr_t)bf550_rec; }
uint32_t bf550_res(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u);
        case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl bf550_hx(uint32_t eaxIn, void* ecx, uint32_t s) { lab::rec(0x0600, ecx, s, eaxIn); return bf550_res(eaxIn); }
__declspec(naked) void bf550_ext6() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call bf550_hx
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl bf550_hsc(uint32_t eaxIn, void* ecx, uint32_t a, uint32_t b) { lab::rec(0x005BBFA0, ecx, a, b, eaxIn); return bf550_res(eaxIn); }
__declspec(naked) void bf550_msc() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call bf550_hsc
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x005BF550, 474, FUN_005bf550) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005BF550;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&bf550_msc);
    cm.sites({0x005BF71D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t strm[0x10];
    alignas(16) uint8_t ext[0x10];
    alignas(16) uint8_t rm[0x10];
    alignas(16) uint8_t tab[4 * 0x70];
    alignas(16) uint8_t rec[0x20];
    bf550_self = self; bf550_tab = tab; bf550_rec = rec;
    lab::MockVT vtS, vtE, vtM;
    vtS.set(6, (void*)&bf550_read);
    vtE.set(6, (void*)&bf550_ext6);
    vtM.set(19, (void*)&bf550_r19);
    vtM.set(20, (void*)&bf550_r20);
    vtM.set(22, (void*)&bf550_r22);
    vtM.set(23, (void*)&bf550_r23);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sc.add(ext, sizeof ext);
    sc.add(rm, sizeof rm);
    sc.add(tab, sizeof tab);
    sc.add(rec, sizeof rec);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::fill(c.rng, ext, sizeof ext);
        lab::fill(c.rng, rm, sizeof rm);
        lab::fill(c.rng, tab, sizeof tab);
        lab::fill(c.rng, rec, sizeof rec);
        sys.fill(c.rng);
        lab::putp(sys.engine, 4, rm);
        lab::putp(rm, 0, vtM.slot);
        lab::putp(strm, 0, vtS.slot);
        lab::putp(ext, 0, vtE.slot);
        lab::putp(self, 0x54, (c.rng.u32() % 3) ? (void*)ext : nullptr);
        const uint32_t k = c.rng.u32();
        lab::put32(self, 0x3C, (k & 0x00604C00u) | ((k & 7) == 0 ? 0x44000u : 0u));
        if (c.rng.u32() % 3 == 0) { self[0x5C] = 0; self[0x5D] = 0; }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, nullptr, strm); },
                  [&] { return h2::impl::FUN_005bf550(self, nullptr, strm); });
    }
}
