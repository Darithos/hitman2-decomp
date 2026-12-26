// Differential test: ZSNDOBJ_vf110 (0x00454A30): stream loader with a switch (jump table, 4 cases + a default that calls the global handler [0x006A8C88] or executes INT3), x87 compare
// (FCOMP + FNSTSW + TEST AH,0x44 + JP) and a float block, ending in a call of the partial-EAX callee 0x005BF900 with a path-dependent EAX.
//   * g_pSysInterface = SysIf fixture (+0x189C zero a quarter of the time, +0x98 -> the engine block); IsLoading 0x0041CBC0 (site 0x00454A5A) is a NAKED mock: AL scripted (0 / non-zero), the
//     rest of EAX = its entry EAX (= the sys pointer in the original) or a scripted value -> mine must preload EAX = sys;
//   * 0x005C0460 / 0x005C0150 / 0x005C0240 (the stream reads): __fastcall mocks (stream, ptr, 1) that log the stream, the count and the pointer as an offset into the descriptor block (or a
//     marker for the stack locals, whose addresses differ between the two runs) and write one scripted dword into *ptr: small ints for the switch (0..5 and others), 0 / non-zero for the flags,
//     floats incl. 0.0 (the FCOMP-equal path), -0, NaN, inf for the float block;
//   * 0x005BF8E0 (peek, full-EAX writer): returns AL = 3 half of the time, junk in bits 8..31; 0x005BF900 (skip): NAKED, returns its entry EAX unchanged or a scripted value;
//   * the stub 0x0047E340 is mocked; [0x006A8C88] is a naked-free logging handler or 0 (INT3, resumed by a vectored handler that logs; both sides execute it).
// Full EAX compared; the x87 status word is compared too (Fnclex before each run). Run at FNLAB_PC=24 / 53 / 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSNDOBJ_vf110.cpp"

namespace {
alignas(16) uint8_t g_self[0x40], g_obj[0x100], g_stream[0x40];
volatile bool g_vehOn = false;

LONG CALLBACK IntVeh(EXCEPTION_POINTERS* e) {
    if (!g_vehOn || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCC00CC00u, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
void Handler() { lab::rec(0x006A8C88u, nullptr); }

__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }

uint32_t classify(const void* p) {
    const uintptr_t a = (uintptr_t)p, b = (uintptr_t)g_obj;
    return (a >= b && a < b + sizeof g_obj) ? (uint32_t)(a - b) : 0xFFFFFFFFu;
}
uint32_t scriptedDword() {
    lab::Rng& r = lab::g_env.ret;
    static const uint32_t k[] = {0, 1, 2, 3, 4, 5, 6, 0xFFFFFFFFu, 0x80000000u};
    const uint32_t m = r.below(12);
    return m < 9 ? k[m] : r.u32();
}
uint32_t scriptedFloat() {
    lab::Rng& r = lab::g_env.ret;
    switch (r.below(8)) {
        case 0: case 1: return 0u;
        case 2: case 3: case 4: { const float f = r.f(-5.0f, 5.0f); uint32_t u; memcpy(&u, &f, 4); return u; }
        default: return lab::specialF32(r);
    }
}
uint32_t __fastcall StreamRead(void* self, void*, uint32_t* ptr, uint32_t count) {                 // 0x005C0460
    lab::rec(0x005C0460u, self, classify(ptr), count);
    *ptr = scriptedDword();
    return lab::ret32();
}
uint32_t __fastcall StreamReadThunk(void* self, void*, uint32_t* ptr, uint32_t count) {            // 0x005C0240
    lab::rec(0x005C0240u, self, classify(ptr), count);
    *ptr = scriptedDword();
    return lab::ret32();
}
uint32_t __fastcall StreamReadF(void* self, void*, uint32_t* ptr, uint32_t count) {                // 0x005C0150
    lab::rec(0x005C0150u, self, classify(ptr), count);
    *ptr = scriptedFloat();
    return lab::ret32();
}
uint32_t __fastcall Peek(void* self, void*) {                                                        // 0x005BF8E0
    lab::rec(0x005BF8E0u, self);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 0x100) ? 3u : (lab::ret32() & 0xFF));
}
// 0x0041CBC0 IsLoading: AL only. entry EAX kept in bits 8..31
uint32_t __cdecl IsLoadingImpl(uint32_t eaxIn, uint32_t self) {
    lab::rec(0x0041CBC0u, (const void*)(uintptr_t)self);
    const uint32_t r = lab::ret32();
    switch (r % 3) { case 0: return eaxIn; case 1: return (eaxIn & 0xFFFFFF00u) | 1u; default: return (eaxIn & 0xFFFFFF00u); }
}
__declspec(naked) void IsLoadingMock() { __asm { push ecx
                                                  push eax
                                                  call IsLoadingImpl
                                                  add  esp, 8
                                                  ret } }
// 0x005BF900 SkipRecord: pass-through of the entry EAX or scripted
uint32_t __cdecl SkipImpl(uint32_t eaxIn, uint32_t self) {
    lab::rec(0x005BF900u, (const void*)(uintptr_t)self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void SkipMock() { __asm { push ecx
                                            push eax
                                            call SkipImpl
                                            add  esp, 8
                                            ret } }
} // namespace

LAB_TEST(0x00454A30, 499, ZSNDOBJ_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00454A30;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, uint32_t>::fn);
    cm.mock(0x0041CBC0, (void*)&IsLoadingMock);
    cm.mock(0x005C0460, (void*)&StreamRead);
    cm.mock(0x005C0150, (void*)&StreamReadF);
    cm.mock(0x005C0240, (void*)&StreamReadThunk);
    cm.mock(0x005BF8E0, (void*)&Peek);
    cm.mock(0x005BF900, (void*)&SkipMock);
    cm.sites({0x00454A3C, 0x00454A5A, 0x00454A7B, 0x00454AD9, 0x00454AE9, 0x00454AF9, 0x00454B09, 0x00454B19, 0x00454B20, 0x00454B32, 0x00454B39,
              0x00454B57, 0x00454B76, 0x00454B84, 0x00454BCE, 0x00454BE6, 0x00454C01, 0x00454C16});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self); sc.add(g_obj, sizeof g_obj); sc.add(g_stream, sizeof g_stream);
    sys.declare(sc);
    sc.global(0x006A8C88, 4);
    PVOID veh = AddVectoredExceptionHandler(1, IntVeh);
    g_vehOn = true;
    uint32_t swO = 0, swM = 0;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self); lab::fill(c.rng, g_obj, sizeof g_obj); lab::fill(c.rng, g_stream, sizeof g_stream);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        const uint32_t sel = c.rng.below(8);
        if (sel == 0) lab::put32(sys.blk, 0x189C, 0u);
        else if (sel == 1) lab::put32(sys.blk, 0x189C, 1u);
        lab::putp(g_self, 0x18, (c.rng.below(10) == 0) ? nullptr : g_obj);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(g_self, g_stream); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZSNDOBJ_vf110(g_self, nullptr, g_stream); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word");
    }
    g_vehOn = false;
    RemoveVectoredExceptionHandler(veh);
}
