// Differential test: ZItemContainer_vf083 (0x00478E90) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 engine, engine+0xAD8 read).
// Lab v2: nine direct call sites mocked (0x4736E0, alloc 0x4DFA10 (cdecl), ctor 0x5ADE50, 0x424330 / 0x424310, 0x5B3060, string dtor 0x5B28D0). One universal mock vtable serves the container,
// the old list and the geometry objects: slot 18 / 20 (list start / next: write the 4-byte local A), 115 (flag tests), 170, 113 (string constructors: fill 120 bytes), 191, 62 (final call).
// Slots 20 / 170 / 113 / 62 are naked mocks that sometimes return their ENTRY EAX unchanged (a stack address is normalised to a marker), so the preloaded EAX of every call is proven.
// The original's SEH frame is not reproduced by the reimplementation (see the header of src/items/ZItemContainer_vf083.cpp).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemContainer_vf083.cpp"

namespace {
uint32_t norm(uint32_t v) {                                        // a pointer into the current stack (A / buf2 differ between the two runs) -> marker
    int probe = 0;
    const uint32_t d = v - (uint32_t)(uintptr_t)&probe;
    return (d + 0x4000u < 0x8000u) ? 0xBEEF0000u : v;
}
uint32_t __fastcall MS18(void* self, void*, uint32_t* a) { lab::rec(18, self); *a = lab::ret32(); return lab::ret32(); }
uint32_t __cdecl H20(void* ecxv, uint32_t eaxIn, uint32_t* a) {
    lab::rec(20, ecxv);
    const uint32_t r = lab::ret32();
    *a = (r & 3) == 0 ? 0u : (r | 1);
    if (r & 4) return norm(eaxIn);                                 // returns without writing EAX (EAX = &A)
    return lab::ret32();
}
__declspec(naked) void M20() {                                     // __thiscall(ecx, A), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H170(void* ecxv, uint32_t eaxIn, uint32_t v) {
    lab::rec(170, ecxv, v);
    const uint32_t r = lab::ret32();
    if (r & 1) return norm(eaxIn);
    return lab::ret32();
}
__declspec(naked) void M170() {                                    // __thiscall(ecx, v), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H170
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H113(void* ecxv, uint32_t eaxIn, uint32_t* buf, uint32_t a2) {
    lab::rec(113, ecxv, a2);
    for (int i = 0; i < 30; ++i) buf[i] = lab::ret32();            // the string constructor may write the whole room (120 bytes)
    const uint32_t r = lab::ret32();
    if (r & 1) return norm(eaxIn);
    return lab::ret32();
}
__declspec(naked) void M113() {                                    // __thiscall(ecx, buf, 1), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H113
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H62(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(62, ecxv, a1, a2);
    const uint32_t r = lab::ret32();
    if (r & 1) return norm(eaxIn);
    return lab::ret32();
}
__declspec(naked) void M62() {                                     // __thiscall(ecx, 0x10, 0), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H62
        add  esp, 16
        ret  8
    }
}
alignas(16) uint8_t g_alloc[0x40];
uint32_t __cdecl M4DFA10(uint32_t n) { lab::rec(0x4DFA10, nullptr, n); return (lab::ret32() % 5 == 0) ? 0u : (uint32_t)(uintptr_t)g_alloc; }
uint32_t __fastcall M5B28D0(void* self, void*) { lab::rec(0x5B28D0, nullptr, *(const uint32_t*)self, *((const uint32_t*)self + 7)); return lab::ret32(); }
} // namespace

LAB_TEST(0x00478E90, 446, ZItemContainer_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00478E90;
    lab::CallMocks cm;
    cm.mock(0x004736E0, (void*)&lab::MockU32<0x004736E0>::fn);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, void*>::fn);
    cm.mock(0x005B3060, (void*)&lab::MockU32<0x005B3060>::fn);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x00478EAF, 0x00478EBC, 0x00478EDD, 0x00478F34, 0x00478F80, 0x00478FFE, 0x0047901D, 0x0047902D, 0x00479044});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], oldb[0x40], obj[3][0x40];
    lab::SysIf sys;
    lab::MockVT vtU;
    vtU.set(18, (void*)&MS18);
    vtU.set(20, (void*)&M20);
    vtU.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtU.set(170, (void*)&M170);
    vtU.set(113, (void*)&M113);
    vtU.set(191, (void*)&lab::MockU32<191, uint32_t>::fn);
    vtU.set(62, (void*)&M62);
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(oldb, sizeof oldb); sc.add(g_alloc, sizeof g_alloc);
    for (int k = 0; k < 3; ++k) sc.add(obj[k], sizeof obj[k]);
    sys.declare(sc);
    lab::g_retPtrs = {obj[0], obj[1], obj[2], nullptr, obj[0], obj[1]};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, oldb, sizeof oldb);
        lab::fill(c.rng, g_alloc, sizeof g_alloc);
        for (int k = 0; k < 3; ++k) { lab::fill(c.rng, obj[k], sizeof obj[k]); lab::putp(obj[k], 0, vtU.slot); }
        sys.fill(c.rng);
        lab::putp(self, 0, vtU.slot);
        lab::putp(oldb, 0, vtU.slot);
        lab::putp(self, 0x88, c.rng.below(4) == 0 ? nullptr : (void*)oldb);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemContainer_vf083(self, nullptr); });
    }
}
