// Differential test: ZUSERLIGHT_vf110 (0x00443970) against the original code (load the user light from a stream, push it to the light pool; x87).
//  * the stream reads (0x005C0240 / 0x005C0150, thiscall(stream, ptr, 1), RET 8) are mocked and WRITE a scripted dword through the pointer they get: the first one (this+0x1C, the
//    switch selector) takes 0..5 so every case and the out-of-range default happen; the float fields get NaN / infinity patterns now and then (the FMUL goes through x87);
//  * g_pSysInterface (0x006A8C64) is the SysIf fixture; sys+0x18A0 -> P, P+0x18 -> pool object Q whose slots 21/28/30/32 are mocked; slots 28/30/32 log the fields of the 0x44-byte
//    stack buffer the function initialises (the rest is uninitialised stack in the original) and then fill the WHOLE buffer with scripted bytes (R2);
//  * case 3 calls the function pointer in the global 0x006A8C88 (declared; a logging mock, or null -> the original's INT3, which a vectored handler skips for both sides);
//  * the end: [[sys+0x98]+0x5D1F] (unaligned) is zero a third of the time (EAX = 0), else this->slot0 (a NAKED mock that writes only AL) is called and its full EAX returned.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include <windows.h>
#include "../../src/engine/ZUSERLIGHT_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
LONG CALLBACK VehBp(PEXCEPTION_POINTERS ep) {
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_BREAKPOINT) {
        if (ep->ContextRecord->Eip == (DWORD)(uintptr_t)ep->ExceptionRecord->ExceptionAddress) ep->ContextRecord->Eip += 1;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
uint32_t __fastcall M5C0240(void* ecxv, void*, uint32_t p, uint32_t n) {
    lab::rec(0x005C0240, ecxv, p, n);
    const uint32_t r = lab::ret32();
    const uint32_t v = (p == (uint32_t)(uintptr_t)g_self + 0x1Cu) ? (r % 6u) : lab::ret32();
    *(uint32_t*)(uintptr_t)p = v;
    return lab::ret32();
}
uint32_t __fastcall M5C0150(void* ecxv, void*, uint32_t p, uint32_t n) {
    lab::rec(0x005C0150, ecxv, p, n);
    const uint32_t r = lab::ret32();
    uint32_t v = lab::ret32();
    switch (r & 7) {
        case 0: v = 0x7FC00000u | (v & 0xFFFFu); break;
        case 1: v = 0x7F800001u + (v & 0xFFFu); break;
        case 2: v = 0xFF800000u; break;
        case 3: v = 0u; break;
        default: break;
    }
    *(uint32_t*)(uintptr_t)p = v;
    return lab::ret32();
}
void FillBuf(uint8_t* b) {
    const uint32_t seed = lab::ret32();
    memset(b, (int)(seed & 0xFF), 0x44);
    for (int i = 0; i < 4; ++i) lab::put32(b, 4 * (lab::ret32() % 17), lab::ret32());
}
template <unsigned SLOT> uint32_t __fastcall MPool(void* self, void*, uint32_t a, uint8_t* buf) {
    lab::rec(SLOT, self, a);
    for (uint32_t off = 0x18; off <= 0x24; off += 4) lab::g_env.log.push_back(lab::get32(buf, off));
    if (SLOT >= 30) { lab::g_env.log.push_back(lab::get32(buf, 0x2C)); lab::g_env.log.push_back(lab::get32(buf, 0x30)); }
    if (SLOT == 32) lab::g_env.log.push_back(lab::get32(buf, 0x40));
    FillBuf(buf);
    return lab::ret32();
}
uint32_t __cdecl H0(void* ecxv, uint32_t ea) {
    lab::rec(0u, ecxv, ea);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return ea;
        case 1: return (ea & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void Mock0() {            // __thiscall, RET 0
    __asm {
        push eax
        push ecx
        call H0
        add  esp, 8
        ret
    }
}
void __cdecl MFn() { lab::rec(0x006A8C88, nullptr); }
} // namespace

LAB_TEST(0x00443970, 561, ZUSERLIGHT_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00443970;
    void* const veh = AddVectoredExceptionHandler(1, VehBp);
    lab::CallMocks cm;
    cm.mock(0x00442B80, (void*)&lab::MockU32<0x00442B80, uint32_t>::fn);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005C0150, (void*)&M5C0150);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.mock(0x005BAA20, (void*)&lab::MockU32<0x005BAA20, uint32_t>::fn);
    cm.sites({0x0044397E, 0x0044398B, 0x00443998, 0x004439A5, 0x004439B2, 0x004439BF, 0x004439CC, 0x004439D9, 0x004439E6, 0x004439F3, 0x004439FA, 0x00443A2C, 0x00443A8B, 0x00443B04});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt, qVt;
    selfVt.set(0, (void*)&Mock0);
    qVt.set(21, (void*)&lab::MockU32<21, uint32_t>::fn);
    qVt.set(28, (void*)&MPool<28>);
    qVt.set(30, (void*)&MPool<30>);
    qVt.set(32, (void*)&MPool<32>);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t sub8[0x80];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t P[0x40];
    alignas(16) uint8_t Q[0x40];
    g_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub8, sizeof sub8);
    sc.add(stream, sizeof stream);
    sc.add(P, sizeof P);
    sc.add(Q, sizeof Q);
    sc.global(0x006A8C88, 4);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub8, sizeof sub8);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, Q, sizeof Q);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(self, 8, sub8);
        lab::putp(sys.blk, 0x18A0, P);
        lab::putp(P, 0x18, Q);
        lab::putp(Q, 0, qVt.slot);
        lab::put32(sys.engine, 0x5D1F, c.rng.below(3) == 0 ? 0u : (c.rng.u32() | 1u));
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&MFn);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZUSERLIGHT_vf110(self, nullptr, stream); });
    }
    RemoveVectoredExceptionHandler(veh);
}
