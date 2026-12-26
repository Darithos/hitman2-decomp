// Differential test: ZItem_vf083 (0x004736E0) against the original code. Lab v2 + g_pSysInterface fixture (sysif.h). The original has a 0x41D0-byte frame (__chkstk at 0x4736FA runs for
// real, it is plain CRT code): iter (S+8), local1 (S+0x14), local2 (S+0x94) and the big buffer local3 (S+0x114) are handed to game code by address; the stack addresses differ between original and
// ours, so every mock logs (pointer - frame base) where the base is learnt from the first frame pointer it sees (vf113: local1 or local2 depending on the path; the 0x5B1260 ctor: local3), and
// every mock that receives such a pointer fills the WHOLE rest of the frame behind it with memset + random dwords (R2; nothing in the function reads the frame back).
// Direct calls mocked: 0x43E670, 0x473F90, 0x5B3060, 0x5B28D0, 0x5B1260, 0x5B0A10 (ECX = local3, 2 stack args), 0x424330, 0x40D7D0, 0x5B12D0. Virtual slots: three MockVTs - this (87, 113, 127, 177,
// 178, 179 (3 args), 183), the EDI object (179, 2 args) and the list object (17, 18, 21: the iteration yields 0..4 elements). 127 / 177 / 178 are NAKED pass-through mocks that return their entry
// EAX (the destructor result / the vtable pointer / the first vf177 result) unchanged some of the time, so the original's EAX at those calls is what the thunks must reproduce.
// The second vf177 mock sometimes swaps this's vtable pointer to a clone whose slot 178 logs differently (the original calls vf178 through the vtable it cached BEFORE the call), and the list
// iteration mocks (17, 21) sometimes switch this->0x78 to a second list object (re-reads). The first 3000 (single-stepped) cases fill only 0x200 bytes behind a frame pointer (a 16 KB memset is
// stepped per iteration), the later ones the whole room (R2).
// Paths: vf177 = 0 (ZString #1), vf177 != 0 with vf178 AL = 0 (ZString #2), vf178 AL != 0 (the long path; this->0x78 null a quarter of the time, EDI = GeomRefToPtr result null sometimes).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf083.cpp"

