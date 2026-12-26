// Differential test: ZHITMAN2_IsItemInInventory (0x0051A4A0, thiscall, two stack arguments (name pointer, a byte flag), RET 8). The full EAX is compared (0, or the 0x00424310 result).
// Mocks: this slot 70 (begin: fills the 16-byte local region behind its pointer argument: R2; the iterator object about 5 times in 6, else null), iterator slots 18 (first, result ignored) and 20 (next: a NAKED
// mock; writes the element pointer behind its argument, null a quarter of the time, and on the FIRST call (entry EAX = the vtable pointer) sometimes returns its entry EAX unchanged / only AL; the loop calls
// enter with a stack address in EAX and always get a full random result), direct 0x00424330 (GeomRef -> pointer: one of three item blocks or null), 0x00424310 (found item -> result), 0x00619070 (__cdecl
// strcmp-like, zero a third of the time). Items: slot 115 (bool AL, one argument), slot 177 (returns a type object whose +4 is a name pointer or null). Global fixture: g_pSysInterface (0x006A8C64).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZHITMAN2_IsItemInInventory.cpp"

namespace {
alignas(16) uint8_t g_it_51a4a0[0x40];
alignas(16) uint8_t g_item_51a4a0[3][0x40];
alignas(16) uint8_t g_tobj_51a4a0[0x40];
uint32_t g_eaxOut_51a4a0 = 0;
uint32_t __fastcall M70(void* self, void*, uint32_t id, uint32_t* p, uint32_t z) {
    lab::rec(70, self, id, z);
    p[0] = (lab::ret32() % 6 == 0) ? 0u : (uint32_t)(uintptr_t)g_it_51a4a0;
    p[1] = lab::ret32(); p[2] = lab::ret32(); p[3] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M18(void* self, void*, uint32_t* p) {
    lab::rec(18, self);
    p[0] = lab::ret32(); p[1] = lab::ret32(); p[2] = lab::ret32();
    return lab::ret32();
}
void __cdecl H20(void* ecxIn, uint32_t eaxIn, uint32_t* p) {
    const bool first = (eaxIn == *(uint32_t*)ecxIn);
    if (first) lab::rec(20, ecxIn, eaxIn); else lab::rec(20, ecxIn);
    p[0] = (lab::ret32() % 4 == 0) ? 0u : (lab::ret32() | 1u);          // the element reference (null ends the loop)
    p[1] = lab::ret32(); p[2] = lab::ret32();
    if (!first) { g_eaxOut_51a4a0 = lab::ret32(); return; }
    switch (lab::ret32() % 3) {
        case 0: g_eaxOut_51a4a0 = eaxIn; break;
        case 1: g_eaxOut_51a4a0 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_eaxOut_51a4a0 = lab::ret32(); break;
    }
}
__declspec(naked) void M20() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20
        add  esp, 12
        mov  eax, dword ptr [g_eaxOut_51a4a0]
        ret  4
    }
}
uint32_t __fastcall M177(void* self, void*) { lab::rec(177, self); return (uint32_t)(uintptr_t)g_tobj_51a4a0; }
uint32_t __cdecl M619070(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (const void*)a, (const void*)b);
    return (lab::ret32() % 3 == 0) ? 0u : lab::ret32() | 1u;
}
} // namespace

LAB_TEST(0x0051A4A0, 286, ZHITMAN2_IsItemInInventory) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, uint32_t);
    const Fn original = (Fn)0x0051A4A0;
    alignas(16) uint8_t self[0x1000];
    lab::MockVT selfvt, itvt, itemvt;
    selfvt.set(70, (void*)&M70);
    itvt.set(18, (void*)&M18);
    itvt.set(20, (void*)&M20);
    itemvt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    itemvt.set(177, (void*)&M177);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_it_51a4a0, sizeof g_it_51a4a0);
    for (int k = 0; k < 3; ++k) sc.add(g_item_51a4a0[k], sizeof g_item_51a4a0[k]);
    sc.add(g_tobj_51a4a0, sizeof g_tobj_51a4a0);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, void*>::fn);
    cm.mock(0x00619070, (void*)&M619070);
    cm.sites({0x0051A503, 0x0051A53D, 0x0051A556, 0x0051A572, 0x0051A5B0});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_retPtrs = {g_item_51a4a0[0], g_item_51a4a0[1], g_item_51a4a0[2], nullptr};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_it_51a4a0, sizeof g_it_51a4a0);
        for (int k = 0; k < 3; ++k) { lab::fill(c.rng, g_item_51a4a0[k], sizeof g_item_51a4a0[k]); lab::putp(g_item_51a4a0[k], 0, itemvt.slot); if (c.rng.below(3) == 0) lab::put32(g_item_51a4a0[k], 4, 0); }
        lab::fill(c.rng, g_tobj_51a4a0, sizeof g_tobj_51a4a0);
        if (c.rng.below(3) == 0) lab::put32(g_tobj_51a4a0, 4, 0);
        sys.fill(c.rng);
        lab::putp(self, 0, selfvt.slot);
        lab::putp(g_it_51a4a0, 0, itvt.slot);
        const char* a1 = (const char*)(uintptr_t)c.rng.u32();
        const uint32_t a2 = c.rng.below(3) == 0 ? 0u : (c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZHITMAN2_IsItemInInventory(self, nullptr, a1, a2); });
    }
}
