// Differential test: ZConditionList_vf165 (0x0046ECB0) against the original code (x87: run it at FNLAB_PC=24, 53 and 64 as well).
//   * Global fixture 0x006A8C64 (g_pSysInterface, sysif.h; +0x38 is copied around; the aliases a7+0x14 / a7+0x20 / item+0x18 == sys+0x38 are driven by placing a7 / an item inside the sys block).
//   * Direct calls mocked: 0x00424330 (GeomRefToPtr -> objA / objB, never null: the original does not test it) and 0x005C1E70 (a NAKED mock that logs the contents behind ECX / EDX
//     (ECX = &V / a5, EDX = &W / this+0x46), leaves a scripted float in ST0 around the compared constants 90000.0 and 1000000.0 and a scripted EAX).
//   * Virtual slots: a6.vf34 and obj.vf34 (write up to the end of the 0x28-byte frame), a4.vf18 (iterator begin), a4.vf20 (iterator next, a NAKED mock that logs whether the EAX it was entered
//     with is &A (first call) / the vtable pointer (later calls)).
//   * The x87 stack depth (TOP) is appended to the call log after each run; fnclex before each call so the status word compare is the compares' own.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf165.cpp"

namespace {
uint8_t* g_items[4] = {};
uint8_t* g_alias = nullptr;
const void* g_a5 = nullptr;
const void* g_pos = nullptr;
float g_stF = 0.0f;
uint32_t g_stEax = 0;
uint32_t fpuTop() {
    unsigned short sw = 0;
    __asm { fnstsw sw }
    return (sw >> 11) & 7;
}
void clearFpu() { __asm { fnclex } }
void __fastcall M18(void* self, void*, uint8_t* it) {
    lab::rec(18u, self);
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
}
uint32_t __cdecl H20(void* self, uint32_t eaxIn, uint8_t* it) {
    lab::rec(20u, self, (uint32_t)(eaxIn == lab::get32(self, 0)), (uint32_t)(eaxIn == (uint32_t)(uintptr_t)it), lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    const uint32_t r0 = lab::ret32();
    lab::put32(it, 0, (r0 % 3 == 0) ? 0u : (r0 | 1u));
    for (int k = 1; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    const uint32_t r = lab::ret32();
    if (g_alias && (r % 7) == 1) return (uint32_t)(uintptr_t)g_alias;
    return (uint32_t)(uintptr_t)g_items[r % 3];
}
__declspec(naked) void M20() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20
        add  esp, 12
        ret  4
    }
}
void __fastcall M34a(void* self, void*, uint8_t* d) {
    lab::rec(34u, self, lab::get32(d, 0), lab::get32(d, 4), lab::get32(d, 8));
    for (int k = 0; k < 6; ++k) lab::put32(d, 4 * k, lab::ret32());              // V is at frame+0x10: through the end of the 0x28-byte frame
}
void __fastcall M34b(void* self, void*, uint8_t* d) {
    lab::rec(34u, self, lab::get32(d, 0), lab::get32(d, 4), lab::get32(d, 8));
    for (int k = 0; k < 9; ++k) lab::put32(d, 4 * k, lab::ret32());              // W is at frame+4: through the end of the frame
}
void __cdecl H5C(const uint8_t* ecx, const uint8_t* edx) {
    lab::rec(0x5C1E70u, (const void*)nullptr, (uint32_t)(ecx == g_a5), (uint32_t)(edx == g_pos), lab::get32(ecx, 0), lab::get32(ecx, 4), lab::get32(ecx, 8), lab::get32(edx, 0), lab::get32(edx, 4), lab::get32(edx, 8));
    static const uint32_t k[] = {0x00000000, 0x3F800000, 0x47AFC800, 0x47AFC7FF, 0x47AFC801, 0x49742400, 0x497423FF, 0x49742401, 0xBF800000, 0x7149F2CA, 0x7FC00000, 0x7F800000, 0xFF800000, 0x00000001, 0x80000000, 0x7FA00000};
    const uint32_t r = lab::ret32();
    const uint32_t bits = (r & 3) == 0 ? (lab::ret32() & 0x4AFFFFFF) : k[(r >> 2) % (sizeof k / sizeof k[0])];
    memcpy(&g_stF, &bits, 4);
    g_stEax = lab::ret32();
}
__declspec(naked) void M5C() {
    __asm {
        push edx
        push ecx
        call H5C
        add  esp, 8
        fld  dword ptr [g_stF]
        mov  eax, [g_stEax]
        ret
    }
}
} // namespace

