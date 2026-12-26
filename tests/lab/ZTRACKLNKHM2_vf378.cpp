// Differential test: ZTRACKLNKHM2_vf378 (0x0050A6D0) against the original code. Lab v2 + global fixtures g_pSysInterface (sysif.h) and g_pInt3Handler (0x006A8C88).
//   The original returns the CALLER's EAX unchanged for a null list: it is entered through lab::EaxThunk with a random K and the reimplementation gets the same K as `entryEax`; all 32 bits compared.
//   Mocks: list slots 18 (begin, &I) / 21 (next, &I: returns one of five test entries for a scripted number of calls, then 0), the engine lookup 0x00424330 (returns 0, `this`, or one of three
//   test objects: `this` drives the assertion-hook path), 0x004206E0 (4 args: the message-id lookup), 0x0043E820 (this, id, &M: logs the 24 message bytes by value and the pointer as a frame OFFSET),
//   the objects' slots 115 / 261 / 264 (AL random; the original tests only AL), and the global handler (a logging mock or 0: the INT3 is stepped over by a vectored handler for both sides).
//   The mocks learn the frame base from &I (= base + 0xC) and log frame pointers as offsets, never stack addresses (R2: I is 12 bytes, M 24 bytes; the frame is `sub esp,0x30`).
//   Entry types cover idx 0..10, the unknown ones (0, 12, 0xFFFFFFFF, 0x80000000: EAX = type-1) and every distance boundary (500 / 700 / 1000 / 1500 exactly, +-1 ulp, NaN, +-inf).
//   Run also at FNLAB_PC=24 / 53 / 64 (the message distance is FMUL m64 by 0.0... [0x00647C30]).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf378.cpp"

namespace {
uint8_t* g_base = nullptr;
int g_n = 0;
alignas(16) uint8_t g_self[0x500], g_ents[5][0x40], g_objs[3][0x500];
volatile bool g_armed = false;

uint32_t off(const void* p) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    if (g_base && b >= g_base && b < g_base + 0x30) return 0xF0000000u | (uint32_t)(b - g_base);
    return (uint32_t)(uintptr_t)p;
}
uint32_t __fastcall M18(void* self, void*, void* pi) {
    g_base = static_cast<uint8_t*>(pi) - 0x0C;
    g_n = (int)(lab::ret32() % 6);
    lab::rec(18u, self, off(pi));
    for (int k = 0; k < 3; ++k) lab::put32(pi, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, void* pi) {
    lab::rec(21u, self, off(pi));
    for (int k = 0; k < 3; ++k) lab::put32(pi, 4 * k, lab::ret32());
    const uint32_t r = lab::ret32();
    if (g_n <= 0) return 0u;
    --g_n;
    return (uint32_t)(uintptr_t)g_ents[r % 5];
}
uint32_t __fastcall M424330(void* ecx, void*, uint32_t h) {
    lab::rec(0x00424330u, ecx, h);
    const uint32_t r = lab::ret32();
    switch (r % 6) {
        case 0: return 0u;
        case 1: return (uint32_t)(uintptr_t)g_self;
        default: return (uint32_t)(uintptr_t)g_objs[(r >> 4) % 3];
    }
}
uint32_t __fastcall M43E820(void* self, void*, uint32_t id, void* pm) {
    lab::rec(0x0043E820u, self, id, off(pm), lab::get32(pm, 0), lab::get32(pm, 4), lab::get32(pm, 8), lab::get32(pm, 12), lab::get32(pm, 16), lab::get32(pm, 20));
    return lab::ret32();
}
uint32_t __fastcall M115(void* self, void*, uint32_t a) {
    lab::rec(115u, self, a);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __fastcall M261(void* self, void*) {
    lab::rec(261u, self);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __fastcall M264(void* self, void*) {
    lab::rec(264u, self);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? (r & 0xFFFFFF00u) : (r | 1u);
}
void __cdecl H88(uint32_t eaxIn) { lab::rec(0x00006A88u, nullptr, eaxIn); }
__declspec(naked) void HandlerMock() { __asm push eax __asm call H88 __asm add esp, 4 __asm ret }
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t pickDist(lab::Rng& r) {
    static const float k[] = {500.0f, 700.0f, 1000.0f, 1500.0f, 0.0f, -1.0f, 100.0f, 600.0f, 800.0f, 1200.0f, 2000.0f, 1e30f};
    const uint32_t x = r.u32();
    float f = k[(x >> 8) % (sizeof k / sizeof k[0])];
    uint32_t b;
    memcpy(&b, &f, 4);
    switch (x % 6) {
        case 0: b += 1; break;
        case 1: b -= 1; break;
        case 2: b = 0x7FC00000u; break;
        case 3: b = (x & 0x100) ? 0x7F800000u : 0xFF800000u; break;
        default: break;
    }
    return b;
}
} // namespace

LAB_TEST(0x0050A6D0, 647, ZTRACKLNKHM2_vf378) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                         // RET 4
    lab::EaxThunk th(0x0050A6D0);
    const Fn original = th.as<Fn>();
    PVOID veh = AddVectoredExceptionHandler(1, BpVeh);
    g_armed = true;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x0043E820, (void*)&M43E820);
    cm.sites({0x0050A720, 0x0050A798, 0x0050A858, 0x0050A867, 0x0050A881});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT listVt, objVt;
    listVt.set(18, (void*)&M18);
    listVt.set(21, (void*)&M21);
    objVt.set(115, (void*)&M115);
    objVt.set(261, (void*)&M261);
    objVt.set(264, (void*)&M264);
    alignas(16) static uint8_t listObj[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(listObj, sizeof listObj);
    for (auto& e : g_ents) sc.add(e, sizeof e);
    for (auto& o : g_objs) sc.add(o, sizeof o);
    sc.global(0x006A8C88, 4);
    sys.declare(sc);
    static const uint32_t types[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 12, 0xFFFFFFFFu, 0x80000000u, 13, 100};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, listObj, sizeof listObj);
        lab::putp(g_self, 0, objVt.slot);                                            // `this` can be the looked-up object (P == this): it needs a vtable
        if (c.rng.coin()) lab::put32(g_self, 0x440, c.rng.coin() ? 0x100u : 0u);
        for (auto& e : g_ents) lab::fill(c.rng, e, sizeof e);
        for (auto& o : g_objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, objVt.slot); if (c.rng.coin()) lab::put32(o, 0x440, c.rng.coin() ? 0x100u : 0u); }
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&HandlerMock);
        lab::putp(listObj, 0, listVt.slot);
        for (auto& e : g_ents) {
            const uint32_t t = (c.rng.below(8) == 0) ? types[c.rng.below(sizeof types / sizeof types[0])] : 1u + c.rng.below(11);
            lab::put32(e, 0x0C, t);
            lab::put32(e, 0x10, pickDist(c.rng));
        }
        const bool nullList = c.rng.below(8) == 0;
        void* const list = nullList ? nullptr : (void*)listObj;
        const uint32_t k = c.rng.u32();
        th.set(k);
        g_base = nullptr;
        lab::Both(c, sc, c.rng.u32(), [&] { g_base = nullptr; return original(g_self, list); },
                  [&] { g_base = nullptr; return h2::impl::ZTRACKLNKHM2_vf378(g_self, k, list); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
