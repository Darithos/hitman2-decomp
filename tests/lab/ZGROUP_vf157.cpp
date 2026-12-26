// Differential test: ZGROUP_vf157 (0x00440290) against the original code.
//
// All 11 direct callees are mocked (tests/lab/callmock.h), `this` / `child` are mock blocks. The results the original uses are scripted:
//   0x005BDAC0 / 0x005BDA60 -> a mock object (vtable slots 182 / 184, RET 4) or null,   0x005BF820 -> 0..4 (2 = "a gate" half of the time),
//   0x005BB070 -> a record block or null (a function of the word at child+0x5E, like the real one),   slot 15 of [g_pSysInterface->+0x98 + 4] (3 args, RET 12) -> random (stored in this+0x48),
//   0x005BDA10 -> random: it is the LAST call and its result is the function's EAX (full 32 bits compared; a random value, not the real 0).
// Every mock may scribble (probability 1/6 per call) on what the original re-reads after calls: child+0x3C / +0x54 / +0x60, the flags of this+0x08, the +0x23 type dword of the
// child's type record, this+0x08 itself, [g_pSysInterface+0x98] and g_pSysInterface. The 0x00424300 mock also swaps the vtable of `this`: the original reads it BEFORE that call (EBP)
// and the slot-148 call goes through the old one (the log carries a different id for the swapped table).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGROUP_vf157.cpp"

