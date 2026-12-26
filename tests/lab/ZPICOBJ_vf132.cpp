// Differential test: ZPICOBJ_vf132 (0x0044B780) + global 0x006A8C88 (the assert handler pointer). Mocks: slot 12 of the picture-source object at this+0x33 (first call:
// returns the texel table t, second: the palette; logs the argument), this's slot 131 (logs the 3 args, scripted full EAX) and slot 133 (logs the table pointer, ix, iy,
// w, writes exactly ONE scripted byte through each of its 4 pointers - as the real 0x44B6B0 does - and logs nothing of their addresses: two are stack slots).
// The game's __ftol (0x5A145C) runs for real on both sides. The handler global is set per case to a naked mock (logs EAX, ECX, EDX at entry) or to 0 (INT3 path: a
// vectored handler steps over the breakpoint for the original and the reimplementation alike).
// Inputs: w, h in -1..8 (incl. 0/1/2: clamping to w-2 / h-2), uv in [-0.3, 1.3] + specials (NaN, inf, huge), this[0x2F] around 0xFF/0x100 and negative, a3 null / not.
#include "lab.h"
#include "../../src/engine/ZPICOBJ_vf132.cpp"

namespace p132 {
uint8_t* g_tbl = nullptr;
uint8_t* g_pal = nullptr;
void* __fastcall M12(void* self, void*, uint32_t a) {
    const bool first = lab::g_env.log.empty();
    lab::rec(12, self, a);
    return first ? (void*)g_tbl : (void*)g_pal;
}
uint32_t __fastcall M133(void* self, void*, uint32_t t, uint32_t ix, uint32_t iy, uint32_t w, uint8_t* c3, uint8_t* c2, uint8_t* c0, uint8_t* c1) {
    lab::rec(133, self, t, ix, iy, w);
    *c3 = (uint8_t)lab::ret32();
    *c2 = (uint8_t)lab::ret32();
    *c0 = (uint8_t)lab::ret32();
    *c1 = (uint8_t)lab::ret32();
    return lab::ret32();
}
void __cdecl H(uint32_t eax, uint32_t ecx, uint32_t edx) { lab::rec(0x006A8C88u, nullptr, eax, ecx, edx); }
__declspec(naked) void Handler() {
    __asm {
        push edx
        push ecx
        push eax
        call H
        add  esp, 12
        ret
    }
}
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace p132

LAB_TEST(0x0044B780, 628, ZPICOBJ_vf132) {
    using namespace p132;
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, void*);
    const Fn original = (Fn)0x0044B780;
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    lab::g_env.log.reserve(1 << 16);
    alignas(16) static uint8_t self[0x40], src[0x10], tblk[0x300], pal[0x400], uv[0x10], out[0x10];
    g_tbl = tblk + 0x80;
    g_pal = pal;
    lab::MockVT vSelf, vSrc;
    vSelf.set(131, (void*)&lab::MockU32<131, uint32_t, uint32_t, uint32_t>::fn);
    vSelf.set(133, (void*)&M133);
    vSrc.set(12, (void*)&M12);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(tblk, sizeof tblk);
    sc.add(pal, sizeof pal);
    sc.add(uv, sizeof uv);
    sc.add(out, sizeof out);
    sc.global(0x006A8C88, 4);
    static const uint32_t kS[] = {0xFFu, 0x100u, 0x80000000u, 0x7FFFFFFFu, 0u, 0xFFFFFFFFu, 0x101u, 0xFEu};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, tblk, sizeof tblk);
        lab::fill(c.rng, pal, sizeof pal);
        lab::fill(c.rng, uv, sizeof uv);
        lab::fill(c.rng, out, sizeof out);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        lab::putp(self, 0, vSelf.slot);
        lab::putp(self, 0x33, src);
        lab::putp(src, 0, vSrc.slot);
        const uint32_t sel = c.rng.u32();
        if (sel & 1) lab::put32(self, 0x2F, kS[(sel >> 1) % 8]);
        const int16_t w = (int16_t)((int)c.rng.below(10) - 1), h = (int16_t)((int)c.rng.below(10) - 1);
        memcpy(g_tbl, &w, 2);
        memcpy(g_tbl + 2, &h, 2);
        for (int k = 0; k < 2; ++k) {
            const uint32_t r = c.rng.u32();
            if ((r & 7) == 0) lab::put32(uv, 4 * k, lab::specialF32(c.rng));
            else lab::putF(uv, 4 * k, c.rng.f(-0.3f, 1.3f));
        }
        void* a3 = ((sel >> 4) & 1) ? nullptr : (void*)out;
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, uv, a2, a3); }, [&] { return h2::impl::ZPICOBJ_vf132(self, nullptr, uv, a2, a3); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
