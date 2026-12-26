// Differential test: ZEngineDataBase_CalcAllMinMax (0x0041CEF0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) -> lab::SysIf block (+0x98 = the engine object,
// passed as ECX to 0x00424320 and logged).
// Mock memory (rebuilt every iteration): 6 "node" blocks (+0x50 next sibling: forward links only, +0x54 object pointer, node 0 may have +0x54 == 0 -> the 0x200002 default flags path),
// 6 "geometry object" blocks with a MockVT (slots 0, 145, 162, 163) and +0x0C -> one of 4 flag blocks whose dword at +0x23 (unaligned) is random (bit 0x100000 decides about 0x005BBB50).
// The REFTAB mock object (slots 18 and 20) is null one time in eight (the `test ebx,ebx` exit).
// The iterator L (12 bytes) and the list X (0x24 bytes) live on the stack of the function, so the mocks log relative information: the list ctor mock records X and every later pointer
// argument is logged as a marker when it equals &L (= X - 0xC) or &X; X-taking mocks log a HASH of its 0x24 bytes (the ctor writes all of them, R2).
// Callee-EAX: slot 20 (EAX at the call = &L), slots 163 / 145 (EAX at the call = the object's vtable pointer) and the list destructor 0x005ADE90 (EAX at the call = 0) are NAKED
// pass-through mocks that sometimes return their ENTRY EAX unchanged (like the real callees may); the results are used (ref -> 0x00424320, AH test, 0x005AED90 argument, the function's EAX),
// so the original's EAX at each call must be reproduced (preload thunks in the reimplementation); the function's EAX is compared in full.
// The naked mocks also LOG their entry EAX (the original's EAX at the call: &L, the vtable pointer, 0), so a missing / wrong preload shows even when the scripted result hides it.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_CalcAllMinMax.cpp"

namespace {
alignas(16) uint8_t g_node[6][0x80];
alignas(16) uint8_t g_obj[6][0x40];
alignas(16) uint8_t g_flag[4][0x40];
uint8_t* g_X = nullptr;                                    // the list object on the current run's stack (set by the ctor mock)

bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }
uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// a pointer-valued argument: &L / &X are replaced by markers (stack addresses differ between the runs)
uint32_t logP(uint32_t v) {
    if (g_X && v == A(g_X) - 0xC) return 0x1E1E0001u;
    if (g_X && v == A(g_X)) return 0x1E1E0002u;
    return v;
}
void scriptIter(void* L, bool mayBeEmpty, uint32_t r) {         // write the 12-byte iterator
    lab::put32(L, 4, lab::ret32());
    lab::put32(L, 8, lab::ret32());
    lab::put32(L, 0, (mayBeEmpty && (r % 3) == 0) ? 0u : (lab::ret32() | 1u));
}

// list object X (stack)
uint32_t __fastcall M5AEA90(void* self, void*, uint32_t a, uint32_t b) {
    g_X = static_cast<uint8_t*>(self);
    lab::rec(0x005AEA90, nullptr, a, b);
    lab::g_env.log.push_back(logP(A(self)));
    fillObj(self, 0x24);
    return lab::ret32();
}
uint32_t __fastcall M5AED90(void* self, void*, uint32_t o, uint32_t n) {
    lab::rec(0x005AED90, nullptr, o, logP(n));
    logObj(self, 0x24);
    return lab::ret32();
}
uint32_t __fastcall M5AEB20(void* self, void*) {
    lab::rec(0x005AEB20, nullptr);
    logObj(self, 0x24);
    return lab::ret32();
}
uint32_t __fastcall M5AE2A0(void* self, void*, void* L) {
    lab::rec(0x005AE2A0, nullptr, logP(A(L)));
    logObj(self, 0x24);
    scriptIter(L, true, lab::ret32());
    return A(L);                                                   // the real callee returns its argument (mov eax,[esp+4])
}
uint32_t __fastcall M5AE350(void* self, void*, void* L) {
    lab::rec(0x005AE350, nullptr, logP(A(L)));
    logObj(self, 0x24);
    scriptIter(L, true, lab::ret32());
    return A(g_obj[lab::ret32() % 6]);
}
uint32_t __cdecl H5ADE90(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005ADE90, nullptr, eaxIn);                         // the original's EAX at the call (0) is part of the log
    logObj(ecxv, 0x24);
    const uint32_t r = lab::ret32();
    if (r & 3) return eaxIn;                                       // empty list: returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M5ADE90() {                                 // __thiscall, no stack args, RET 0
    __asm {
        push eax
        push ecx
        call H5ADE90
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M424320(void* self, void*, uint32_t ref) {
    lab::rec(0x00424320, self, logP(ref));
    const uint32_t v = lab::ret32() % 8;
    return v == 0 ? 0u : A(g_node[(v - 1) % 6]);
}

// REFTAB mock object
uint32_t __fastcall M18(void* self, void*, void* L) {
    lab::rec(18, self, logP(A(L)));
    fillObj(L, 12);
    return lab::ret32();
}
uint32_t __cdecl H20(void* ecxv, uint32_t eaxIn, void* L) {
    lab::rec(20, ecxv, logP(A(L)), logP(eaxIn));            // EAX at the call must be &L
    scriptIter(L, true, lab::ret32());
    const uint32_t r = lab::ret32();
    switch (r & 3) { case 0: return eaxIn; case 1: return lab::ret32(); default: return lab::ret32() | 1u; }
}
__declspec(naked) void M20() {                                     // __thiscall(ecx, 1 stack arg), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20
        add  esp, 12
        ret  4
    }
}

