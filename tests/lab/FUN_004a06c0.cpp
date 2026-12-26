// Differential test: FUN_004a06c0 (0x004A06C0, __thiscall, one stack argument, RET 4) against the original code. Global g_pSysInterface = lab::SysIf fixture.
// Mocked: 0x00424330 (__thiscall(engine = [sys+0x98], id), RET 4, site 004A06DA) returns the fake object (2 of 3) or null; slot 18 of the list object (one stack arg = the 12-byte iterator
// local: logs only `this`, writes the iterator with random dwords); slot 20 (NAKED pass-through, one stack arg = &it: writes it[0] = 0 one time in four to end the loop, and returns
// 0, a random element or its ENTRY EAX (= &it); it logs entry EAX - &it, so a missing preload fails); 0x004A0540 (__thiscall, two stack args, RET 8, site 004A0714) logs this and both
// arguments, an argument equal to a returned entry EAX (a stack address, different between the two runs) is logged as a marker. The object's list pointer (obj+0x18) is null in some cases.
// EAX (null / obj / last slot-20 result) compared in full; a result equal to the returned entry EAX (= &it, a stack address that differs between the two runs) is compared as a marker.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004a06c0.cpp"

namespace {
alignas(16) uint8_t t_obj[0x40];
alignas(16) uint8_t t_list[0x40];
bool t_null = false;
uint32_t t_lastEntry = 0;
void* __fastcall T_Lookup(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    (void)lab::ret32();
    return t_null ? nullptr : static_cast<void*>(t_obj);
}
uint32_t __fastcall T_M18(void* self, void*, uint32_t it) {
    lab::rec(18, self);
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(it));
    lab::put32(p, 0, lab::ret32());
    lab::put32(p, 4, lab::ret32());
    lab::put32(p, 8, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl T_H20(uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(20, self, eaxIn - a1);
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(a1));
    const uint32_t r = lab::ret32();
    lab::put32(p, 0, (r % 4 == 0) ? 0u : (lab::ret32() | 1u));
    const uint32_t x = lab::ret32() % 5;
    if (x == 0) { t_lastEntry = eaxIn; return eaxIn; }
    if (x == 1) return 0u;
    return lab::ret32();
}
__declspec(naked) void T_M20() { __asm { push dword ptr [esp + 4]
                                         push ecx
                                         push eax
                                         call T_H20
                                         add  esp, 12
                                         ret  4 } }
uint32_t norm(uint32_t v) { return (t_lastEntry != 0 && v == t_lastEntry) ? 0xE0E0E0E0u : v; }
uint32_t __fastcall T_M0540(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x004A0540, self, norm(a), norm(b));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A06C0, 119, FUN_004a06c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004A06C0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&T_Lookup);
    cm.mock(0x004A0540, (void*)&T_M0540);
    cm.sites({0x004A06DA, 0x004A0714});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(18, (void*)&T_M18);
    vt.set(20, (void*)&T_M20);
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(t_obj, sizeof t_obj);
    sc.add(t_list, sizeof t_list);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, t_obj, sizeof t_obj);
        lab::fill(c.rng, t_list, sizeof t_list);
        sys.fill(c.rng);
        lab::putp(t_list, 0, vt.slot);
        lab::putp(t_obj, 0x18, c.rng.below(6) == 0 ? nullptr : static_cast<void*>(t_list));
        t_null = (i % 5) == 0;
        t_lastEntry = 0;
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { t_lastEntry = 0; const uint32_t r = original(self, arg); return (t_lastEntry != 0 && r == t_lastEntry) ? 0xE0E0E0E0u : r; },
                  [&] { t_lastEntry = 0; const uint32_t r = h2::impl::FUN_004a06c0(self, nullptr, arg); return (t_lastEntry != 0 && r == t_lastEntry) ? 0xE0E0E0E0u : r; });
    }
}
