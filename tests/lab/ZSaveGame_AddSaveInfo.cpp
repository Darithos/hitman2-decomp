// Differential test: ZSaveGame_AddSaveInfo (0x0042B170) against the original code. Lab v2: the two direct calls are call mocks (callmock.h):
//   0x004DFA10 (site 0x0042B193, __cdecl, one argument): logs the size and returns a 0x1C-byte block (`memBlk`) or 0 (allocation failure);
//   0x005ADE50 (site 0x0042B1B4, __thiscall RET 8, two arguments): logs ECX (= the block) and both arguments and returns the list object `lobj` (its vtable is the mock vtable).
// The list object's vtable: slot 11 (RET 4: classInfo) returns one of two record blocks or 0 (the lookup misses), slot 1 (RET 4: classInfo) returns a record block + 4 (the original
// subtracts 4 from it and clears +4/+8 of the result). Both log their receiver and argument.
//   Paths: this->0x20 non-null (table exists) / null (allocation path, 4DFA10 = block or 0); vf11 hit / miss.
//   The allocation-failure path (this->0x20 stays 0): the original dereferences ECX = 0 at once (`mov eax,[ecx]` at 0x0042B1CF, then `mov edx,[ecx]` at 0x0042B1DC if vf11 also misses).
//   A vectored handler (below) answers those faulting loads of a `mov r32,[r32]` through a null register: it puts the mock vtable in the destination register and skips the
//   2-byte instruction; it does this for the original AND for the reimplementation (same decoding), so the null path is compared as well. The handler only acts on reads of address 0.
// Compared: full EAX, the call log, the post-state of this, the record blocks, memBlk and lobj.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSaveGame_AddSaveInfo.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_lobj[0x40];
alignas(16) uint8_t g_mem[0x20];
alignas(16) uint8_t g_rec[3][0x20];
lab::MockVT g_vt;
bool g_nullMode = false;

uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_mem;
}
uint32_t __fastcall MCtor(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005ADE50u, self, a, b);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_lobj;
}
uint32_t __fastcall V11(void* self, void*, uint32_t classInfo) {
    lab::rec(11u, self, classInfo);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return 0u;
        case 1: return (uint32_t)(uintptr_t)g_rec[0];
        default: return (uint32_t)(uintptr_t)g_rec[1];
    }
}
uint32_t __fastcall V1(void* self, void*, uint32_t classInfo) {
    lab::rec(1u, self, classInfo);
    const uint32_t r = lab::ret32();
    return (uint32_t)(uintptr_t)g_rec[(r & 1) ? 2 : 0] + 4u;
}
// Answer a faulting `mov r32,[r32]` (8B /r, mod = 00, rm = a register other than ESP/EBP) through a register that holds 0.
LONG CALLBACK NullVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || !g_nullMode) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ExceptionRecord->NumberParameters < 2 || e->ExceptionRecord->ExceptionInformation[0] != 0 || e->ExceptionRecord->ExceptionInformation[1] != 0) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* cx = e->ContextRecord;
    const uint8_t* ip = (const uint8_t*)(uintptr_t)cx->Eip;
    if (ip[0] != 0x8B) return EXCEPTION_CONTINUE_SEARCH;
    const unsigned modrm = ip[1], mod = modrm >> 6, reg = (modrm >> 3) & 7, rm = modrm & 7;
    if (mod != 0 || rm == 4 || rm == 5) return EXCEPTION_CONTINUE_SEARCH;
    DWORD* regs[8] = {&cx->Eax, &cx->Ecx, &cx->Edx, &cx->Ebx, &cx->Esp, &cx->Ebp, &cx->Esi, &cx->Edi};
    if (*regs[rm] != 0) return EXCEPTION_CONTINUE_SEARCH;
    *regs[reg] = (DWORD)(uintptr_t)g_vt.slot;
    cx->Eip += 2;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x0042B170, 165, ZSaveGame_AddSaveInfo) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042B170;
    void* const veh = AddVectoredExceptionHandler(1, NullVeh);
    g_vt.set(11, (void*)&V11);
    g_vt.set(1, (void*)&V1);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&MCtor);
    cm.sites({0x0042B193, 0x0042B1B4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_lobj, sizeof g_lobj);
    sc.add(g_mem, sizeof g_mem);
    for (int k = 0; k < 3; ++k) sc.add(g_rec[k], sizeof g_rec[k]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_lobj, sizeof g_lobj);
        lab::fill(c.rng, g_mem, sizeof g_mem);
        for (int k = 0; k < 3; ++k) lab::fill(c.rng, g_rec[k], sizeof g_rec[k]);
        lab::putp(g_lobj, 0, g_vt.slot);
        const bool haveTable = (c.rng.u32() % 3) != 0;
        lab::putp(g_self, 0x20, haveTable ? (void*)g_lobj : nullptr);
        const uint32_t classInfo = c.rng.u32(), size = c.rng.u32();
        g_nullMode = true;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, classInfo, size); }, [&] { return h2::impl::ZSaveGame_AddSaveInfo(g_self, nullptr, classInfo, size); });
        g_nullMode = false;
    }
    RemoveVectoredExceptionHandler(veh);
}
