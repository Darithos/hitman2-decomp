// Differential test: ZWINGROUP_vf173 (0x004BAD20) against the original code. Lab v2 + global fixture g_pSysInterface (0x006A8C64, tests/lab/sysif.h: the engine object is [sys+0x98]).
// All five direct calls/jumps are mocked by NAKED pass-throughs (calls 0x004BAD2E/0x004BAD41/0x004BAD52/0x004BAD5A and the tail `jmp` 0x004BAD6C): each logs ECX AND its ENTRY EAX,
// so the preload of EAX (sys for IsLoading, the previous result for the others) is checked directly in the call log.
//  * 0x0041CBC0 IsLoading writes AL only: EAX = (entry EAX & 0xFFFFFF00) | AL, AL = 0 half of the time (the update path) and non-zero otherwise (the early exit);
//  * 0x005BBFA0 (RET 8) and 0x005BBC80 return either their entry EAX unchanged or a random value;
//  * 0x0041CDB0 / 0x0041CDA0 never write EAX (like the real `dec/inc [ecx+0xBB3]; ret`): they return the entry EAX and do the inc/dec on [ecx+0xBB3] of the engine object, so a
//    wrong ECX shows in the post-state;
//  * RE-READS: the mocks of 0x005BBFA0 / 0x005BBC80 switch g_pSysInterface to a second block, the mock of 0x0041CDB0 switches [this+8] to another child block, half of the time each
//    (the original re-reads the global before 0x0041CDB0 and before the tail jump, and [this+8] before 0x005BBC80).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINGROUP_vf173.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_child2 = nullptr;
lab::SysIf* g_alt = nullptr;
void switchSys() { lab::putp((void*)(uintptr_t)0x006A8C64, 0, g_alt->blk); }

uint32_t __cdecl H41CBC0(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x0041CBC0, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    return (eaxIn & 0xFFFFFF00u) | ((r & 1) ? 0u : ((r >> 8) | 1u) & 0xFFu);
}
__declspec(naked) void M41CBC0() {
    __asm {
        push eax
        push ecx
        call H41CBC0
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H5BBFA0(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(0x005BBFA0, ecxv, eaxIn, a, b);
    const uint32_t r = lab::ret32();
    if (r & 2) switchSys();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M5BBFA0() {          // RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H5BBFA0
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H41CDB0(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x0041CDB0, ecxv, eaxIn);
    lab::put32(ecxv, 0xBB3, lab::get32(ecxv, 0xBB3) - 1u);
    if (lab::ret32() & 1) lab::putp(g_self, 8, g_child2);
    return eaxIn;
}
__declspec(naked) void M41CDB0() {
    __asm {
        push eax
        push ecx
        call H41CDB0
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H5BBC80(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BBC80, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 2) switchSys();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M5BBC80() {
    __asm {
        push eax
        push ecx
        call H5BBC80
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H41CDA0(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x0041CDA0, ecxv, eaxIn);
    lab::put32(ecxv, 0xBB3, lab::get32(ecxv, 0xBB3) + 1u);
    return eaxIn;
}
__declspec(naked) void M41CDA0() {
    __asm {
        push eax
        push ecx
        call H41CDA0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004BAD20, 83, ZWINGROUP_vf173) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BAD20;
    lab::CallMocks cm;
    cm.mock(0x0041CBC0, (void*)&M41CBC0);
    cm.mock(0x005BBFA0, (void*)&M5BBFA0);
    cm.mock(0x0041CDB0, (void*)&M41CDB0);
    cm.mock(0x005BBC80, (void*)&M5BBC80);
    cm.mock(0x0041CDA0, (void*)&M41CDA0);
    cm.sites({0x004BAD2E, 0x004BAD41, 0x004BAD52, 0x004BAD5A, 0x004BAD6C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t child1[0x20];
    alignas(16) uint8_t child2[0x20];
    g_self = self;
    g_child2 = child2;
    lab::SysIf sys, alt;
    g_alt = &alt;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child1, sizeof child1);
    sc.add(child2, sizeof child2);
    sc.add(alt.blk, sizeof alt.blk);
    sc.add(alt.engine, sizeof alt.engine);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child1, sizeof child1);
        lab::fill(c.rng, child2, sizeof child2);
        sys.fill(c.rng);
        alt.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                    // the mocks switch the global: point it at the first block again
        lab::putp(self, 8, child1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINGROUP_vf173(self, nullptr); });
    }
}
