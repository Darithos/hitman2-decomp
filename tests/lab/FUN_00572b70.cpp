// Differential test: FUN_00572b70 (0x00572B70, __thiscall, one stack argument p, RET 4; x87 FLD / FSTP copies) against the original. EAX compared
// in full.
// this (0x20): [this+0x1C] -> obj (a 0x700 block; only its address is passed on). p (0x40): p[+4] / p[+8] = input / output vectors (desc
// {elems**, start 0..5, count}); the input count is 0..10 (every element 0..8 present or missing), the output count 0..3. Element values: random,
// or a float special (signalling NaN 0x7F800001 / 0xFFBFFFFF, quiet NaN, +-inf, +-0, denormals, max) in half of the elements, so the FLD / FSTP
// copies are checked bit for bit (an integer copy keeps the sNaN, the x87 copy quiets it).
// Direct-call mocks (tests/lab/callmock.h, all __thiscall, pops from the callee's own RET n):
//   0x00567360 (RET 4, 11 sites): logs ECX (the element) and the type argument.
//   0x00572E80 (RET 8, site 0x00572D8D): logs ECX, obj and the 9 dwords of the frame buffer it receives; returns R (a 0x20 block).
//   0x005690D0 (RET 4, 6 sites): logs ECX and the value; returns its ECX like the real one (`mov eax,esi`).
//   0x00569110 (RET 4, 5 sites): logs ECX (the output desc) and the index; returns a random value (only handed on as ECX).
// [0x006A8C88]: a naked handler mock, non-null in every case (logs its entry EAX, returns random; the INT3 paths are the cov_waiver, rule (aa)).
// Run at FNLAB_PC 24 / 53 / 64 (x87 rule (av)); no x87 compare in the function (equal / NaN compare cases do not apply).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00572b70.cpp"

namespace {
alignas(16) uint8_t g_desc_572b70[2][0x300];
alignas(16) uint8_t g_ptrblk_572b70[2][0x10];
alignas(16) uint8_t g_arr_572b70[2][0x90];
alignas(16) uint8_t g_r_572b70[0x20];

uint32_t Special_572b70(lab::Rng& r) {
    static const uint32_t sp[] = {0x7F800001u, 0xFFBFFFFFu, 0x7FC00000u, 0xFFC00001u, 0x7F800000u, 0xFF800000u, 0x00000000u, 0x80000000u,
                                  0x00000001u, 0x807FFFFFu, 0x7F7FFFFFu, 0x3F800000u};
    return sp[r.below(sizeof sp / sizeof sp[0])];
}

uint8_t* BuildVec_572b70(lab::Rng& r, int k, uint32_t count, uint32_t start) {
    uint8_t* descbuf = g_desc_572b70[k];
    lab::fill(r, descbuf, sizeof g_desc_572b70[k]);
    lab::fill(r, g_ptrblk_572b70[k], sizeof g_ptrblk_572b70[k]);
    lab::fill(r, g_arr_572b70[k], sizeof g_arr_572b70[k]);
    uint8_t* desc = descbuf + 4 * r.below(16);
    lab::putp(desc, 0, g_ptrblk_572b70[k]);
    lab::put32(desc, 4, start);
    lab::put32(desc, 8, count);
    lab::putp(g_ptrblk_572b70[k], 0, g_arr_572b70[k]);
    for (int i = 0; i < 16; ++i)
        if (r.coin()) lab::put32(g_arr_572b70[k], i * 8, Special_572b70(r));
    return desc;
}

uint32_t g_hout_572b70 = 0;
void __cdecl HH_572b70(uint32_t eaxIn) {
    lab::rec(0x006A8C88, nullptr, eaxIn);
    g_hout_572b70 = lab::ret32();
}
__declspec(naked) void Handler_572b70() {     // `mov eax,[0x6A8C88] ; call eax`: no arguments, plain RET
    __asm {
        push eax
        call HH_572b70
        add  esp, 4
        mov  eax, dword ptr [g_hout_572b70]
        ret
    }
}

uint32_t __fastcall M567360_572b70(void* self, void*, uint32_t t) { lab::rec(0x00567360, self, t); return lab::ret32(); }
void* __fastcall M572E80_572b70(void* self, void*, void* obj, const uint32_t* buf) {
    lab::rec(0x00572E80, self, (uint32_t)(uintptr_t)obj, buf[0], buf[1], buf[2], buf[3]);
    lab::rec(0x00572E81, nullptr, buf[4], buf[5], buf[6], buf[7], buf[8]);
    return g_r_572b70;
}
void* __fastcall M5690D0_572b70(void* self, void*, uint32_t v) { lab::rec(0x005690D0, self, v); return self; }
uint32_t __fastcall M569110_572b70(void* self, void*, uint32_t k) { lab::rec(0x00569110, self, k); return lab::ret32(); }

typedef uint32_t(__thiscall* Fn_572b70)(void*, void*);
} // namespace

LAB_TEST(0x00572B70, 774, FUN_00572b70) {
    lab::CallMocks cm;
    cm.mock(0x00567360, (void*)&M567360_572b70);
    cm.mock(0x00572E80, (void*)&M572E80_572b70);
    cm.mock(0x005690D0, (void*)&M5690D0_572b70);
    cm.mock(0x00569110, (void*)&M569110_572b70);
    cm.sites({0x00572BAB, 0x00572BE4, 0x00572C1D, 0x00572C56, 0x00572C8F, 0x00572CC8, 0x00572D01, 0x00572D3A, 0x00572D73, 0x00572D8D, 0x00572DC4,
              0x00572DFE, 0x00572E0C, 0x00572E13, 0x00572E21, 0x00572E28, 0x00572E36, 0x00572E3D, 0x00572E4B, 0x00572E52, 0x00572E60, 0x00572E67});
    if (!cm.ok()) { c.fail("call mock setup failed"); return; }
    alignas(16) static uint8_t self[0x20], obj[0x700], p[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    for (int k = 0; k < 2; ++k) {
        sc.add(g_desc_572b70[k], sizeof g_desc_572b70[k]);
        sc.add(g_ptrblk_572b70[k], sizeof g_ptrblk_572b70[k]);
        sc.add(g_arr_572b70[k], sizeof g_arr_572b70[k]);
    }
    sc.add(g_r_572b70, sizeof g_r_572b70);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, g_r_572b70, sizeof g_r_572b70);
        if (c.rng.coin()) lab::put32(p, 0, Special_572b70(c.rng));   // the handler paths read p as the element
        lab::putp(self, 0x1C, obj);
        const uint32_t nIn = c.rng.below(11), nOut = c.rng.below(4);
        uint8_t* din = BuildVec_572b70(c.rng, 0, nIn, c.rng.below(6));
        uint8_t* dout = BuildVec_572b70(c.rng, 1, nOut, c.rng.below(6));
        lab::putp(p, 4, din);
        lab::putp(p, 8, dout);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&Handler_572b70);
        lab::Both(c, sc, c.rng.u32(), [&] { return reinterpret_cast<Fn_572b70>(0x00572B70)(self, p); },
                  [&] { return h2::impl::FUN_00572b70(self, nullptr, p); });
    }
}
