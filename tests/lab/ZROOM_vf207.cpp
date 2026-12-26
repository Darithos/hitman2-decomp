// Differential test: ZROOM_vf207 (0x0044EE70) against the original code. Situations: (a) the field this+0x97 holds a mock list object: slot 10 (RET 4) is a NAKED pass-through that returns
// its ENTRY EAX (= the vtable pointer), 0, or a random value; a non-zero result is returned at once (compared in full), zero falls through; (b) the field is 0: the allocator 0x004DFA10
// (cdecl, 1 arg, site 0x0044EE99) and the list constructor 0x005ADE50 (thiscall, args 0x20 and 0, RET 8, site 0x0044EEB7) are mocked, the constructor mock returns a DIFFERENT valid object than
// the allocation (the real one returns `this`); (c) the allocation fails: the original then dereferences address 0 (page 0 cannot be mapped), so this is run for the ORIGINAL ONLY with a
// vectored handler that supplies the faulting vtable load, no comparison (it only covers the `xor eax,eax` branch). After vf1 the walk over the room chain runs: this and 0..3 more nodes
// (vtable slot 9 returns the node's "next" pointer from node+0x40; 0x005BBFA0 is mocked at site 0x0044EEFE, thiscall with ECX = the dword at node+8, args 0x400000 and 0, RET 8).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_vf207.cpp"

namespace {
uint32_t __cdecl HV(void* self, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 3) { case 0: return eaxIn; case 1: return 0u; default: return lab::ret32(); }
}
__declspec(naked) void M10() {
    __asm {
        push dword ptr [esp + 4]
        push 10
        push eax
        push ecx
        call HV
        add  esp, 16
        ret  4
    }
}
uint32_t __fastcall Slot9(void* self, void*) {
    lab::rec(9u, self);
    return lab::get32(self, 0x40);
}
uint32_t g_allocRet = 0, g_ctorRet = 0;
uint32_t __cdecl AllocMock(uint32_t n) { lab::rec(0x004DFA10, nullptr, n); return g_allocRet; }
uint32_t __fastcall CtorMock(void* self, void*, uint32_t a1, uint32_t a2) { lab::rec(0x005ADE50, self, a1, a2); return g_ctorRet; }

uint32_t g_nullVt = 0;
LONG CALLBACK AvVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || !g_nullVt) return EXCEPTION_CONTINUE_SEARCH;
    const uint8_t* ip = (const uint8_t*)(uintptr_t)e->ContextRecord->Eip;
    if (ip[0] != 0x8B || (ip[1] & 0xC7) != 0x01 || e->ContextRecord->Ecx != 0) return EXCEPTION_CONTINUE_SEARCH;
    if (((ip[1] >> 3) & 7) == 0) e->ContextRecord->Eax = g_nullVt; else if (((ip[1] >> 3) & 7) == 2) e->ContextRecord->Edx = g_nullVt; else return EXCEPTION_CONTINUE_SEARCH;
    e->ContextRecord->Eip += 2;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x0044EE70, 179, ZROOM_vf207) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044EE70;
    void* const veh = AddVectoredExceptionHandler(1, AvVeh);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&AllocMock);
    cm.mock(0x005ADE50, (void*)&CtorMock);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0044EE99, 0x0044EEB7, 0x0044EEFE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtList, vtNode;
    vtList.set(10, (void*)&M10);
    vtList.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    vtNode.set(9, (void*)&Slot9);
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t n1[0x60], n2[0x60], n3[0x60];
    alignas(16) uint8_t objA[0x40], objB[0x40], allocBlk[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(n1, sizeof n1); sc.add(n2, sizeof n2); sc.add(n3, sizeof n3);
    sc.add(objA, sizeof objA); sc.add(objB, sizeof objB); sc.add(allocBlk, sizeof allocBlk);
    uint8_t* nodes[3] = {n1, n2, n3};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (uint8_t* n : nodes) lab::fill(c.rng, n, 0x60);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, allocBlk, sizeof allocBlk);
        lab::putp(self, 0, vtNode.slot);
        for (uint8_t* n : nodes) lab::putp(n, 0, vtNode.slot);
        lab::putp(objA, 0, vtList.slot);
        lab::putp(objB, 0, vtList.slot);
        lab::putp(allocBlk, 0, vtList.slot);
        const unsigned len = c.rng.below(4);                         // number of extra nodes after `this`
        uint8_t* prev = self;
        for (unsigned k = 0; k < len; ++k) { lab::putp(prev, 0x40, nodes[k]); prev = nodes[k]; }
        lab::put32(prev, 0x40, 0);
        const unsigned mode = c.rng.below(10);
        const uint32_t a1 = c.rng.u32();
        if (mode < 5) {
            lab::putp(self, 0x97, objA);
            g_allocRet = 0; g_ctorRet = 0;
            lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZROOM_vf207(self, nullptr, a1); });
        } else if (mode < 9) {
            lab::put32(self, 0x97, 0);
            g_allocRet = (uint32_t)(uintptr_t)allocBlk;
            g_ctorRet = (uint32_t)(uintptr_t)objB;
            lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZROOM_vf207(self, nullptr, a1); });
        } else {
            lab::put32(self, 0x97, 0);
            g_allocRet = 0; g_ctorRet = 0;
            g_nullVt = (uint32_t)(uintptr_t)vtList.slot;
            lab::g_env.reset(c.rng.u32());
            lab::Orig(c, [&] { return original(self, a1); });
            g_nullVt = 0;
        }
    }
    RemoveVectoredExceptionHandler(veh);
}
