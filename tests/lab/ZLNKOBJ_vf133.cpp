// Differential test: ZLNKOBJ_vf133 (0x0047EE20): SEH frame, 0x14-byte frame (qword temp + 12-byte iterator), x87 (fild qword / fadd float / fstp float), 15 calls, RET 0x14.
//   * direct calls mocked: 0x004DFA10 (__cdecl), 0x005AEDD0 (ctor RET 8: writes the list vtable, returns this), 0x0047B920 (RET 4), 0x0047B5F0 (RET 8);
//   * the record list M (this+0x18): preset (1 of 2 blocks) or created on demand; mock vtable: slot 18 / 17 / 21 take the address of the 12-byte iterator ON THE STACK: they log its CONTENTS
//     (never the address), and write all 12 bytes; slot 21 returns a record block E (its dword +0x48 is -1 half of the time) or 0 (ends the loop; ~1/3); slot 1 returns the new record Q; slot 8 logs;
//   * `this`: slot 155 (RET 4), slot 201 (RET 8) and the loaded object P = this+0x5C: slot 8 (RET 4) are NAKED pass-through mocks that return their ENTRY EAX unchanged (or 0 / junk): the original's
//     EAX at those calls is the vtable pointer of `this`, the slot-155 result and the slot-201 or slot-155 result respectively, which reaches Q+0x10 / the slot-133 first argument;
//     slot 201 only defines AL (upper bits = entry EAX), slot 133 (RET 0x14, five args) logs;
//   * g_pSysInterface = SysIf fixture (the unaligned dword at +0x195B is the fild source); the float argument covers NaN/inf/denormal bit patterns; run the test at FNLAB_PC=24/53/64.
//   NULL ALLOCATION: the original stores 0 and then dereferences it (`mov eax,[ecx]`); page 0 cannot be mapped. Those runs are ORIGINAL ONLY: a vectored handler answers the faulting
//   `mov eax,[ecx]` with a mock vtable (so the following calls run with ECX = 0), nothing is compared there; it covers the one instruction that exists only on that path.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf133.cpp"

