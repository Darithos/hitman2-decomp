// Differential test: ZItemTemplate_vf170 (0x00472CF0) against the original code (RET 4; EAX = the object vf159 returned, or 0).
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): only +0x98 (engine block, ECX of 0x00422C00 / 0x00424310) is used.
// Mocks:
//  * this vtable slot 171 (0x2AC, no stack arg): NAKED, logs its entry EAX (= this' vtable pointer in the original) and sometimes returns it unchanged.
//  * 0x00422C00 (__thiscall-style, 2 args, RET 8): always the record block `rec` (the original dereferences +0x23 unchecked). 0x00424310 (1 arg), 0x005BBFA0 (2 args, ECX = obj+8): scripted.
//  * loader slot 159 (0x27C, FIVE stack args, RET 20): NAKED, logs its entry EAX (= the name pointer) and the args; returns null, the object `obj`, or its entry EAX unchanged when that is the
//    `str` object (this+4 -> str, which carries a vtable too; the original dereferences the result unchecked, the default string 0x00684A94 would crash both).
//  * obj / str vtables: slots 176 (0x2C0, 1 arg), 82 (0x148), 67 (0x10C, 4 args), 83 (0x14C).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemTemplate_vf170.cpp"

namespace {
void* s_rec = nullptr;
void* s_obj = nullptr;
void* s_str = nullptr;

uint32_t __cdecl H171(void* self, uint32_t eaxIn) {
    lab::rec(171, self, eaxIn);
    return (lab::ret32() % 3 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void M171() {             // __thiscall, no stack args, plain RET; EAX passes through
    __asm {
        push eax
        push ecx
        call H171
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M422C00(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x00422C00, self, a, b);
    return (uint32_t)(uintptr_t)s_rec;
}
uint32_t __cdecl H159(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    lab::rec(159, self, eaxIn, a1, a2, a3, a4, a5);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return 0u;
        case 1: return (eaxIn == (uint32_t)(uintptr_t)s_str) ? eaxIn : (uint32_t)(uintptr_t)s_obj;
        default: return (uint32_t)(uintptr_t)s_obj;
    }
}
__declspec(naked) void M159() {             // __thiscall, five stack args, RET 20; EAX passes through
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        call H159
        add  esp, 28
        ret  20
    }
}
}

LAB_TEST(0x00472CF0, 185, ZItemTemplate_vf170) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00472CF0;
    lab::CallMocks cm;
    cm.mock(0x00422C00, (void*)&M422C00);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x00472D0B, 0x00472D4C, 0x00472D6E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t loader[0x40];
    alignas(16) uint8_t rec[0x80];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t str[0x40];
    lab::MockVT svt, lvt, ovt;
    svt.set(171, (void*)&M171);
    lvt.set(159, (void*)&M159);
    ovt.set(176, (void*)&lab::MockU32<176, uint32_t>::fn);
    ovt.set(82, (void*)&lab::MockU32<82>::fn);
    ovt.set(67, (void*)&lab::MockU32<67, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    ovt.set(83, (void*)&lab::MockU32<83>::fn);
    s_rec = rec; s_obj = obj; s_str = str;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(loader, sizeof loader);
    sc.add(rec, sizeof rec);
    sc.add(obj, sizeof obj);
    sc.add(str, sizeof str);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, loader, sizeof loader);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, str, sizeof str);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(loader, 0, lvt.slot);
        lab::putp(obj, 0, ovt.slot);
        lab::putp(str, 0, ovt.slot);
        lab::putp(self, 4, c.rng.below(3) == 0 ? nullptr : (const void*)str);          // 0 -> the default string address
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { return original(self, loader); }, [&] { return h2::impl::ZItemTemplate_vf170(self, nullptr, loader); });
    }
}