namespace {

constexpr int kT8 = 2, kRec = 2, kY = 3, kObj = 3;

struct W {
    uint8_t* self = nullptr;
    uint8_t* child = nullptr;
    uint8_t (*t8)[0x80] = nullptr;
    uint8_t (*rec)[0x20] = nullptr;
    uint8_t (*recb)[0x40] = nullptr;
    uint8_t (*y)[0x80] = nullptr;
    uint8_t (*obj)[0x20] = nullptr;
    uint8_t* engine2 = nullptr;
    uint8_t* sysB = nullptr;
    lab::SysIf* sys = nullptr;
    lab::MockVT* vtS2 = nullptr;
};
W E;

uint32_t flagVal(uint32_t r) {
    static const uint32_t k[] = {0u, 0x40000u, 0x200C00u, 0x200000u, 0x400u, 0x800u, 0x40400u, 0x40040000u, 0x40000000u, 0x00040000u | 0x00200000u, 0x10000u, 0x200400u, 0x201000u, 0x240000u, 0xFFFFFFFFu, 0xFFDFF3FFu};
    switch (r & 3) {
        case 0: return k[(r >> 2) % (sizeof k / sizeof k[0])];
        case 1: return r * 2654435761u;
        case 2: return (r * 40503u) | 0x40000u;
        default: return (r * 2246822519u) & ~0x200C00u;
    }
}
uint32_t typeVal(uint32_t r) {
    static const uint32_t k[] = {0x20001Cu, 0x20001Cu, 0x20001Du, 0x200015u, 0x200012u, 0x200002u, 0xA0001Cu, 0x20001Cu | 0x80000000u, 0x10001Cu, 0u};
    return (r & 1) ? k[(r >> 1) % (sizeof k / sizeof k[0])] : r * 2654435761u;
}

// the memory the original has written so far (this+0x48/+0x4C/+0x50/+0x54 and child+0x60) at the moment of a call: checks the order of the stores against the calls
void snap() {
    lab::rec(0x5EA9, nullptr, lab::get32(E.self, 0x48), lab::get32(E.self, 0x4C), lab::get32(E.self, 0x50), lab::get32(E.self, 0x54), lab::get32(E.child, 0x60));
}

void scribble() {
    const uint32_t r = lab::ret32();
    if ((r % 6) != 0) return;
    const uint32_t s = lab::ret32();
    switch ((r >> 4) & 7) {
        case 0: lab::put32(E.child, 0x3C, flagVal(s)); break;
        case 1: lab::putp(E.self, 0x08, E.t8[s % kT8]); break;
        case 2: lab::put32(E.t8[s % kT8], 0x3C, flagVal(s >> 3)); break;
        case 3: lab::put32(E.child, 0x60, (s & 1) ? 0u : (s | 4u)); break;
        case 4: lab::putp(E.child, 0x54, (s & 7) == 0 ? nullptr : (void*)E.rec[(s >> 3) % kRec]); break;
        case 5: lab::put32(E.recb[(s >> 3) % kRec], 0x23, typeVal(s)); break;
        case 6: lab::putp(E.sys->blk, 0x98, (s & 1) ? (void*)E.sys->engine : (void*)E.engine2); break;
        default: lab::putp((void*)0x006A8C64, 0, (s & 1) ? (void*)E.sys->blk : (void*)E.sysB); break;
    }
}

uint32_t __fastcall M5BAD80(void* self, void*, uint32_t a) { lab::rec(0x005BAD80, self, a); scribble(); return lab::ret32(); }
uint32_t __fastcall M5BE0B0(void* self, void*, uint32_t a) { lab::rec(0x005BE0B0, self, a); scribble(); return lab::ret32(); }
uint32_t __fastcall M5BDEF0(void* self, void*) { lab::rec(0x005BDEF0, self); scribble(); return lab::ret32(); }
uint32_t __fastcall M5BB500(void* self, void*) { lab::rec(0x005BB500, self); scribble(); return lab::ret32(); }
uint32_t __fastcall M5BDAC0(void* self, void*) {
    lab::rec(0x005BDAC0, self);
    scribble();
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)E.obj[(r >> 2) % kObj];
}
uint32_t __fastcall M5BDA60(void* self, void*) {
    lab::rec(0x005BDA60, self);
    scribble();
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)E.obj[(r >> 2) % kObj];
}
uint32_t __fastcall M5BF820(void* self, void*) {
    lab::rec(0x005BF820, self);
    scribble();
    const uint32_t r = lab::ret32();
    static const uint32_t k[] = {2u, 0u, 2u, 1u, 3u, 2u, 0xFFFFFFFFu, 0x00000102u};
    return k[r % (sizeof k / sizeof k[0])];
}
uint32_t __fastcall M5BB070(void* self, void*) {
    lab::rec(0x005BB070, self); snap();
    scribble();
    lab::ret32();
    uint16_t w;                                                 // like the real function: a pure function of the word at +0x5E (record index), so two calls agree
    memcpy(&w, (const uint8_t*)self + 0x5E, 2);
    return (w % 4) == 0 ? 0u : (uint32_t)(uintptr_t)E.y[(w / 4) % kY];
}
uint32_t __fastcall M5BB0A0(void* self, void*, uint32_t a) { lab::rec(0x005BB0A0, self, a); snap(); scribble(); return lab::ret32(); }
uint32_t __fastcall M5BDA10(void* self, void*, uint32_t a) { lab::rec(0x005BDA10, self, a); snap(); scribble(); return lab::ret32(); }
uint32_t __fastcall M424300(void* self, void*, uint32_t a) {
    lab::rec(0x00424300, self, a); snap();
    if ((lab::ret32() & 3) == 0) lab::putp(E.self, 0, E.vtS2->slot);                   // swap the vtable of `this` behind the original's back
    scribble();
    return lab::ret32();
}
uint32_t __fastcall M153(void* self, void*) { lab::rec(153, self); snap(); scribble(); return lab::ret32(); }
uint32_t __fastcall M148(void* self, void*, uint32_t a) { lab::rec(148, self, a); snap(); return lab::ret32(); }
uint32_t __fastcall M148b(void* self, void*, uint32_t a) { lab::rec(0x1148, self, a); snap(); return lab::ret32(); }
uint32_t __fastcall M182(void* self, void*, void* a) { lab::rec(182, self, a); scribble(); return lab::ret32(); }
uint32_t __fastcall M184(void* self, void*, void* a) { lab::rec(184, self, a); scribble(); return lab::ret32(); }
uint32_t __fastcall M15(void* self, void*, uint32_t a, void* b, void* c) { lab::rec(15, self, a, b, c); scribble(); return lab::ret32(); }

} // namespace

