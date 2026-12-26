// Differential test: FUN_005f8e20 (0x005F8E20) against the original code. __thiscall, one stack argument (the stream), RET 4.
// The six .rdata function-pointer dwords 0x00664448 / 0x006643FC / 0x006643E0 / 0x00664410 (pristine 0x0042BDE0: read 4 bytes), 0x00664400 (0x0042BEA0: read 12 bytes) and
// 0x00664454 (0x0042C010: stream->vf10(value)) are patched to logging mocks (each its own tag, thiscall RET 4 like the targets: __fastcall(stream, edx, p)) and restored.
//   LIMIT: the real readers never run; each mock writes scripted bytes into the destination (4 or 12 bytes) so the post-state shows every destination; the count read into
//   this+0x80C is scripted to -1 .. 3 so the node loop runs 0 .. 3 times (and the signed `jle` / `jl` see a negative count).
// Direct mocks: 0x005F8DA0 (site 0x005F8E2D, thiscall plain RET), 0x005F9720 (sites 0x005F8F61 / 0x005F8F7E / 0x005F8F9B, thiscall RET 4: logs ECX = [[0x006A8C64]+0x189C]+0x852
// and the stream; its EAX is stored into the node). Stream vtable: slot 6 (+0x18, two arguments) is a naked pass-through that logs its ENTRY EAX and returns either it or a
// scripted value (callee-EAX rule; the result of the last call is the function's EAX). g_pSysInterface through lab::SysIf. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005f8e20.cpp"

namespace {
uint8_t* g_ukc_8e20_self = nullptr;
struct ukc_8e20_DwordPatch {
    uintptr_t slot; uint32_t old;
    ukc_8e20_DwordPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~ukc_8e20_DwordPatch() { memcpy((void*)slot, &old, 4); }
};
void ukc_8e20_put(uint8_t* p, uint32_t n) {
    if (p == g_ukc_8e20_self + 0x80C) { const uint32_t v = lab::ret32() % 5 - 1; memcpy(p, &v, 4); return; }
    for (uint32_t k = 0; k < n; k += 4) { const uint32_t v = lab::ret32(); memcpy(p + k, &v, 4); }
}
template <uint32_t TAG, uint32_t N> struct ukc_8e20_Rd {
    static uint32_t __fastcall fn(void* stream, void*, uint8_t* p) { lab::rec(TAG, stream, (uint32_t)(uintptr_t)p); ukc_8e20_put(p, N); return lab::ret32(); }
};
uint32_t __fastcall ukc_8e20_M4454(void* stream, void*, uint32_t v) { lab::rec(0x00664454, stream, v); return lab::ret32(); }
uint32_t __fastcall ukc_8e20_M8DA0(void* ecx, void*) { lab::rec(0x005F8DA0, ecx); return lab::ret32(); }
uint32_t __fastcall ukc_8e20_M9720(void* ecx, void*, uint32_t s) { lab::rec(0x005F9720, ecx, s); return lab::ret32(); }
uint32_t __fastcall ukc_8e20_V6Impl(void* ecx, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(6, ecx, eaxIn, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : r;
}
__declspec(naked) void ukc_8e20_V6() {
    __asm {
        mov  edx, eax
        jmp  ukc_8e20_V6Impl
    }
}
} // namespace

LAB_TEST(0x005F8E20, 566, FUN_005f8e20) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005F8E20;
    ukc_8e20_DwordPatch p0(0x00664448, (void*)&ukc_8e20_Rd<0x00664448, 4>::fn);
    ukc_8e20_DwordPatch p1(0x006643FC, (void*)&ukc_8e20_Rd<0x006643FC, 4>::fn);
    ukc_8e20_DwordPatch p2(0x006643E0, (void*)&ukc_8e20_Rd<0x006643E0, 4>::fn);
    ukc_8e20_DwordPatch p3(0x00664410, (void*)&ukc_8e20_Rd<0x00664410, 4>::fn);
    ukc_8e20_DwordPatch p4(0x00664400, (void*)&ukc_8e20_Rd<0x00664400, 12>::fn);
    ukc_8e20_DwordPatch p5(0x00664454, (void*)&ukc_8e20_M4454);
    lab::CallMocks cm;
    cm.mock(0x005F8DA0, (void*)&ukc_8e20_M8DA0);
    cm.mock(0x005F9720, (void*)&ukc_8e20_M9720);
    cm.sites({0x005F8E2D, 0x005F8F61, 0x005F8F7E, 0x005F8F9B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x900], items[3 * 0xE0 + 0x10], hdr[0x20], stream[0x20];
    g_ukc_8e20_self = self;
    lab::MockVT svt;
    svt.set(6, (void*)&ukc_8e20_V6);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(items, sizeof items);
    sc.add(hdr, sizeof hdr);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, items, sizeof items);
        lab::fill(c.rng, hdr, sizeof hdr);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::putp(self, 0, hdr);
        lab::putp(self, 8, items);
        lab::putp(stream, 0, svt.slot);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, stream); },
                  [&] { return h2::impl::FUN_005f8e20(self, nullptr, stream); });
    }
}
