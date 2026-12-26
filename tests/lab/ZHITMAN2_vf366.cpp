// Differential test: ZHITMAN2_vf366 (0x0051FA00) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h). The FULL EAX is compared.
// The original's EAX is the result of its last virtual call (or an earlier one on the early exits) with AL replaced by [this+0xC9B], so the four virtual methods are NAKED mocks that, like real methods may,
// sometimes return their ENTRY EAX unchanged, sometimes only write AL, sometimes a full EAX (the reimplementation must preload EAX like the original):
//   sys+0x170C object slot 33 (0)               entry EAX = the result of 0x0045F2D0
//   entity slot 115 (0x400424)                  entry EAX = the entity pointer; AL tested
//   child (entity+0x192) slot 39 (&Z, &Y, &X)   entry EAX = the child's vtable pointer; AL tested; writes all of Z (36 bytes) and Y (12 bytes); logs X (the copy of a1) by value
//   entity slot 32 (&Z, &Y)                     entry EAX = the entity's vtable pointer; logs Z and Y by value and their offset (the frame layout)
// 0x0045F2D0 (this, a1, a2) RET 8 and 0x00424330 (-> the entity, never null: the original uses it unchecked) mocked; 0x005C2080 (ECX = &X, EDX = a1) copies 36 bytes like the original;
// 0x0051CCA0 / 0x0051E040 (this) and 0x0051C470 (this), plain RET, random full EAX. The byte at this+0xC9B is zero in half of the cases.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf366.cpp"

namespace {
uint32_t mix(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return lab::ret32() & 0xFFFFFF00u;                             // AL = 0, junk above
        case 2: return (lab::ret32() & 0xFFFFFF00u) | (1u + (lab::ret32() % 255u));   // AL != 0, junk above
        default: return lab::ret32();                                          // full random
    }
}
uint32_t __cdecl H33(void* ecxv, uint32_t eaxIn, const uint32_t* a) { lab::rec(33, ecxv, a[0]); return mix(eaxIn); }
uint32_t __cdecl H115(void* ecxv, uint32_t eaxIn, const uint32_t* a) { lab::rec(115, ecxv, a[0]); return mix(eaxIn); }
uint32_t __cdecl H39(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    uint32_t* Z = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a[0]));
    uint32_t* Y = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a[1]));
    const uint32_t* X = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a[2]));
    lab::rec(39, ecxv, (uint32_t)((uint8_t*)Z - (uint8_t*)Y), (uint32_t)((uint8_t*)X - (uint8_t*)Y));
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(X[k]);
    for (int k = 0; k < 9; ++k) Z[k] = lab::ret32();
    for (int k = 0; k < 3; ++k) Y[k] = lab::ret32();
    return mix(eaxIn);
}
uint32_t __cdecl H32(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    const uint32_t* Z = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a[0]));
    const uint32_t* Y = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(a[1]));
    lab::rec(32, ecxv, (uint32_t)((const uint8_t*)Z - (const uint8_t*)Y));
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(Z[k]);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(Y[k]);
    return mix(eaxIn);
}
__declspec(naked) void M33()  { __asm { lea edx, [esp + 4]
                                       push edx
                                       push eax
                                       push ecx
                                       call H33
                                       add esp, 12
                                       ret 4 } }
__declspec(naked) void M115() { __asm { lea edx, [esp + 4]
                                       push edx
                                       push eax
                                       push ecx
                                       call H115
                                       add esp, 12
                                       ret 4 } }
__declspec(naked) void M39()  { __asm { lea edx, [esp + 4]
                                       push edx
                                       push eax
                                       push ecx
                                       call H39
                                       add esp, 12
                                       ret 12 } }
__declspec(naked) void M32()  { __asm { lea edx, [esp + 4]
                                       push edx
                                       push eax
                                       push ecx
                                       call H32
                                       add esp, 12
                                       ret 8 } }
uint8_t* g_entity = nullptr;
uint32_t __fastcall M424330(void* self, void*, uint32_t id) { lab::rec(0x00424330, self, id); return (uint32_t)(uintptr_t)g_entity; }
uint32_t __fastcall M5C2080(void* dst, const void* src) {
    lab::rec(0x005C2080, src);
    memcpy(dst, src, 36);
    return lab::ret32();
}
}

LAB_TEST(0x0051FA00, 197, ZHITMAN2_vf366) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*);
    const Fn original = (Fn)0x0051FA00;
    lab::MockVT vt170c, vtEnt, vtChild;
    vt170c.set(33, (void*)&M33);
    vtEnt.set(115, (void*)&M115);
    vtEnt.set(32, (void*)&M32);
    vtChild.set(39, (void*)&M39);
    lab::CallMocks cm;
    cm.mock(0x0045F2D0, (void*)&lab::MockU32<0x0045F2D0, uint32_t, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.mock(0x0051CCA0, (void*)&lab::MockU32<0x0051CCA0>::fn);
    cm.mock(0x0051E040, (void*)&lab::MockU32<0x0051E040>::fn);
    cm.mock(0x0051C470, (void*)&lab::MockU32<0x0051C470>::fn);
    cm.sites({0x0051FA12, 0x0051FA39, 0x0051FA63, 0x0051FAA9, 0x0051FAB0, 0x0051FAB7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD00];
    alignas(16) uint8_t mat[0x40];
    alignas(16) uint8_t a2blk[0x40];
    alignas(16) uint8_t obj170c[0x40];
    alignas(16) uint8_t entity[0x200];
    alignas(16) uint8_t child[0x40];
    g_entity = entity;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mat, sizeof mat);
    sc.add(a2blk, sizeof a2blk);
    sc.add(obj170c, sizeof obj170c);
    sc.add(entity, sizeof entity);
    sc.add(child, sizeof child);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mat, sizeof mat);
        lab::fill(c.rng, a2blk, sizeof a2blk);
        lab::fill(c.rng, obj170c, sizeof obj170c);
        lab::fill(c.rng, entity, sizeof entity);
        lab::fill(c.rng, child, sizeof child);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x170C, obj170c);
        lab::putp(obj170c, 0, vt170c.slot);
        lab::putp(entity, 0, vtEnt.slot);
        lab::putp(child, 0, vtChild.slot);
        lab::putp(entity, 0x192, c.rng.below(5) ? (const void*)child : nullptr);              // usually a child object
        if (c.rng.coin()) self[0xC9B] = 0;
        else if (self[0xC9B] == 0) self[0xC9B] = 1;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, mat, a2blk); }, [&] { return h2::impl::ZHITMAN2_vf366(self, nullptr, (uint32_t)(uintptr_t)mat, (uint32_t)(uintptr_t)a2blk); });
    }
}
