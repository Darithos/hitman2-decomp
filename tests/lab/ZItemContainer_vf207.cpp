// Differential test: ZItemContainer_vf207 (0x00479A00) against the original code (RET 8; EAX = 0 on every path). x87: FLD float * float constant (.rdata 0x0063BC1C), __ftol.
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): +0x98 (engine block, ECX of 0x00424330) and +0x38 (read after the call; a random dword, the timer base).
// Paths: id == word(+0x74) (forward to the object at +0x6E), id == word(+0x76) (long path), neither. Mocks:
//  * +0x6E object slot 9 (0x24, NO stack args, RET 0 like 0x0043EDE0 / 0x00422720): NAKED, logs its entry EAX (= b in the original) and sometimes returns it unchanged;
//    this slot 33 (0x84, 2 args: the vf9 result and b; the real 0x0043D140 -> 0x005BD0E0 is RET 8): result ignored. Arity from the real RET n, not from the caller's pushes (2026-11-18).
//  * b slot 34 (0x88, 2 stack args: name address, &out; RET 8): writes the out dword (read back and passed to 0x00424330; the pointer itself is a stack address and is not logged).
//    this slot 34 (1 arg: b). 0x00424330 (1 arg): the block `g` (dereferenced unchecked), whose slot 187 (0x2EC, 2 stack args: this, v; RET 8) logs the computed value v.
//  * 0x005A145C (__ftol): NAKED, pops ST0 as a double and logs it (proves the FLD / FMUL in the live precision), returns a scripted EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemContainer_vf207.cpp"

namespace {
void* s_g = nullptr;

uint32_t __cdecl H9(void* self, uint32_t eaxIn) {
    lab::rec(9, self, eaxIn);
    return (lab::ret32() % 2 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void M9() {               // __thiscall, NO stack args, RET 0; EAX passes through
    __asm {
        push eax
        push ecx
        call H9
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M34b(void* self, void*, const void* name, volatile uint32_t* out) {
    lab::rec(34, self, name);
    if (lab::ret32() & 1u) *out = lab::ret32();      // half the time the callee leaves the slot alone: the original then passes its own first argument (`id`) to 0x00424330
    return lab::ret32();
}
uint32_t __fastcall M330(void* self, void*, uint32_t a) {
    lab::rec(0x00424330, self, a);
    return (uint32_t)(uintptr_t)s_g;
}
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145C, nullptr, lo, hi);
    return lab::ret32();
}
__declspec(naked) void Mftol() {            // pops ST0 as a double, calls Hftol(lo, hi), returns its EAX; plain RET like __ftol
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
}

LAB_TEST(0x00479A00, 164, ZItemContainer_vf207) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x00479A00;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M330);
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x00479A5E, 0x00479A7F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t sub[0x40];
    alignas(16) uint8_t b[0x40];
    alignas(16) uint8_t g[0x40];
    lab::MockVT svt, subvt, bvt, gvt;
    svt.set(33, (void*)&lab::MockU32<33, uint32_t, uint32_t>::fn);
    svt.set(34, (void*)&lab::MockU32<34, uint32_t>::fn);
    subvt.set(9, (void*)&M9);
    bvt.set(34, (void*)&M34b);
    gvt.set(187, (void*)&lab::MockU32<187, uint32_t, uint32_t>::fn);
    s_g = g;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(b, sizeof b);
    sc.add(g, sizeof g);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, g, sizeof g);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(sub, 0, subvt.slot);
        lab::putp(b, 0, bvt.slot);
        lab::putp(g, 0, gvt.slot);
        lab::putp(self, 0x6E, sub);
        lab::put32(self, 0x84, lab::specialF32(c.rng));
        const uint32_t k = c.rng.below(3);
        const uint32_t id = (k == 0) ? (c.rng.u32() & 0xFFFF0000u) | lab::get32(self, 0x74) << 16 >> 16
                                     : (k == 1) ? (c.rng.u32() & 0xFFFF0000u) | (lab::get32(self, 0x76) & 0xFFFF) : c.rng.u32();
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, id, b); }, [&] { return h2::impl::ZItemContainer_vf207(self, nullptr, id, b); });
    }
}
