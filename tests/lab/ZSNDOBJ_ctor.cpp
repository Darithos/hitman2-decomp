// Differential test: ZSNDOBJ_ctor (0x00454590) against the original code. Direct calls mocked (callmock.h):
//  * 0x00455100 base ctor (thiscall, 3 args): scribbles the first 0x30 bytes of the object (random [this+8] is only logged as ECX of 0x005BBFA0);
//  * 0x005BBFA0 (thiscall, 2 args), 0x004206E0 (thiscall, 4 args, FULL random EAX: only AX may be stored, as a word, into the two WORD globals 0x006AB546 / 0x006AB544),
//    0x0041CBC0 (IsLoading, AL = 0/1 with random junk in the upper EAX bits: only AL may decide);
//  * 0x00424310 (thiscall, 1 arg): NAKED mock that returns its entry EAX unchanged / a partial AL write / a random value (the result is stored in S[0]: EAX at the call must be the slot-17
//    result), and sometimes re-points [this+0x18] at another record (the later stores must use the RE-READ pointer);
//  * 0x00454760 (this = S+0x64, pointer to a local): logs the VALUE behind the pointer (must be 0), writes a scripted dword to [this], sometimes re-points [this+0x18];
//  * 0x00454CD0 (this, one dword argument = 100.0f): sometimes re-points [this+0x18] again.
// The sound pool object [[0x006A8C64]+0x189C] (null in a third of the iterations) has a hand-made vtable whose slot 17 (+0x44) is a NAKED mock returning the new record S with
// the original's EAX discipline: the vtable lives in the same 256-byte window as S, so `(EAX at the call & 0xFFFFFF00) | (S & 0xFF)` is S only when EAX at the call is the vtable pointer
// (the preload thunk). Global fixtures: 0x006A8C64 (sysif.h: +0x98 engine, +0x189C pool), 0x006AB544 (4 bytes: both word globals).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSNDOBJ_ctor.cpp"

namespace {
uint8_t* g_self;
uint8_t* g_S;             // the record the slot-17 mock returns (arena + 0x80)
uint8_t* g_S2;
uint8_t* g_S3;
int g_flags;

uint32_t __fastcall M455100(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x00455100, self, a, b, d);
    for (size_t k = 0; k < 0x30; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl H17(void* ecxv, uint32_t eaxIn) {
    lab::rec(17, ecxv);
    const uint32_t s = (uint32_t)(uintptr_t)g_S;
    return (lab::ret32() & 1) ? ((eaxIn & 0xFFFFFF00u) | (s & 0xFFu)) : s;
}
__declspec(naked) void M17() {            // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H17
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H424310(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(0x00424310, ecxv, a[0]);
    if (g_flags & 1) lab::put32(g_self, 0x18, (uint32_t)(uintptr_t)g_S2);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M424310() {        // __thiscall, one stack argument, RET 4
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H424310
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M454760(void* self, void*, const uint32_t* src) {
    lab::rec(0x00454760, self, src[0]);
    lab::put32(self, 0, lab::ret32());
    if (g_flags & 2) lab::put32(g_self, 0x18, (uint32_t)(uintptr_t)g_S3);
    return lab::ret32();
}
uint32_t __fastcall M454CD0(void* self, void*, uint32_t bits) {
    lab::rec(0x00454CD0, self, bits);
    if (g_flags & 4) lab::put32(g_self, 0x18, (uint32_t)(uintptr_t)((g_flags & 8) ? g_S3 : g_S2));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00454590, 462, ZSNDOBJ_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00454590;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&M455100);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x0041CBC0, (void*)&lab::MockBool<0x0041CBC0>::fn);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x00454760, (void*)&M454760);
    cm.mock(0x00454CD0, (void*)&M454CD0);
    cm.sites({0x004545BF, 0x004545D9, 0x004545F6, 0x0045461A, 0x00454643, 0x00454671, 0x0045469D, 0x004546EA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(256) static uint8_t arena[0x400];       // [0, 0x80) the pool's vtable, [0x80, 0x180) the record S (same 256-byte window as the vtable)
    alignas(16) uint8_t obj[2][0x40];
    alignas(16) uint8_t S2[0x100], S3[0x100], pool[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(arena, sizeof arena);
    sc.add(S2, sizeof S2);
    sc.add(S3, sizeof S3);
    sc.add(pool, sizeof pool);
    sys.declare(sc);
    sc.global(0x006AB544, 4);
    g_S = arena + 0x80; g_S2 = S2; g_S3 = S3;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, S2, sizeof S2);
        lab::fill(c.rng, S3, sizeof S3);
        lab::fill(c.rng, pool, sizeof pool);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(arena, 0x44, (void*)&M17);
        lab::putp(pool, 0, arena);
        lab::put32(sys.blk, 0x189C, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)pool);
        g_flags = (int)(c.rng.u32() & 15u);
        if (c.rng.coin()) g_flags &= ~7;
        void* const self = obj[c.rng.u32() & 1];
        g_self = (uint8_t*)self;
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZSNDOBJ_ctor(self, nullptr, a1, a2, a3); });
    }
}
