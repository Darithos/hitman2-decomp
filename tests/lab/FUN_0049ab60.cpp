// Differential test: FUN_0049ab60 (0x0049AB60) against the original code. __thiscall, plain RET, no stack argument. No direct callee: three virtual calls, all NAKED mocks with the RET n of their
// pushes (stack balance: the function ends in a plain `ret`): g_pSysInterface slot 68 (1 argument = this+0x76), the member object's slot 0 (scalar deleting destructor, argument 1), and the
// console object's slot 5 (1 argument, the string 0x006891E8; its result is the function's EAX). Every mock may return its ENTRY EAX unchanged (the last one = the vtable pointer the
// original loaded with `mov eax,[ecx]`) or only AL replaced; the full EAX is compared. Fixture: g_pSysInterface = lab::SysIf block whose +0x1704 holds the console object (a block of this test);
// this+0x76 holds the member object or 0 (a quarter of the cases). The null-global path is NOT driven: the original then reads address 0x1704 (crash; page 0 cannot be mapped).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_0049ab60.cpp"

namespace {
uint32_t __cdecl F49AB60_H(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t arg) {
    lab::rec(id, ecxv, arg);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void F49AB60_MSys() { __asm { push dword ptr [esp + 4]
                                                push 68
                                                push eax
                                                push ecx
                                                call F49AB60_H
                                                add  esp, 16
                                                ret  4 } }
__declspec(naked) void F49AB60_MDtor() { __asm { push dword ptr [esp + 4]
                                                 push 0
                                                 push eax
                                                 push ecx
                                                 call F49AB60_H
                                                 add  esp, 16
                                                 ret  4 } }
__declspec(naked) void F49AB60_MCon() { __asm { push dword ptr [esp + 4]
                                                push 5
                                                push eax
                                                push ecx
                                                call F49AB60_H
                                                add  esp, 16
                                                ret  4 } }
} // namespace

LAB_TEST(0x0049AB60, 70, FUN_0049ab60) {
    typedef uint32_t(__fastcall * Fn)(void*);                      // `this` in ECX; nothing else
    const Fn original = (Fn)0x0049AB60;
    lab::MockVT vtMember, vtCon;
    vtMember.set(0, (void*)&F49AB60_MDtor);
    vtCon.set(5, (void*)&F49AB60_MCon);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t member[0x40];
    alignas(16) uint8_t con[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(member, sizeof member);
    sc.add(con, sizeof con);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, member, sizeof member);
        lab::fill(c.rng, con, sizeof con);
        sys.fill(c.rng);
        sys.vt.set(68, (void*)&F49AB60_MSys);
        lab::putp(con, 0, vtCon.slot);
        lab::putp(member, 0, vtMember.slot);
        lab::putp(sys.blk, 0x1704, con);
        lab::putp(self, 0x76, c.rng.below(4) ? (void*)member : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0049ab60(self, nullptr); });
    }
}
