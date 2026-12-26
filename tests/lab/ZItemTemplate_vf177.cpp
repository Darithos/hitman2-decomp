// Differential test: ZItemTemplate_vf177 (0x00472F40) against the original code (RET 4; EAX = the first vf34's EAX when the list is null, else 0).
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): only +0x98 (engine block, ECX of 0x00424330) is used.
// Mocks (all NAKED pass-throughs where the original's EAX at the call matters; each logs its entry EAX and sometimes returns it unchanged):
//  * arg object slot 34 (0x88, 2 stack args: name, &A; RET 8): writes the out dword A (sometimes = the key the items carry); EAX at the call = the object's vtable pointer.
//  * list slots 18 (0x48, &it), 17 (0x44, &it) and 21 (0x54, &it, RET 4): the iterator `it` is written completely (it[1] is read back by the original and passed to vf20); vf21 returns an item, null
//    (always after 6 calls) or its entry EAX (the list's vtable pointer).
//  * 0x00424330 (__thiscall, 1 arg): a pointer from {null, g0, g1}; g has a vtable (slot 58 = 0xE8, 1 stack arg, NAKED, EAX at the call = g) and +8 -> a flags block (+0x3C random).
//  * vf58's object slot 20 (0x50, 3 stack args: 0x20, it[1], word); 0x005BBFA0 (__thiscall, 2 args, RET 8, ECX = g+8).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemTemplate_vf177.cpp"

namespace {
uint32_t s_key = 0;
int s_calls = 0;
void* s_items[3] = {};
void* s_dobj = nullptr;

uint32_t __cdecl H34(void* self, uint32_t eaxIn, const void* name, volatile uint32_t* out) {
    lab::rec(34, self, eaxIn, name);
    const uint32_t r = lab::ret32();
    *out = (r & 1) ? s_key : lab::ret32();
    return (r & 2) ? eaxIn : lab::ret32();
}
__declspec(naked) void M34() {              // __thiscall, two stack args, RET 8; EAX passes through
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H34
        add  esp, 16
        ret  8
    }
}
uint32_t __fastcall M18(void* self, void*, volatile uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M17(void* self, void*, volatile uint32_t* it) {
    lab::rec(17, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H21(void* self, uint32_t eaxIn, volatile uint32_t* it) {
    lab::rec(21, self, eaxIn);
    ++s_calls;
    const uint32_t r = lab::ret32();
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    if (s_calls > 6) return 0u;
    switch (r % 5) {
        case 0: return eaxIn;
        case 1: return 0u;
        default: return (uint32_t)(uintptr_t)s_items[(r >> 4) % 3];
    }
}
__declspec(naked) void M21() {              // __thiscall, one stack arg (&it), RET 4; EAX passes through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H21
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H58(void* self, uint32_t eaxIn, const void* name) {
    lab::rec(58, self, eaxIn, name);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn;                                  // = g: a valid object (the original dereferences the result unchecked)
        case 1: return 0u;
        default: return (uint32_t)(uintptr_t)s_dobj;
    }
}
__declspec(naked) void M58() {              // __thiscall, one stack arg, RET 4; EAX passes through
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H58
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x00472F40, 238, ZItemTemplate_vf177) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00472F40;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x00472FA7, 0x00472FE5, 0x0047300A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t arg[0x40];
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t item0[0x20], item1[0x20], item2[0x20];
    alignas(16) uint8_t g0[0x40], g1[0x40], flg0[0x80], flg1[0x80], dobj[0x40];
    lab::MockVT avt, lvt, gvt, dvt;
    avt.set(34, (void*)&M34);
    lvt.set(18, (void*)&M18);
    lvt.set(17, (void*)&M17);
    lvt.set(21, (void*)&M21);
    gvt.set(58, (void*)&M58);
    gvt.set(20, (void*)&lab::MockU32<20, uint32_t, uint32_t, uint32_t>::fn);        // vf58 may hand back g itself (EAX pass-through)
    dvt.set(20, (void*)&lab::MockU32<20, uint32_t, uint32_t, uint32_t>::fn);
    s_items[0] = item0; s_items[1] = item1; s_items[2] = item2;
    s_dobj = dobj;
    lab::g_retPtrs = {nullptr, g0, g1, g0, g1};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    sc.add(list, sizeof list);
    sc.add(item0, sizeof item0); sc.add(item1, sizeof item1); sc.add(item2, sizeof item2);
    sc.add(g0, sizeof g0); sc.add(g1, sizeof g1); sc.add(flg0, sizeof flg0); sc.add(flg1, sizeof flg1); sc.add(dobj, sizeof dobj);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, list, sizeof list);
        uint8_t* items[3] = {item0, item1, item2};
        for (uint8_t* it : items) lab::fill(c.rng, it, 0x20);
        lab::fill(c.rng, g0, sizeof g0); lab::fill(c.rng, g1, sizeof g1);
        lab::fill(c.rng, flg0, sizeof flg0); lab::fill(c.rng, flg1, sizeof flg1);
        lab::fill(c.rng, dobj, sizeof dobj);
        sys.fill(c.rng);
        lab::putp(arg, 0, avt.slot);
        lab::putp(list, 0, lvt.slot);
        lab::putp(g0, 0, gvt.slot); lab::putp(g1, 0, gvt.slot);
        lab::putp(g0, 8, flg0); lab::putp(g1, 8, flg1);
        lab::putp(dobj, 0, dvt.slot);
        if (c.rng.below(6) == 0) lab::put32(self, 0x70, 0); else lab::putp(self, 0x70, list);
        s_key = c.rng.u32();
        for (uint8_t* it : items) if (c.rng.below(3) != 0) lab::put32(it, 0, s_key);
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed,
                  [&] { s_calls = 0; return original(self, arg); },
                  [&] { s_calls = 0; return h2::impl::ZItemTemplate_vf177(self, nullptr, arg); });
    }
}
