// Differential test: ZTRACKLNKHM2_vf395 (0x0050C4D0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, pointer; lab::SysIf). Lab v2:
//   * 0x00422270 (GetSceneCom, thiscall, RET): returns one of two COM test objects; their vtable slot 34 (+0x88, 2 args: name, int*) logs the dword it finds at the out-pointer (must be 0)
//     and writes THREE dwords from it (the 12 bytes the original's frame has behind the flag: the flag is 0 about 60% of the time, else random)
//   * the system interface vtable slot 73 (+0x124, 2 args, float result in ST0): 0.5, -0.5, its neighbours, +-0, 1, +-inf, quiet / signalling NaN, random
//   * `this` has a mock vtable: slot 311 (+0x4DC: null, or the "kind" object), slot 239 (+0x3BC, 1 arg: NAKED mock, sometimes returns its ENTRY EAX unchanged = the vtable pointer in the
//     original), slot 240 (+0x3C0, 1 arg, full random)
//   * the kind object has slots 203 (+0x32C: null / an object / its own entry EAX) and 185 (+0x2E4: 2 / not 2 / "entry EAX - this + 2" = 2 only when EAX still holds the receiver, as the
//     original has it) as NAKED mocks, so a missing EAX preload in the reimplementation shows up as a different path or result
//   * direct callees: 0x004DFA10 (cdecl allocator, zero about 1 time in 4), 0x00521910 (thiscall, 5 stack args)
// EAX (full) is compared. this+0x77B/0x77F/0x783/0x787 are sometimes 0 (the `edi == 0` exit).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf395.cpp"

namespace {
alignas(16) uint8_t g_self[0x800];
alignas(16) uint8_t g_kind[0x40];
alignas(16) uint8_t g_kind2A[0x40];
alignas(16) uint8_t g_kind2B[0x40];
alignas(16) uint8_t g_comA[0x40];
alignas(16) uint8_t g_comB[0x40];
lab::MockVT g_vtSelf, g_vtKind, g_vtCom;

uint32_t __cdecl H239(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(239, ecxv, arg);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return lab::ret32() & 0xFFFFFF00u;
        case 2: return lab::ret32() | 1u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M239() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H239
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H203(void* ecxv, uint32_t eaxIn) {
    lab::rec(203, ecxv);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0u;
        case 1: return eaxIn;                                 // leaky: the receiver again
        case 2: return (uint32_t)(uintptr_t)g_kind2A;
        default: return (uint32_t)(uintptr_t)g_kind2B;
    }
}
__declspec(naked) void M203() {                               // __thiscall, no stack args, RET 0
    __asm {
        push eax
        push ecx
        call H203
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H185(void* ecxv, uint32_t eaxIn) {
    lab::rec(185, ecxv);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 2u;
        case 1: return eaxIn - (uint32_t)(uintptr_t)ecxv + 2u;   // 2 only when EAX still holds the receiver (the original's EAX at the call)
        case 2: return (lab::ret32() & ~3u) | 3u;                // never 2
        default: return 2u;
    }
}
__declspec(naked) void M185() {
    __asm {
        push eax
        push ecx
        call H185
        add  esp, 8
        ret
    }
}
void* __fastcall M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return (lab::ret32() & 1) ? (void*)g_comA : (void*)g_comB;
}
uint32_t __fastcall S34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name);
    lab::g_env.log.push_back(out[0]);
    const uint32_t v = lab::ret32();
    out[0] = (v % 5) < 3 ? 0u : lab::ret32();
    out[1] = lab::ret32();
    out[2] = lab::ret32();
    return lab::ret32();
}
float __fastcall S73(void* self, void*, uint32_t name, uint32_t line) {
    lab::rec(73, self, name, line);
    static const uint32_t kBits[] = {0x3F000000u, 0xBF000000u, 0x3F000001u, 0x3EFFFFFFu, 0x00000000u, 0x80000000u, 0x3F800000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7FA00000u, 0xFFC00000u};
    const uint32_t r = lab::ret32();
    uint32_t bits;
    if ((r & 3) == 0) bits = lab::ret32();
    else bits = kBits[(r >> 2) % (sizeof kBits / sizeof kBits[0])];
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 0x00010000u);
}
void* __fastcall S311(void* self, void*) {
    lab::rec(311, self);
    return (lab::ret32() & 3) == 0 ? nullptr : (void*)g_kind;
}
} // namespace

LAB_TEST(0x0050C4D0, 389, ZTRACKLNKHM2_vf395) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050C4D0;
    g_vtSelf.set(311, (void*)&S311);
    g_vtSelf.set(239, (void*)&M239);
    g_vtSelf.set(240, (void*)&lab::MockU32<240, uint32_t>::fn);
    g_vtKind.set(203, (void*)&M203);
    g_vtKind.set(185, (void*)&M185);
    g_vtCom.set(34, (void*)&S34);
    lab::SysIf sys;
    sys.vt.set(73, (void*)&S73);
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x00521910, (void*)&lab::MockU32<0x00521910, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0050C4F7, 0x0050C5FD, 0x0050C628});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_kind, sizeof g_kind);
    sc.add(g_kind2A, sizeof g_kind2A);
    sc.add(g_kind2B, sizeof g_kind2B);
    sc.add(g_comA, sizeof g_comA);
    sc.add(g_comB, sizeof g_comB);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_kind, sizeof g_kind);
        lab::fill(c.rng, g_kind2A, sizeof g_kind2A);
        lab::fill(c.rng, g_kind2B, sizeof g_kind2B);
        lab::fill(c.rng, g_comA, sizeof g_comA);
        lab::fill(c.rng, g_comB, sizeof g_comB);
        sys.fill(c.rng);
        lab::putp(g_self, 0, g_vtSelf.slot);
        lab::putp(g_kind, 0, g_vtKind.slot);
        lab::putp(g_kind2A, 0, g_vtKind.slot);
        lab::putp(g_kind2B, 0, g_vtKind.slot);
        lab::putp(g_comA, 0, g_vtCom.slot);
        lab::putp(g_comB, 0, g_vtCom.slot);
        for (uint32_t off : {0x77Bu, 0x77Fu, 0x783u, 0x787u})
            if (c.rng.below(4) == 0) lab::put32(g_self, off, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self); }, [&] { return h2::impl::ZTRACKLNKHM2_vf395(g_self, nullptr); });
    }
}
