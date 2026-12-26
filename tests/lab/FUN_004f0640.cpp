// Differential test: FUN_004f0640 (0x004F0640, __thiscall, no stack argument, plain RET). g_pSysInterface (0x006A8C64) points at the SysIf block, [blk+0x98] = the engine block.
// Direct callees mocked at their sites: 0x00422270 (site 0x004F0653; thiscall, no args) returns the mock object O; 0x00424330 (site 0x004F0680; thiscall RET 4) logs ECX and
// its argument (the dword slot 34 wrote into the local) and returns the mock object P; 0x005BB0F0 (site 0x004F06A8; thiscall, no args) returns the record block or 0.
// Virtual mocks: O slot 34 (2 args: the key address 0x00684EB4 and the address of the local; it logs the key and writes a scripted dword into the local);
// P slot 115 (1 arg; returns a scripted EAX whose AL is 0 or 1, upper bits random), P slot 9 (no args; returns the Q block, whose +8 is 0 or the C block);
// R = [this+0x6E] slot 157 (1 arg): a naked pass-through that logs ECX, its ENTRY EAX and the argument and returns its entry EAX (odd scripted value) or a scripted EAX.
// The record's byte +0x1C is 0 in half of the cases. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004f0640.cpp"

namespace {
uint8_t* g4F0640_O = nullptr;
uint8_t* g4F0640_P = nullptr;
uint8_t* g4F0640_Q = nullptr;
uint8_t* g4F0640_Rec = nullptr;
void* __fastcall M4F0640_422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return g4F0640_O;
}
void* __fastcall M4F0640_424330(void* self, void*, uint32_t a) {
    lab::rec(0x00424330, self, a);
    return g4F0640_P;
}
void* __fastcall M4F0640_5BB0F0(void* self, void*) {
    lab::rec(0x005BB0F0, self);
    return (lab::ret32() % 3 == 0) ? nullptr : g4F0640_Rec;
}
uint32_t __fastcall M4F0640_Vf34(void* self, void*, uint32_t key, uint32_t* out) {
    lab::rec(34, self, key);
    *out = lab::ret32();
    return lab::ret32();
}
void* __fastcall M4F0640_Vf9(void* self, void*) {
    lab::rec(9, self);
    return g4F0640_Q;
}
uint32_t __cdecl H4F0640_Vf157(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(157, ecxv, eaxIn, a);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? eaxIn : r;
}
__declspec(naked) void M4F0640_Vf157() {           // __thiscall, one stack argument, RET 4; EAX passes through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H4F0640_Vf157
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004F0640, 160, FUN_004f0640) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004F0640;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M4F0640_422270);
    cm.mock(0x00424330, (void*)&M4F0640_424330);
    cm.mock(0x005BB0F0, (void*)&M4F0640_5BB0F0);
    cm.sites({0x004F0653, 0x004F0680, 0x004F06A8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t O[0x20], P[0x20], Q[0x20], C[0x20], Rec[0x40], R[0x20];
    g4F0640_O = O; g4F0640_P = P; g4F0640_Q = Q; g4F0640_Rec = Rec;
    lab::MockVT vtO, vtP, vtR;
    vtO.set(34, (void*)&M4F0640_Vf34);
    vtP.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtP.set(9, (void*)&M4F0640_Vf9);
    vtR.set(157, (void*)&M4F0640_Vf157);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(O, sizeof O); sc.add(P, sizeof P); sc.add(Q, sizeof Q); sc.add(C, sizeof C); sc.add(Rec, sizeof Rec); sc.add(R, sizeof R);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, O, sizeof O); lab::fill(c.rng, P, sizeof P); lab::fill(c.rng, Q, sizeof Q);
        lab::fill(c.rng, C, sizeof C); lab::fill(c.rng, Rec, sizeof Rec); lab::fill(c.rng, R, sizeof R);
        sys.fill(c.rng);
        lab::putp(O, 0, vtO.slot);
        lab::putp(P, 0, vtP.slot);
        lab::putp(R, 0, vtR.slot);
        lab::putp(self, 0x6E, R);
        if (c.rng.below(4) == 0) lab::put32(Q, 8, 0); else lab::putp(Q, 8, C);
        if (c.rng.below(2) == 0) Rec[0x1C] = 0; else if (Rec[0x1C] == 0) Rec[0x1C] = (uint8_t)(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004f0640(self, nullptr); });
    }
}
