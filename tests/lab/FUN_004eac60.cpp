// Differential test: FUN_004eac60 (0x004EAC60) against the original code. __thiscall, one stack argument (the stream), RET 4.
// Direct callees mocked (callmock.h): 0x004EADE0 (__thiscall, no args), 0x004C4D60 (__thiscall, 1 arg), 0x00422270 (__thiscall, no args: returns the test object `obj`),
// 0x00424330 (__thiscall thunk, 1 arg: logs ECX and the id), 0x0042BDE0 / 0x0042BEA0 / 0x0042BEE0 (__thiscall on the stream, 1 pointer: write a scripted dword through it).
// Virtual: obj slot 34 (+0x88, 2 args: name pointer, &id; logs the name and the id's value BY VALUE since its address differs between the runs, and fills the id half of the
// time); stream slot 6 (+0x18, 2 args dst, n: naked mock that logs ECX, dst, n, writes a dword through dst and half of the time returns its entry EAX: callee-EAX rule).
// Global g_pSysInterface: lab::SysIf. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004eac60.cpp"

namespace {
uint8_t* FUN_004eac60_obj;
void* __fastcall FUN_004eac60_M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return FUN_004eac60_obj;
}
uint32_t __fastcall FUN_004eac60_M34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name, *out);
    if (lab::ret32() & 1) *out = lab::ret32();
    return lab::ret32();
}
template <uint32_t A>
uint32_t __fastcall FUN_004eac60_MS(void* self, void*, void* dst) {
    lab::rec(A, self, dst);
    lab::put32(dst, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl FUN_004eac60_H6(void* ecxv, uint32_t eaxIn, void* dst, uint32_t n) {
    lab::rec(6, ecxv, dst, n);
    lab::put32(dst, 0, lab::ret32());
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void FUN_004eac60_M6() {      // __thiscall(dst, n), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call FUN_004eac60_H6
        add  esp, 16
        ret  8
    }
}
}

LAB_TEST(0x004EAC60, 371, FUN_004eac60) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EAC60;
    lab::CallMocks cm;
    cm.mock(0x004EADE0, (void*)&lab::MockU32<0x004EADE0>::fn);
    cm.mock(0x004C4D60, (void*)&lab::MockU32<0x004C4D60, uint32_t>::fn);
    cm.mock(0x00422270, (void*)&FUN_004eac60_M422270);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&FUN_004eac60_MS<0x0042BDE0>);
    cm.mock(0x0042BEA0, (void*)&FUN_004eac60_MS<0x0042BEA0>);
    cm.mock(0x0042BEE0, (void*)&FUN_004eac60_MS<0x0042BEE0>);
    cm.sites({0x004EAC64, 0x004EAC70, 0x004EAC80, 0x004EACB1, 0x004EACC5, 0x004EACF3, 0x004EAD01, 0x004EAD0F, 0x004EAD1D, 0x004EAD2B, 0x004EAD79, 0x004EAD87});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180], stream[0x20], obj[0x20];
    FUN_004eac60_obj = obj;
    lab::MockVT svt, ovt;
    svt.set(6, (void*)&FUN_004eac60_M6);
    ovt.set(34, (void*)&FUN_004eac60_M34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(stream, 0, svt.slot);
        lab::putp(obj, 0, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004eac60(self, nullptr, stream); });
    }
}