namespace {
alignas(16) uint8_t g_mem[2][0x40];
alignas(16) uint8_t g_Q[2][0x100];
alignas(16) uint8_t g_E[2][0x80];
void* g_vtM = nullptr;
bool g_allocNull = false;

void* __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    if (g_allocNull) return nullptr;
    return g_mem[r & 1];
}
uint32_t __fastcall MCtor(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005AEDD0u, self, a, b);
    lab::putp(self, 0, g_vtM);
    return (uint32_t)(uintptr_t)self;
}
void logIt(const void* it) { for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(it, 4 * k)); }
void writeIt(void* it) { for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32()); }
uint32_t __fastcall S18(void* self, void*, void* it) { lab::rec(18u, self); writeIt(it); return lab::ret32(); }          // iterator begin: its input is uninitialised stack, never logged
uint32_t __fastcall S17(void* self, void*, void* it) { lab::rec(17u, self); logIt(it); writeIt(it); return lab::ret32(); }
void* __fastcall S21(void* self, void*, void* it) {
    lab::rec(21u, self);
    logIt(it);
    writeIt(it);
    const uint32_t r = lab::ret32();
    return (r % 3) == 0 ? nullptr : (void*)g_E[(r >> 8) & 1];
}
void* __fastcall S1(void* self, void*, uint32_t flags) {
    lab::rec(1u, self, flags);
    return g_Q[lab::ret32() & 1];
}
uint32_t __cdecl H155(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(155u, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M155() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H155
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H201(void* self, uint32_t eaxIn, uint32_t q, uint32_t flags) {
    lab::rec(201u, self, q, flags);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        default: return lab::ret32();
    }
}
__declspec(naked) void M201() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H201
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H8P(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(0x1008u, self, a1);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return lab::ret32() | 1u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M8P() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H8P
        add  esp, 12
        ret  4
    }
}
void* g_fakeVt = nullptr;
volatile bool g_vehOn = false;
LONG CALLBACK NullVeh(EXCEPTION_POINTERS* e) {
    if (!g_vehOn || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    if ((e->ContextRecord->Eip == 0x0047EEE4 || e->ContextRecord->Eip == 0x0047EF50) && e->ContextRecord->Ecx == 0) {   // `mov eax,[ecx]` on the null record list
        e->ContextRecord->Eax = (DWORD)(uintptr_t)g_fakeVt;
        e->ContextRecord->Eip += 2;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x0047EE20, 393, ZLNKOBJ_vf133) {
    typedef void*(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047EE20;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005AEDD0, (void*)&MCtor);
    cm.mock(0x0047B920, (void*)&lab::MockU32<0x0047B920, uint32_t>::fn);
    cm.mock(0x0047B5F0, (void*)&lab::MockU32<0x0047B5F0, void*, void*>::fn);
    cm.sites({0x0047EE59, 0x0047EE77, 0x0047EEBA, 0x0047EEF0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtM, vtP;
    vtM.set(18, (void*)&S18);
    vtM.set(17, (void*)&S17);
    vtM.set(21, (void*)&S21);
    vtM.set(1, (void*)&S1);
    vtM.set(8, (void*)&lab::MockU32<8, void*>::fn);
    vtSelf.set(155, (void*)&M155);
    vtSelf.set(201, (void*)&M201);
    vtSelf.set(133, (void*)&lab::MockU32<133, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtP.set(8, (void*)&M8P);
    g_vtM = vtM.slot;
    g_fakeVt = vtM.slot;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objP[0x40];
    alignas(16) uint8_t mList[2][0x40];
    alignas(16) uint8_t a1blk[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objP, sizeof objP);
    sc.add(mList[0], sizeof mList[0]);
    sc.add(mList[1], sizeof mList[1]);
    sc.add(a1blk, sizeof a1blk);
    for (int k = 0; k < 2; ++k) { sc.add(g_mem[k], sizeof g_mem[k]); sc.add(g_Q[k], sizeof g_Q[k]); sc.add(g_E[k], sizeof g_E[k]); }
    sys.declare(sc);
    PVOID veh = AddVectoredExceptionHandler(1, NullVeh);
    auto prepare = [&](bool nullList) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objP, sizeof objP);
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, mList[k], sizeof mList[k]);
            lab::fill(c.rng, g_mem[k], sizeof g_mem[k]);
            lab::fill(c.rng, g_Q[k], sizeof g_Q[k]);
            lab::fill(c.rng, g_E[k], sizeof g_E[k]);
            lab::putp(mList[k], 0, vtM.slot);
            lab::put32(g_E[k], 0x48, c.rng.coin() ? 0xFFFFFFFFu : c.rng.u32());
        }
        lab::fill(c.rng, a1blk, sizeof a1blk);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objP, 0, vtP.slot);
        lab::putp(self, 0x5C, objP);
        if (nullList) lab::put32(self, 0x18, 0);
        else switch (c.rng.below(3)) {
            case 0: lab::putp(self, 0x18, mList[0]); break;
            case 1: lab::putp(self, 0x18, mList[1]); break;
            default: lab::put32(self, 0x18, 0); break;
        }
    };
    {   // null allocation: original only, traced first (lab::Orig traces only the first 3000 runs of a test)
        g_vehOn = true;
        for (int i = 0; i < 60; ++i) {
            prepare(true);
            g_allocNull = true;
            sc.save();
            lab::g_env.reset(c.rng.u32());
            void* const a1 = a1blk;
            const uint32_t flags = (i & 1) ? (c.rng.u32() | 1u) : (c.rng.u32() & ~1u), tb = lab::specialF32q(c.rng), a4 = c.rng.u32(), a5 = c.rng.u32();
            lab::Orig(c, [&] { return original(self, a1, flags, tb, a4, a5); });
            sc.restore();
            ++c.cases;
        }
        g_allocNull = false;
        g_vehOn = false;
    }
    for (int i = 0; i < 8000; ++i) {
        prepare(false);
        g_allocNull = false;
        void* const a1 = (c.rng.below(8) == 0) ? nullptr : (void*)a1blk;
        const uint32_t flags = (c.rng.coin() ? 1u : 0u) | (c.rng.u32() & ~1u);
        const uint32_t tb = lab::specialF32(c.rng), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, flags, tb, a4, a5); },
                  [&] { return h2::impl::ZLNKOBJ_vf133(self, nullptr, a1, flags, tb, a4, a5); });
    }
    RemoveVectoredExceptionHandler(veh);
}