namespace {
uint8_t* g_base = nullptr;
uint32_t g_off113 = 0;
int g_c177 = 0;
bool g_wantZero = false, g_wantAL0 = false;
uint32_t g_N = 0, g_m = 0;
uint8_t* g_elemRec[2];
uint8_t* g_elemData[2];
constexpr uint32_t FRAME = 0x41D0;
bool g_bigFill = false;
uint8_t* g_self = nullptr;
uint8_t* g_listB = nullptr;
void* g_vtB = nullptr;
inline uint32_t relp(uint32_t p) { return p - (uint32_t)(uintptr_t)g_base; }
void fillFrom(uint32_t p) {                                           // everything behind p up to the frame end: memset + a few random dwords
    uint8_t* e = g_base + FRAME;
    uint8_t* q = (uint8_t*)(uintptr_t)p;
    if (q < g_base || q >= e) return;
    size_t n = (size_t)(e - q);
    if (!g_bigFill && n > 0x200) n = 0x200;                           // the traced (single-stepped) phase stays short: a memset of 16 KB is stepped per iteration; the untraced phase fills the whole room
    memset(q, (int)(lab::ret32() & 0xFF), n);
    for (int i = 0; i < 4 && q + 4 * (i + 1) <= e; ++i) lab::put32(q, 4 * i, lab::ret32());
}

uint32_t __cdecl H177(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(177, (void*)(uintptr_t)ecx);
    const uint32_t r = lab::ret32();
    if (++g_c177 == 1) {
        g_off113 = g_wantZero ? 0x0Cu : 0x8Cu;
        if (g_wantZero) return 0u;
        return (r & 1) ? eaxIn : (r | 2u);                                // eaxIn = the vtable pointer: non-zero
    }
    if (g_c177 == 2 && (r & 4)) lab::putp(g_self, 0, g_vtB);                 // the original calls vf178 through the vtable pointer it cached BEFORE this call
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M177() { __asm { push eax
                                          push ecx
                                          call H177
                                          add  esp, 8
                                          ret } }
uint32_t __cdecl H178(uint32_t ecx, uint32_t eaxIn, uint32_t arg) {
    lab::rec(178, (void*)(uintptr_t)ecx, arg);
    const uint32_t r = lab::ret32();
    if ((r & 2) && (((eaxIn & 0xFF) == 0) == g_wantAL0)) return eaxIn;     // only AL decides: pass the entry EAX through when it gives the wanted AL
    return (lab::ret32() & 0xFFFFFF00u) | (g_wantAL0 ? 0u : ((r >> 8) | 1u) & 0xFFu);
}
uint32_t __cdecl H178b(uint32_t ecx, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x2178, (void*)(uintptr_t)ecx, arg);
    return (lab::ret32() & 0xFFFFFF00u) | (g_wantAL0 ? 0u : 1u);
}
__declspec(naked) void M178b() { __asm { push dword ptr [esp + 4]
                                          push eax
                                          push ecx
                                          call H178b
                                          add  esp, 12
                                          ret  4 } }
__declspec(naked) void M178() { __asm { push dword ptr [esp + 4]
                                          push eax
                                          push ecx
                                          call H178
                                          add  esp, 12
                                          ret  4 } }
uint32_t __cdecl H127(uint32_t ecx, uint32_t eaxIn, uint32_t arg) {
    lab::rec(127, (void*)(uintptr_t)ecx, arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M127() { __asm { push dword ptr [esp + 4]
                                          push eax
                                          push ecx
                                          call H127
                                          add  esp, 12
                                          ret  4 } }
uint32_t __fastcall M113(void* self, void*, uint32_t p, uint32_t n) {
    g_base = (uint8_t*)(uintptr_t)p - g_off113;
    lab::rec(113, self, relp(p), n);
    fillFrom(p);
    return lab::ret32();
}
uint32_t __fastcall M87(void* self, void*, uint32_t w, uint32_t p) { lab::rec(87, self, w, relp(p)); fillFrom(p); return lab::ret32(); }
uint32_t __fastcall M183(void* self, void*) { lab::rec(183, self); return lab::ret32(); }
uint32_t __fastcall M179this(void* self, void*, uint32_t a, uint32_t b, uint32_t c) { lab::rec(179, self, a, b, c); return lab::ret32(); }
uint32_t __fastcall M179edi(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x1179, self, a, b); return lab::ret32(); }
uint32_t __fastcall M18(void* self, void*, uint32_t p) { lab::rec(18, self, relp(p)); g_m = 0; fillFrom(p); return lab::ret32(); }
uint32_t __fastcall M17(void* self, void*, uint32_t p) { lab::rec(17, self, relp(p)); const uint32_t r = lab::ret32(); if (r & 8) lab::putp(g_self, 0x78, g_listB); return r; }
uint32_t __fastcall M21(void* self, void*, uint32_t p) {
    lab::rec(21, self, relp(p));
    const uint32_t k = g_m++;
    if (lab::ret32() & 8) lab::putp(g_self, 0x78, g_listB);
    return k < g_N ? (uint32_t)(uintptr_t)g_elemRec[k & 1] : 0u;
}
uint32_t __fastcall M5B3060(void* self, void*) { lab::rec(0x005B3060u, self); return lab::ret32(); }
uint32_t __fastcall M5B28D0(void* self, void*) { lab::rec(0x005B28D0u, nullptr, relp((uint32_t)(uintptr_t)self)); return lab::ret32(); }
uint32_t __fastcall M5B1260(void* self, void*) {
    g_base = (uint8_t*)self - 0x10C;
    lab::rec(0x005B1260u, nullptr, relp((uint32_t)(uintptr_t)self));
    fillFrom((uint32_t)(uintptr_t)self);
    return lab::ret32();
}
uint32_t __fastcall M5B0A10(void* self, void*, uint32_t fmt, uint32_t val) {
    lab::rec(0x005B0A10u, nullptr, relp((uint32_t)(uintptr_t)self), fmt, val);
    fillFrom((uint32_t)(uintptr_t)self);
    return lab::ret32();
}
uint32_t __fastcall M5B12D0(void* self, void*) { lab::rec(0x005B12D0u, nullptr, relp((uint32_t)(uintptr_t)self)); return lab::ret32(); }
uint32_t __fastcall M40D7D0(void* self, void*) {
    lab::rec(0x0040D7D0u, self);
    return (uint32_t)(uintptr_t)g_elemData[lab::ret32() & 1];
}
}

LAB_TEST(0x004736E0, 483, ZItem_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004736E0;
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&lab::MockU32<0x0043E670>::fn);
    cm.mock(0x00473F90, (void*)&lab::MockU32<0x00473F90>::fn);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x005B1260, (void*)&M5B1260);
    cm.mock(0x005B0A10, (void*)&M5B0A10);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x005B12D0, (void*)&M5B12D0);
    cm.sites({0x00473703, 0x0047370A, 0x0047373B, 0x0047377C, 0x00473793, 0x004737C2, 0x004737E2, 0x0047380F, 0x00473842, 0x004738A7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objE[2][0x40];
    alignas(16) uint8_t listObj[0x40];
    alignas(16) uint8_t elemRec[2][0x10];
    alignas(16) uint8_t elemData[2][0x90];
    alignas(16) uint8_t listB[0x40];
    lab::MockVT vtThis, vtE, vtL, vtB;
    vtThis.set(87, (void*)&M87);
    vtThis.set(113, (void*)&M113);
    vtThis.set(127, (void*)&M127);
    vtThis.set(177, (void*)&M177);
    vtThis.set(178, (void*)&M178);
    vtThis.set(179, (void*)&M179this);
    vtThis.set(183, (void*)&M183);
    for (int k = 0; k < 512; ++k) vtB.slot[k] = vtThis.slot[k];
    vtB.set(178, (void*)&M178b);
    vtE.set(179, (void*)&M179edi);
    vtL.set(17, (void*)&M17);
    vtL.set(18, (void*)&M18);
    vtL.set(21, (void*)&M21);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : objE) sc.add(o, sizeof o);
    sc.add(listObj, sizeof listObj);
    sc.add(listB, sizeof listB);
    g_self = self; g_listB = listB; g_vtB = vtB.slot;
    for (auto& o : elemRec) sc.add(o, sizeof o);
    for (auto& o : elemData) sc.add(o, sizeof o);
    sys.declare(sc);
    for (int k = 0; k < 2; ++k) { g_elemRec[k] = elemRec[k]; g_elemData[k] = elemData[k]; }
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& o : objE) lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, listObj, sizeof listObj);
        for (auto& o : elemRec) lab::fill(c.rng, o, sizeof o);
        for (auto& o : elemData) lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(self, 0, vtThis.slot);
        for (auto& o : objE) lab::putp(o, 0, vtE.slot);
        lab::putp(listObj, 0, vtL.slot);
        lab::fill(c.rng, listB, sizeof listB);
        lab::putp(listB, 0, vtL.slot);
        lab::putp(self, 0x78, c.rng.below(4) == 0 ? nullptr : (void*)listObj);
        lab::g_retPtrs.assign({nullptr, objE[0], objE[1], objE[0], objE[1]});
        const int pathSel = i % 3;
        g_wantZero = pathSel == 0;
        g_wantAL0 = pathSel == 1;
        g_N = c.rng.below(5);
        g_bigFill = c.traced >= 3000;
        lab::Both(c, sc, c.rng.u32(), [&] { g_base = nullptr; g_c177 = 0; g_m = 0; return original(self); },
                  [&] { g_base = nullptr; g_c177 = 0; g_m = 0; return h2::impl::ZItem_vf083(self, nullptr); });
    }
}