// geometry object mock slots
uint32_t __cdecl H163(void* ecxv, uint32_t eaxIn) {
    lab::rec(163, ecxv, eaxIn);                                 // EAX at the call must be the vtable pointer
    const uint32_t r = lab::ret32();
    switch (r & 3) { case 0: return eaxIn; case 1: return lab::ret32() | 0x4000u; default: return lab::ret32() & ~0x4000u; }
}
__declspec(naked) void M163() {                                    // __thiscall, no stack args
    __asm {
        push eax
        push ecx
        call H163
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H145(void* ecxv, uint32_t eaxIn) {
    lab::rec(145, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M145() {                                    // __thiscall, no stack args
    __asm {
        push eax
        push ecx
        call H145
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0041CEF0, 387, ZEngineDataBase_CalcAllMinMax) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041CEF0;
    lab::CallMocks cm;
    cm.mock(0x005AEA90, (void*)&M5AEA90);
    cm.mock(0x00424320, (void*)&M424320);
    cm.mock(0x005BBB50, (void*)&lab::MockU32<0x005BBB50, uint32_t>::fn);
    cm.mock(0x005AED90, (void*)&M5AED90);
    cm.mock(0x005AEB20, (void*)&M5AEB20);
    cm.mock(0x005AE2A0, (void*)&M5AE2A0);
    cm.mock(0x005AE350, (void*)&M5AE350);
    cm.mock(0x005ADE90, (void*)&M5ADE90);
    cm.sites({0x0041CF12, 0x0041CF5D, 0x0041CF87, 0x0041CFC6, 0x0041CFEF, 0x0041CFFD, 0x0041D00B, 0x0041D040, 0x0041D05B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtRt, vtObj;
    vtRt.set(18, (void*)&M18);
    vtRt.set(20, (void*)&M20);
    vtObj.set(0, (void*)&lab::MockU32<0>::fn);
    vtObj.set(145, (void*)&M145);
    vtObj.set(162, (void*)&lab::MockU32<162, uint32_t, uint32_t>::fn);
    vtObj.set(163, (void*)&M163);
    alignas(16) uint8_t rt[0x40];
    alignas(16) uint8_t selfBlk[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(rt, sizeof rt);
    for (auto& n : g_node) sc.add(n, sizeof n);
    for (auto& o : g_obj) sc.add(o, sizeof o);
    for (auto& f : g_flag) sc.add(f, sizeof f);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, rt, sizeof rt);
        lab::putp(rt, 0, vtRt.slot);
        sys.fill(c.rng);
        for (auto& f : g_flag) { lab::fill(c.rng, f, sizeof f); lab::put32(f, 0x23, c.rng.u32()); }
        for (auto& o : g_obj) {
            lab::fill(c.rng, o, sizeof o);
            lab::putp(o, 0, vtObj.slot);
            lab::putp(o, 0xC, g_flag[c.rng.u32() % 4]);
        }
        for (int k = 0; k < 6; ++k) {
            lab::fill(c.rng, g_node[k], sizeof g_node[k]);
            const bool link = (c.rng.u32() & 1) != 0 && k < 5;                                   // forward links only: no cycles, node 0 is never a sibling
            lab::putp(g_node[k], 0x50, link ? static_cast<void*>(g_node[k + 1 + c.rng.u32() % (5 - k)]) : nullptr);
            const bool noObj = (k == 0) && (c.rng.u32() & 1);
            lab::putp(g_node[k], 0x54, noObj ? nullptr : static_cast<void*>(g_obj[c.rng.u32() % 6]));
        }
        void* const rtp = ((c.rng.u32() & 7) == 0) ? nullptr : static_cast<void*>(rt);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(selfBlk, rtp); }, [&] { return h2::impl::ZEngineDataBase_CalcAllMinMax(selfBlk, nullptr, rtp); });
    }
}
