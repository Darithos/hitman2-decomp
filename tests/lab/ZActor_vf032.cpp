// Differential test: ZActor_vf032 (0x00465400) against the original code (RET 8: a1 -> 9-dword matrix, a2 -> 3-float position). Lab v2.
//   * this+0x54B = the transform record (a 0x60-byte block) or null (the pure tail-jump path, 1/4 of the cases); this+0x55B = the flag byte (zero half of the time).
//   * the direct call 0x005C2080 (fastcall ECX = dst, EDX = src, `rep movsd`, leaves EAX untouched) is a call mock (site 0x00465432): a NAKED mock that preserves EAX like the real callee, logs ECX, EDX and the
//     9 source dwords it is asked to copy, and writes 9 scripted dwords into the destination (the whole 36-byte region).
//   * virtual calls on this: slot 9 (+0x24, RET 0: returns one of two owner objects, never null: the original dereferences it) and slot 182 (+0x2D8, RET 0: a NAKED mock that returns its ENTRY EAX unchanged
//     (the original enters it with EAX = rec & 0xFFFFFF00) half of the time, else a random value whose AL is 0 or non-zero).
//   * slot 32 (+0x80) of the owner objects: a NAKED pass-through with RET 8 that logs ECX, entry EAX and both arguments and returns its entry EAX unchanged half of the time (the original enters it with
//     EAX = the owner object). The compared full EAX therefore only matches when the reimplementation preloads EAX exactly like the original on all three paths.
//   Compared: full EAX, the call log, the post-state of this, the record (both copies, +0x38..+0x40), the owners, the matrix / position blocks.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf032.cpp"

namespace {
alignas(16) uint8_t g_self[0x600];
alignas(16) uint8_t g_rec[0x60];
alignas(16) uint8_t g_objA[0x40];
alignas(16) uint8_t g_objB[0x40];
alignas(16) uint8_t g_mat[0x30];
alignas(16) uint8_t g_vec[0x20];
lab::MockVT g_vtS, g_vtO;

uint32_t __cdecl H182(void* self, uint32_t eaxIn) {
    lab::rec(182u, self, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: case 1: return eaxIn;
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32() | 1u;
    }
}
__declspec(naked) void Mock182() {
    __asm {
        push eax
        push ecx
        call H182
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H32(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(32u, self, eaxIn, a1, a2);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock32() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H32
        add  esp, 16
        ret  8
    }
}
void __cdecl H5C2080(void* dst, const void* src) {
    lab::rec(0x005C2080u, dst, src);
    for (int i = 0; i < 9; ++i) lab::g_env.log.push_back(lab::get32(src, i * 4));
    for (int i = 0; i < 9; ++i) lab::put32(dst, i * 4, lab::ret32());
}
__declspec(naked) void Mock5C2080() {          // EAX is preserved like the real `rep movsd` routine
    __asm {
        push eax
        push edx
        push ecx
        call H5C2080
        add  esp, 8
        pop  eax
        ret
    }
}
} // namespace

LAB_TEST(0x00465400, 147, ZActor_vf032) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00465400;
    g_vtS.set(9, (void*)&lab::MockPtr<9>::fn);
    g_vtS.set(182, (void*)&Mock182);
    g_vtO.set(32, (void*)&Mock32);
    lab::g_retPtrs = {g_objA, g_objB};
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&Mock5C2080);
    cm.sites({0x00465432});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_rec, sizeof g_rec);
    sc.add(g_objA, sizeof g_objA);
    sc.add(g_objB, sizeof g_objB);
    sc.add(g_mat, sizeof g_mat);
    sc.add(g_vec, sizeof g_vec);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_rec, sizeof g_rec);
        lab::fill(c.rng, g_objA, sizeof g_objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::fill(c.rng, g_mat, sizeof g_mat);
        lab::fill(c.rng, g_vec, sizeof g_vec);
        lab::putp(g_self, 0, g_vtS.slot);
        lab::putp(g_objA, 0, g_vtO.slot);
        lab::putp(g_objB, 0, g_vtO.slot);
        // the record pointer at +0x54B is odd-aligned; its low byte matters (EAX = rec & 0xFFFFFF00 is passed to the vf182 call)
        lab::putp(g_self, 0x54B, (c.rng.below(4) == 0) ? nullptr : (void*)(g_rec + (c.rng.below(4) * 4)));
        g_self[0x55B] = (c.rng.below(2) == 0) ? 0 : (uint8_t)(c.rng.u32() | 1);
        const uint32_t a1 = (uint32_t)(uintptr_t)g_mat, a2 = (uint32_t)(uintptr_t)g_vec;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1, a2); }, [&] { return h2::impl::ZActor_vf032(g_self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
