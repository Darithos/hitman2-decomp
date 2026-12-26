// Differential test: ZWINDOWS_vf085 (0x004BD3B0) + g_pSysInterface (SysIf fixture). Mocks:
//   this's slots 179 / 175 / 189 (scripted full EAX) and 176 (logs the 4 arguments: the two slot values filled by 0x4BE970 by value);
//   0x424330 (__thiscall on [g]+0x98, 1 arg: logs ECX and the reference, returns 0 or one of three window objects: equalities A == B == D etc. happen often),
//   0x424310 (logs, scripted value), 0x4BE970 (writes its argument into *ECX like the real one, logs the value only: ECX is a stack slot);
//   the window objects' slots 9 / 115 / 182 / 183 / 184 / 185: NAKED mocks that log their ENTRY EAX, this and the argument and return either the entry EAX
//   unchanged or a scripted value (so every EAX the original hands to a callee that may not write EAX is checked, and a pass-through result reaches the
//   compared return value). E's second slot-9 call always returns a window object (the original dereferences it).
// Inputs: this.b[0x5F3] (enable) / this.b[0x5F0] zero or not, [g]+0x80D bit 7 (bl), random references.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf085.cpp"

namespace w085 {
uint8_t* g_pool[3] = {};
int g_n9 = 0;
uint32_t Pick(uint32_t r, bool allowNull) {
    if (allowNull && (r % 4) == 0) return 0u;
    return (uint32_t)(uintptr_t)g_pool[(r >> 2) % 3];
}
uint32_t __stdcall L0(uint32_t slot, uint32_t eax, void* self) {
    lab::rec(slot, self, eax);
    const uint32_t r = lab::ret32();
    if (slot == 9) {
        if (g_n9++ == 0) return (r % 3 == 0) ? 0u : ((r & 4) ? eax : (lab::ret32() | 1u));
        return Pick(lab::ret32(), false);
    }
    return (r & 1) ? eax : lab::ret32();
}
uint32_t __stdcall L1(uint32_t slot, uint32_t eax, void* self, uint32_t a) {
    lab::rec(slot, self, eax, a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eax : lab::ret32();
}
__declspec(naked) void M9()   { __asm { push ecx
                                        push eax
                                        push 9
                                        call L0
                                        ret } }
__declspec(naked) void M182() { __asm { push ecx
                                        push eax
                                        push 182
                                        call L0
                                        ret } }
__declspec(naked) void M185() { __asm { push ecx
                                        push eax
                                        push 185
                                        call L0
                                        ret } }
__declspec(naked) void M115() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        push 115
                                        call L1
                                        ret 4 } }
__declspec(naked) void M183() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        push 183
                                        call L1
                                        ret 4 } }
__declspec(naked) void M184() { __asm { push dword ptr [esp + 4]
                                        push ecx
                                        push eax
                                        push 184
                                        call L1
                                        ret 4 } }
uint32_t __fastcall MLookup(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    return Pick(lab::ret32(), true);
}
uint32_t __fastcall MSlot(uint32_t* slot, void*, uint32_t v) {
    lab::rec(0x004BE970, nullptr, v);
    *slot = v;
    return lab::ret32();
}
} // namespace w085

LAB_TEST(0x004BD3B0, 692, ZWINDOWS_vf085) {
    using namespace w085;
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BD3B0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&MLookup);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004BE970, (void*)&MSlot);
    cm.sites({0x004BD3EC, 0x004BD409, 0x004BD420, 0x004BD42C, 0x004BD466, 0x004BD4E6, 0x004BD5C0, 0x004BD5D1, 0x004BD5DD, 0x004BD5FC, 0x004BD614});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::SysIf sys;
    alignas(16) static uint8_t self[0x600], pool[3][0x20];
    for (int k = 0; k < 3; ++k) g_pool[k] = pool[k];
    lab::MockVT vSelf, vO;
    vSelf.set(179, (void*)&lab::MockU32<179>::fn);
    vSelf.set(175, (void*)&lab::MockU32<175>::fn);
    vSelf.set(189, (void*)&lab::MockU32<189>::fn);
    vSelf.set(176, (void*)&lab::MockU32<176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vO.set(9, (void*)&M9);
    vO.set(115, (void*)&M115);
    vO.set(182, (void*)&M182);
    vO.set(183, (void*)&M183);
    vO.set(184, (void*)&M184);
    vO.set(185, (void*)&M185);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& p : pool) sc.add(p, sizeof p);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& p : pool) lab::fill(c.rng, p, sizeof p);
        sys.fill(c.rng);
        lab::putp(self, 0, vSelf.slot);
        for (auto& p : pool) lab::putp(p, 0, vO.slot);
        const uint32_t sel = c.rng.u32();
        if ((sel & 7) == 0) self[0x5F3] = 0;
        if (sel & 8) self[0x5F0] = 0;
        sys.blk[0x80D] = (uint8_t)((sys.blk[0x80D] & 0x7F) | ((sel & 0x10) ? 0x80 : 0));
        lab::Both(c, sc, c.rng.u32(), [&] { g_n9 = 0; return original(self); }, [&] { g_n9 = 0; return h2::impl::ZWINDOWS_vf085(self, nullptr); });
    }
}
