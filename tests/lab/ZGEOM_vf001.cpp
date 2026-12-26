// Differential test: ZGEOM_vf001 (0x0043C1A0) against the original code. Lab v2 + globals: g_pSysInterface (0x006A8C64, sysif.h; only [+0x38] is read) and g_pSysMem (0x006A8C58, a pointer to block
// A with a MockVT: slot 2 = allocator, slot 45 = release). Mocked: 0x005ADE50 (list constructor, site 0x0043C20F) and 0x0040D7D0 (site 0x0043C2E0; it logs its ECX symbolically when that is the
// address of the local iterator buffer), and the virtual slots of the objects:
//   A.vf2(0x1C)   naked: EAX at the call = A's vtable pointer; it hands that back when it is a valid object (A's MockVT slot 0 points at D's vtable, so the table itself is a usable D) or returns D[0]/D[1]
//   D.vf1(1)      naked: EAX at the call = the item pointer; hands it back when it is one of the item blocks, else one of three node blocks
//   S.vf18(&b1)   writes all 12 bytes of the iterator buffer;  S.vf21(&b1) naked: EAX = &b1 (first call; never handed back: it is dereferenced) or S's vtable pointer (later calls; handed back when the
//                 vtable block is a usable item: its slots 1/3/4/5 hold the item fields); returns 0 after a few items
//   IL.vf18(&b2) / IL.vf20(&b2) naked: writes the 12 bytes, b2[0] zero / non-zero (the original reads it AFTER the call); EAX = &b2 handed back (logged symbolically by the 0x40D7D0 mock)
//   A.vf45(x)     logs x (x is [node+0xC], [node+0x10] or the 0x40D7D0 result)
// Every mock sometimes REWRITES memory the function re-reads: [this+0x10], [a1+0x10], the S pointers of the E blocks, the D pointers, [node+0x10], and the global g_pSysMem itself (A <-> A2: the
// original reads the vtable of the inner loop BEFORE the 0x40D7D0 call and the object pointer AFTER it). The x87 status word after each case is compared (FILD / FMUL / FSTP).
// Not driven: the allocator returning 0 (null D: the next instruction dereferences page 0), item +0x14 = 0 IS driven (the sub-list is skipped).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf001.cpp"

namespace {
alignas(16) uint8_t g_self[0x40], g_E1[0x40], g_E1b[0x40], g_a1[0x40], g_E2[0x40], g_E2b[0x40];
alignas(16) uint8_t g_S[2][0x40], g_A[0x40], g_A2[0x40], g_D[2][0x40], g_node[3][0x40], g_item[3][0x40], g_IL[3][0x40];
lab::MockVT g_vtA, g_vtA2, g_vtS[2], g_vtD[2], g_vtIL;
lab::Scene* g_sc = nullptr;
int g_cnt20 = 0, g_cnt21 = 0;
uint32_t g_lastB2 = 0;

uint32_t B(const void* p) { return (uint32_t)(uintptr_t)p; }
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }

void Perturb() {
    const uint32_t k = lab::ret32();
    if (k & 0x01) {
        uint8_t* const e = (k & 0x02) ? g_E1b : g_E1;
        if (lab::get32(e, 0x14) == 0) lab::putp(e, 0x14, g_D[(k >> 14) & 1]);              // a null D would be dereferenced by the original next
        lab::putp(g_self, 0x10, e);
    }
    if (k & 0x04) {
        uint8_t* const e = (k & 0x08) ? g_E2b : g_E2;
        if (lab::get32(e, 0x14) == 0) lab::putp(e, 0x14, g_S[(k >> 6) & 1]);              // a null S would be dereferenced by the original next
        lab::putp(g_a1, 0x10, e);
    }
    if (k & 0x10) lab::putp((k & 0x20) ? g_E2b : g_E2, 0x14, g_S[(k >> 6) & 1]);
    if (k & 0x80) lab::putp(g_node[(k >> 8) % 3], 0x10, g_IL[(k >> 10) % 3]);
    if (k & 0x1000) lab::putp((k & 0x2000) ? g_E1b : g_E1, 0x14, g_D[(k >> 14) & 1]);
    if (k & 0x10000) g_sc->setG<uint32_t>(0x006A8C58, B((k & 0x20000) ? g_A2 : g_A));
}
// ---- A (allocator / pool): slot 2 naked pass-through, slot 45
uint32_t __cdecl H2(void* self, uint32_t eaxIn, uint32_t size) {
    lab::rec(2, self, size);
    const uint32_t r = lab::ret32();
    Perturb();
    if ((r & 3) == 0 && eaxIn == B(g_vtA.slot)) return eaxIn;
    if ((r & 3) == 0 && eaxIn == B(g_vtA2.slot)) return eaxIn;
    return B(g_D[(r >> 4) & 1]);
}
__declspec(naked) void Mock2() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H2
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall Slot45(void* self, void*, uint32_t x) {
    lab::rec(45, self, x);
    Perturb();
    return lab::ret32();
}
// ---- D.vf1
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t a0) {
    lab::rec(1, self, a0);
    const uint32_t r = lab::ret32();
    Perturb();
    for (int i = 0; i < 3; ++i) if ((r & 3) == 0 && eaxIn == B(g_item[i])) return eaxIn;
    return B(g_node[(r >> 4) % 3]);
}
__declspec(naked) void Mock1() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1
        add  esp, 12
        ret  4
    }
}
// ---- iterator reset (S and IL, slot 18): the whole 12-byte buffer
uint32_t __fastcall Slot18(void* self, void*, uint32_t* buf) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) buf[i] = lab::ret32();
    Perturb();
    return lab::ret32();
}
// ---- S.vf21 (next item)
uint32_t __cdecl H21(void* self, uint32_t eaxIn, uint32_t* buf) {
    lab::rec(21, self);
    for (int i = 0; i < 3; ++i) buf[i] = lab::ret32();
    const uint32_t r = lab::ret32();
    Perturb();
    if (++g_cnt21 > 5 || (r & 3) == 0) return 0u;
    if ((r & 4) && (eaxIn == B(g_vtS[0].slot) || eaxIn == B(g_vtS[1].slot))) return eaxIn;
    return B(g_item[(r >> 4) % 3]);
}
__declspec(naked) void Mock21() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H21
        add  esp, 12
        ret  4
    }
}
// ---- IL.vf20
uint32_t __cdecl H20(void* self, uint32_t eaxIn, uint32_t* buf) {
    lab::rec(20, self);
    g_lastB2 = B(buf);
    for (int i = 0; i < 3; ++i) buf[i] = lab::ret32();
    const uint32_t r = lab::ret32();
    if (++g_cnt20 > 8 || (r & 3) == 0) buf[0] = 0; else buf[0] |= 1;
    Perturb();
    if (r & 4) return eaxIn;                    // &b2 handed back
    return (r & 8) ? 0u : (lab::ret32() | 2u);
}
__declspec(naked) void Mock20() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M40D7D0(void* ecxv, void*) {
    lab::rec(0x0040D7D0, nullptr, (uint32_t)(uintptr_t)ecxv == g_lastB2 ? 0xB2B2B2B2u : (uint32_t)(uintptr_t)ecxv);
    Perturb();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043C1A0, 409, ZGEOM_vf001) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0043C1A0;
    lab::SysIf sys;
    g_vtA.set(2, (void*)&Mock2);   g_vtA.set(45, (void*)&Slot45);   g_vtA.slot[0] = g_vtD[0].slot;
    g_vtA2.set(2, (void*)&Mock2);  g_vtA2.set(45, (void*)&Slot45);  g_vtA2.slot[0] = g_vtD[0].slot;
    for (auto& v : g_vtD) v.set(1, (void*)&Mock1);
    for (auto& v : g_vtS) { v.set(18, (void*)&Slot18); v.set(21, (void*)&Mock21); }
    g_vtIL.set(18, (void*)&Slot18);
    g_vtIL.set(20, (void*)&Mock20);
    lab::CallMocks cm;
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.sites({0x0043C20F, 0x0043C2E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    g_sc = &sc;
    sc.add(g_self, sizeof g_self); sc.add(g_E1, sizeof g_E1); sc.add(g_E1b, sizeof g_E1b);
    sc.add(g_a1, sizeof g_a1); sc.add(g_E2, sizeof g_E2); sc.add(g_E2b, sizeof g_E2b);
    for (auto& b : g_S) sc.add(b, sizeof b);
    sc.add(g_A2, sizeof g_A2);
    for (auto& b : g_D) sc.add(b, sizeof b);
    for (auto& b : g_node) sc.add(b, sizeof b);
    for (auto& b : g_item) sc.add(b, sizeof b);
    for (auto& b : g_IL) sc.add(b, sizeof b);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, g_A, sizeof g_A);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self); lab::fill(c.rng, g_E1, sizeof g_E1); lab::fill(c.rng, g_E1b, sizeof g_E1b);
        lab::fill(c.rng, g_a1, sizeof g_a1); lab::fill(c.rng, g_E2, sizeof g_E2); lab::fill(c.rng, g_E2b, sizeof g_E2b);
        for (auto& b : g_S) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, g_A, sizeof g_A); lab::fill(c.rng, g_A2, sizeof g_A2);
        for (auto& b : g_D) lab::fill(c.rng, b, sizeof b);
        for (auto& b : g_node) lab::fill(c.rng, b, sizeof b);
        for (auto& b : g_item) lab::fill(c.rng, b, sizeof b);
        for (auto& b : g_IL) lab::fill(c.rng, b, sizeof b);
        sys.fill(c.rng);
        if (c.rng.below(4) == 0) lab::put32(sys.blk, 0x38, c.rng.below(3) == 0 ? 0u : (uint32_t)(int32_t)(c.rng.below(2000000) - 1000000));
        sc.globalPtr(0x006A8C58, g_A, 0);
        lab::putp(g_A, 0, g_vtA.slot);
        lab::putp(g_A2, 0, g_vtA2.slot);
        for (int k = 0; k < 2; ++k) { lab::putp(g_S[k], 0, g_vtS[k].slot); lab::putp(g_D[k], 0, g_vtD[k].slot); }
        for (auto& il : g_IL) lab::putp(il, 0, g_vtIL.slot);
        // S vtable blocks double as items (slots 1, 3, 4, 5 = +4, +0xC, +0x10, +0x14)
        for (auto& v : g_vtS) { v.slot[1] = (void*)(uintptr_t)c.rng.u32(); v.slot[3] = (void*)(uintptr_t)c.rng.u32(); v.slot[4] = (void*)(uintptr_t)c.rng.u32();
                                v.slot[5] = c.rng.below(3) == 0 ? nullptr : (void*)g_IL[c.rng.below(3)]; }
        // links
        lab::putp(g_self, 0x10, g_E1);
        lab::putp(g_E1, 0x14, g_D[c.rng.below(2)]);
        lab::putp(g_E1b, 0x14, g_D[c.rng.below(2)]);
        lab::putp(g_a1, 0x10, g_E2);
        lab::putp(g_E2, 0x14, g_S[c.rng.below(2)]);
        lab::putp(g_E2b, 0x14, g_S[c.rng.below(2)]);
        for (auto& it : g_item) lab::putp(it, 0x14, c.rng.below(4) == 0 ? nullptr : (void*)g_IL[c.rng.below(3)]);
        for (auto& nd : g_node) lab::putp(nd, 0x10, g_IL[c.rng.below(3)]);
        const uint32_t sel = c.rng.below(14);
        if (sel == 0) lab::put32(g_self, 0x10, 0);                                    // [this+0x10] == 0
        else if (sel == 1) lab::putp(g_a1, 0x10, nullptr);                            // [a1+0x10] == 0
        else if (sel == 2) lab::putp(g_E2, 0x14, nullptr);                            // source list pointer == 0
        g_cnt20 = g_cnt21 = 0; g_lastB2 = 0;
        uint32_t swO = 0, swM = 0;
        Fnclex();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_cnt20 = g_cnt21 = 0; g_lastB2 = 0; Fnclex(); const uint32_t r = original(g_self, g_a1); swO = FpuSw(); return r; },
                  [&] { g_cnt20 = g_cnt21 = 0; g_lastB2 = 0; Fnclex(); const uint32_t r = h2::impl::ZGEOM_vf001(g_self, nullptr, g_a1); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after");
    }
}
