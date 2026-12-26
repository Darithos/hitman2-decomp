// Differential test: ZTreeGroup_vf171 (0x004558E0) against the original code. Lab v2: the four direct calls are call mocks (callmock.h):
//   0x004DFA10 (site 0x00455903, __cdecl, one argument): logs the size and returns a block or 0 (allocation failure);
//   0x005ADE50 (site 0x00455921, __thiscall RET 8, two arguments): logs ECX and both arguments and returns the list object (mock vtable, slot 1 = RET 4);
//   0x00455A10 (site 0x00455953) and 0x00455C00 (site 0x00455969), both __thiscall RET 4: log ECX = this and the argument; 0x00455C00 returns a random FULL EAX.
// The geometry object a1 has two mock vtables: slot 187 (RET 0) returns a random EAX with junk above AL (only AL is tested), slot 188 (RET 0) is a NAKED pass-through that returns its ENTRY
// EAX (= a1's vtable pointer; one vtable is 256-aligned so that its AL is 0, the other has a non-zero AL) half of the time, else a random value: the final EAX (the vf188 result when AL = 0) only
// matches if the reimplementation preloads EAX with a1's vtable pointer. this+0x77 (unaligned) is the list pointer or 0 (allocation path).
// The allocation-failure path (this+0x77 stays 0): the original dereferences it at once (`mov eax,[ecx]` at 0x0045593C); a vectored handler (below) answers a faulting `mov r32,[r32]` through a
// null register with the list mock vtable and skips the instruction, for the original AND the reimplementation, so that path is compared too. Compared: full EAX, call log, all blocks.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf171.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];
alignas(16) uint8_t g_list[0x40];
alignas(16) uint8_t g_mem[0x20];
alignas(16) uint8_t g_geom[0x40];
lab::MockVT g_vtList, g_vtG1;
alignas(256) lab::MockVT g_vtG0;
bool g_nullMode = false;

uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)g_mem;
}
uint32_t __fastcall MCtor(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005ADE50u, self, a, b);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_list;
}
uint32_t __fastcall V187(void* self, void*) {
    lab::rec(187u, self);
    const uint32_t r = lab::ret32();
    return (lab::ret32() & 0xFFFFFF00u) | ((r & 1) ? (1u + (r >> 8) % 255u) : 0u);
}
uint32_t __cdecl H188(void* self, uint32_t eaxIn) {
    lab::rec(188u, self);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return (lab::ret32() & 0xFFFFFF00u) | ((r & 2) ? (1u + (r >> 8) % 255u) : 0u);
}
__declspec(naked) void Mock188() {
    __asm {
        push eax
        push ecx
        call H188
        add  esp, 8
        ret
    }
}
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
    *regs[reg] = (DWORD)(uintptr_t)g_vtList.slot;
    cx->Eip += 2;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x004558E0, 161, ZTreeGroup_vf171) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004558E0;
    void* const veh = AddVectoredExceptionHandler(1, NullVeh);
    g_vtList.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    for (lab::MockVT* v : {&g_vtG0, &g_vtG1}) {
        v->set(187, (void*)&V187);
        v->set(188, (void*)&Mock188);
    }
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&MCtor);
    cm.mock(0x00455A10, (void*)&lab::MockU32<0x00455A10, uint32_t>::fn);
    cm.mock(0x00455C00, (void*)&lab::MockU32<0x00455C00, uint32_t>::fn);
    cm.sites({0x00455903, 0x00455921, 0x00455953, 0x00455969});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_list, sizeof g_list);
    sc.add(g_mem, sizeof g_mem);
    sc.add(g_geom, sizeof g_geom);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_list, sizeof g_list);
        lab::fill(c.rng, g_mem, sizeof g_mem);
        lab::fill(c.rng, g_geom, sizeof g_geom);
        lab::putp(g_list, 0, g_vtList.slot);
        lab::putp(g_geom, 0, (c.rng.u32() & 1) ? g_vtG0.slot : g_vtG1.slot);
        lab::putp(g_self, 0x77, (c.rng.below(3) != 0) ? (void*)g_list : nullptr);
        const uint32_t a1 = (uint32_t)(uintptr_t)g_geom;
        g_nullMode = true;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1); }, [&] { return h2::impl::ZTreeGroup_vf171(g_self, nullptr, a1); });
        g_nullMode = false;
    }
    RemoveVectoredExceptionHandler(veh);
}