LAB_TEST(0x0046ECB0, 418, ZConditionList_vf165) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, void*, const void*, void*, void*);
    const Fn original = reinterpret_cast<Fn>(0x0046ECB0);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x005C1E70, (void*)&M5C);
    cm.sites({0x0046ED4F, 0x0046ED83, 0x0046EE30});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT lvt, kvt, ovt, pvt;
    kvt.set(18, (void*)&M18);
    kvt.set(20, (void*)&M20);
    ovt.set(34, (void*)&M34b);
    pvt.set(34, (void*)&M34a);
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t kid[0x40];
    alignas(16) uint8_t out[0x20];
    alignas(16) uint8_t a5[0x20];
    alignas(16) uint8_t a6o[0x40];
    alignas(16) uint8_t a7b[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t item[3][0x40];
    for (int k = 0; k < 3; ++k) g_items[k] = item[k];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(kid, sizeof kid);
    sc.add(out, sizeof out);
    sc.add(a5, sizeof a5);
    sc.add(a6o, sizeof a6o);
    sc.add(a7b, sizeof a7b);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int k = 0; k < 3; ++k) sc.add(item[k], sizeof item[k]);
    sys.declare(sc);
    static const uint32_t zf[] = {0x00000000, 0x80000000, 0x7FC00000, 0x7FA00000, 0x3F800000, 0x00000001, 0xBF800000, 0x7F800000};
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, kid, sizeof kid);
        lab::fill(c.rng, out, sizeof out);
        lab::fill(c.rng, a5, sizeof a5);
        lab::fill(c.rng, a6o, sizeof a6o);
        lab::fill(c.rng, a7b, sizeof a7b);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(a6o, 0, pvt.slot);
        lab::putp(kid, 0, kvt.slot);
        lab::putp(objA, 0, ovt.slot);
        lab::putp(objB, 0, ovt.slot);
        const bool alias = c.rng.below(6) == 0;
        g_alias = alias ? sys.blk + 0x20 : nullptr;
        if (alias) lab::put32(sys.blk, 0x38, 0x7FFFF000u + c.rng.below(0x1000));
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, item[k], sizeof item[k]);
            if (c.rng.below(3) == 0) lab::put32(item[k], 0x20, 0);
        }
        uint8_t* a7 = a7b;
        switch (c.rng.below(8)) {
            case 0: a7 = sys.blk + 0x24; break;     // a7+0x14 == sys+0x38
            case 1: a7 = sys.blk + 0x18; break;     // a7+0x20 == sys+0x38
            default: break;
        }
        if (c.rng.below(3) != 0) lab::put32(a7, 0x10, zf[c.rng.below(sizeof zf / sizeof zf[0])]);
        lab::g_retPtrs = {objA, objB};
        const uint32_t a2 = (c.rng.below(3) == 0) ? 0u : c.rng.u32();
        if (c.rng.below(3) == 0) {                                   // some items match a2 in +0x20
            for (int k = 0; k < 3; ++k) if (c.rng.below(2) == 0) lab::put32(item[k], 0x20, a2);
        }
        uint32_t a3 = c.rng.u32();
        if (c.rng.below(6) == 0) a3 = (uint32_t)(uintptr_t)a6o;      // a3 == a6: skip the walk
        void* a4 = c.rng.below(8) == 0 ? nullptr : (void*)kid;
        g_a5 = a5;
        g_pos = self + 0x46;
        const uint32_t a1 = (uint32_t)(uintptr_t)out;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { clearFpu(); const uint32_t r = original(self, a1, a2, a3, a4, a5, a6o, a7); lab::rec(0xF0F0u, nullptr, fpuTop()); return r; },
                  [&] { clearFpu(); const uint32_t r = h2::impl::ZConditionList_vf165(self, nullptr, a1, a2, a3, a4, a5, a6o, a7); lab::rec(0xF0F0u, nullptr, fpuTop()); return r; });
    }
    lab::g_retPtrs.clear();
}
