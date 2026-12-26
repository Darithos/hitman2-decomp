// Differential test: ZConditionList_vf162 (0x0046EB80) against the original code (x87: run it at FNLAB_PC=24, 53 and 64 as well).
//   * Global fixture 0x006A8C64 (g_pSysInterface, sysif.h; +0x38 is the compared value).
//   * Direct calls mocked: 0x00424330 (GeomRefToPtr -> null / one of two object blocks) and 0x005C1E70 (a NAKED mock that logs ECX = a3, EDX = &D by VALUE (D is a stack local) and leaves a
//     scripted float in ST0 around the compared constant 4000000.0 (NaN, +-inf, -0, denormal ...)).
//   * Virtual slots: child.vf18 (iterator begin, writes 12 bytes into the iterator A = frame+0x14), child.vf21 (iterator next, RET 4: a NAKED mock that logs whether the EAX it was entered with is
//     the vtable pointer (first call) / the iterator address (later calls), writes 12 new bytes into the iterator and returns the next item or 0), obj.vf34 (writes SIX dwords starting at the
//     12-byte vector D = through the end of the 0x20-byte frame), a1.vf1, this.vf166 (RET 0x10, returns a float in ST0 that the function pops).
//   * The x87 stack depth (TOP) is appended to the call log after each run: an unbalanced FSTP shows as a MISMATCH.
//   * EAX: the original is entered with a random EAX (lab::EaxThunk): a null sub-list returns it unchanged; otherwise EAX = 0. The items' +0x18 values sit on both sides of `sys[0x38]-0x1000`
//     and one item aliases the system block so that `item+0x18 == sys+0x38`.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf162.cpp"

namespace {
uint8_t* g_items[4] = {};
uint8_t* g_alias = nullptr;
float g_stF = 0.0f;
uint32_t fpuTop() {
    unsigned short sw = 0;
    __asm { fnstsw sw }
    return (sw >> 11) & 7;
}
void __fastcall M18(void* self, void*, uint8_t* it) {
    lab::rec(18u, self);
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
}
uint32_t __cdecl H21(void* self, uint32_t eaxIn, uint8_t* it) {
    lab::rec(21u, self, (uint32_t)(eaxIn == lab::get32(self, 0)), (uint32_t)(eaxIn == (uint32_t)(uintptr_t)it), lab::get32(it, 0), lab::get32(it, 4), lab::get32(it, 8));
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return 0;
    if (g_alias && (r % 7) == 1) return (uint32_t)(uintptr_t)g_alias;
    return (uint32_t)(uintptr_t)g_items[r % 3];
}
__declspec(naked) void M21() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H21
        add  esp, 12
        ret  4
    }
}
void __fastcall M34(void* self, void*, uint8_t* d) {
    lab::rec(34u, self, lab::get32(d, 0), lab::get32(d, 4), lab::get32(d, 8));
    for (int k = 0; k < 6; ++k) lab::put32(d, 4 * k, lab::ret32());              // through the end of the 0x20-byte frame (D is at frame+8)
}
uint32_t __fastcall M1(void* self, void*, uint32_t item) { lab::rec(1u, self, item); return lab::ret32(); }
void __cdecl H5C(void* a3, uint8_t* d) {
    lab::rec(0x5C1E70u, a3, lab::get32(d, 0), lab::get32(d, 4), lab::get32(d, 8), lab::get32(a3, 0), lab::get32(a3, 4), lab::get32(a3, 8));
    static const uint32_t k[] = {0x00000000, 0x3F800000, 0x4A742380, 0x4A742400, 0x4A742480, 0x4A7423FF, 0xBF800000, 0x7149F2CA, 0x7FC00000, 0x7F800000, 0xFF800000, 0x00000001, 0x80000000, 0x7FA00000, 0x49742400};
    const uint32_t r = lab::ret32();
    const uint32_t bits = (r & 3) == 0 ? (lab::ret32() & 0x4AFFFFFF) : k[(r >> 2) % (sizeof k / sizeof k[0])];
    memcpy(&g_stF, &bits, 4);
}
__declspec(naked) void M5C() {
    __asm {
        push edx
        push ecx
        call H5C
        add  esp, 8
        fld  dword ptr [g_stF]
        ret
    }
}
} // namespace

LAB_TEST(0x0046EB80, 303, ZConditionList_vf162) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, const void*);
    lab::EaxThunk th(0x0046EB80);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x005C1E70, (void*)&M5C);
    cm.sites({0x0046EBC4, 0x0046EC3E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT svt, kvt, avt, ovt;
    svt.set(166, (void*)&lab::MockF32<166, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    kvt.set(18, (void*)&M18);
    kvt.set(21, (void*)&M21);
    avt.set(1, (void*)&M1);
    ovt.set(34, (void*)&M34);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t kid[0x40];
    alignas(16) uint8_t a1o[0x40];
    alignas(16) uint8_t vec[0x20];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t item[3][0x40];
    for (int k = 0; k < 3; ++k) g_items[k] = item[k];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(kid, sizeof kid);
    sc.add(a1o, sizeof a1o);
    sc.add(vec, sizeof vec);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int k = 0; k < 3; ++k) sc.add(item[k], sizeof item[k]);
    sys.declare(sc);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, kid, sizeof kid);
        lab::fill(c.rng, a1o, sizeof a1o);
        lab::fill(c.rng, vec, sizeof vec);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(kid, 0, kvt.slot);
        lab::putp(a1o, 0, avt.slot);
        lab::putp(objA, 0, ovt.slot);
        lab::putp(objB, 0, ovt.slot);
        lab::putp(self, 0x18, c.rng.below(8) == 0 ? nullptr : (void*)kid);
        const bool alias = c.rng.below(6) == 0;
        g_alias = alias ? sys.blk + 0x20 : nullptr;
        if (alias) lab::put32(sys.blk, 0x38, 0x7FFFF000u + c.rng.below(0x1000));
        const uint32_t sys38 = lab::get32(sys.blk, 0x38);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, item[k], sizeof item[k]);
            switch (c.rng.below(6)) {
                case 0: lab::put32(item[k], 0x18, 0); break;
                case 1: lab::put32(item[k], 0x18, sys38 - 0x1000u - 1u); break;
                case 2: lab::put32(item[k], 0x18, sys38 - 0x1000u); break;
                case 3: lab::put32(item[k], 0x18, sys38 - 0x1000u + 1u); break;
                case 4: lab::put32(item[k], 0x18, sys38 - 0x2000u); break;
                default: break;
            }
        }
        lab::g_retPtrs = {nullptr, objA, objB, objA, objB};
        const uint32_t k = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const void* const a3 = vec;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { th.set(k); const uint32_t r = original(self, a1o, a2, a3); lab::rec(0xF0F0u, nullptr, fpuTop()); return r; },
                  [&] { const uint32_t r = h2::impl::ZConditionList_vf162(self, k, a1o, a2, a3); lab::rec(0xF0F0u, nullptr, fpuTop()); return r; });
    }
    lab::g_retPtrs.clear();
}