LAB_TEST(0x00440290, 405, ZGROUP_vf157) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00440290;

    lab::MockVT vtS, vtS2, vtO, vt15;
    vtS.set(153, (void*)&M153);
    vtS.set(148, (void*)&M148);
    vtS2.set(153, (void*)&M153);
    vtS2.set(148, (void*)&M148b);
    vtO.set(182, (void*)&M182);
    vtO.set(184, (void*)&M184);
    vt15.set(15, (void*)&M15);
    E.vtS2 = &vtS2;

    lab::CallMocks cm;
    cm.mock(0x005BAD80, (void*)&M5BAD80);
    cm.mock(0x005BE0B0, (void*)&M5BE0B0);
    cm.mock(0x005BDEF0, (void*)&M5BDEF0);
    cm.mock(0x005BB500, (void*)&M5BB500);
    cm.mock(0x005BDAC0, (void*)&M5BDAC0);
    cm.mock(0x005BDA60, (void*)&M5BDA60);
    cm.mock(0x005BF820, (void*)&M5BF820);
    cm.mock(0x005BB070, (void*)&M5BB070);
    cm.mock(0x005BB0A0, (void*)&M5BB0A0);
    cm.mock(0x005BDA10, (void*)&M5BDA10);
    cm.mock(0x00424300, (void*)&M424300);
    cm.sites({0x0044029C, 0x004402BD, 0x004402C4, 0x004402D7, 0x004402E7, 0x004402FE, 0x00440351, 0x0044037A, 0x00440385, 0x004403A1, 0x004403AA, 0x004403B1,
              0x004403C4, 0x004403CD, 0x004403DD, 0x00440408, 0x0044041B});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t child[0x80];
    alignas(16) uint8_t t8[kT8][0x80];
    alignas(16) uint8_t rec[kRec][0x20];
    alignas(16) uint8_t recb[kRec][0x40];
    alignas(16) uint8_t y[kY][0x80];
    alignas(16) uint8_t obj[kObj][0x20];
    alignas(16) uint8_t obj15[0x20];
    alignas(16) uint8_t engine2[0xC00];
    alignas(16) uint8_t sysB[0x200];
    lab::SysIf sys;
    E.self = self; E.child = child; E.t8 = t8; E.rec = rec; E.recb = recb; E.y = y; E.obj = obj; E.engine2 = engine2; E.sysB = sysB; E.sys = &sys;

    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    sc.add(t8, sizeof t8);
    sc.add(rec, sizeof rec);
    sc.add(recb, sizeof recb);
    sc.add(y, sizeof y);
    sc.add(obj, sizeof obj);
    sc.add(obj15, sizeof obj15);
    sc.add(engine2, sizeof engine2);
    sc.add(sysB, sizeof sysB);
    sys.declare(sc);

    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        lab::fill(c.rng, t8, sizeof t8);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, recb, sizeof recb);
        lab::fill(c.rng, y, sizeof y);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, obj15, sizeof obj15);
        lab::fill(c.rng, engine2, sizeof engine2);
        lab::fill(c.rng, sysB, sizeof sysB);
        sys.fill(c.rng);

        lab::putp(self, 0, vtS.slot);
        lab::putp(self, 0x08, t8[c.rng.below(kT8)]);
        for (int k = 0; k < kT8; ++k) lab::put32(t8[k], 0x3C, flagVal(c.rng.u32()));
        lab::put32(child, 0x3C, flagVal(c.rng.u32()));
        lab::putp(child, 0x54, c.rng.below(5) == 0 ? nullptr : (void*)rec[c.rng.below(kRec)]);
        lab::put32(child, 0x60, c.rng.below(2) ? 0u : (c.rng.u32() | 4u));
        lab::put32(child, 0x64, c.rng.below(2) ? 0u : (c.rng.u32() | 4u));
        for (int k = 0; k < kRec; ++k) {
            lab::putp(rec[k], 0x0C, recb[c.rng.below(kRec)]);
            lab::put32(recb[k], 0x23, typeVal(c.rng.u32()));
        }
        for (int k = 0; k < kObj; ++k) lab::putp(obj[k], 0, vtO.slot);
        lab::putp(obj15, 0, vt15.slot);
        lab::putp(sys.engine, 0x04, obj15);
        lab::putp(engine2, 0x04, obj15);
        sys.engine[0xBAB] = (c.rng.u32() & 1) ? (uint8_t)(1 + c.rng.below(255)) : 0;
        engine2[0xBAB] = (c.rng.u32() & 1) ? (uint8_t)(1 + c.rng.below(255)) : 0;
        lab::putp(sysB, 0x98, (c.rng.u32() & 1) ? (void*)sys.engine : (void*)engine2);

        uint32_t flag;
        switch (c.rng.below(5)) {
            case 0: flag = 0; break;
            case 1: flag = 1; break;
            case 2: flag = 0x100; break;
            case 3: flag = 0xFFFFFF00u; break;
            default: flag = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, child, flag); },
                  [&] { return h2::impl::ZGROUP_vf157(self, nullptr, child, flag); });
    }
}
