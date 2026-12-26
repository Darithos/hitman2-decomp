// Differential test: FUN_00492980 (0x00492980, __thiscall (this, g, flag), RET 8; EAX: AL-partial over the first block's value, a virtual result, or 0x005BDA30's result).
// g_pSysInterface = the SysIf fixture. Direct callees mocked at every site: 0x00424300 (returns the per-case ref), 0x00424320 (null or the object `o`), 0x005BB160, 0x005BDB40
// (AL 0/1 with junk above; AL = 0 when [g+0x54] is null, as the real callee: the original reads [g+0x54] unchecked after it), 0x005BDED0 (a name value), _stricmp 0x00619070 (cdecl, 0 half of the time), 0x005BC210 (1 arg), 0x00490AC0 (thiscall mock logging ECX, 1 arg; null
// or one of the IK objects), 0x00492280, 0x005BA620, 0x005BDA30 (cdecl, 1 arg). Virtual mocks: the embedded collection this+0x11C (slot 18 writes *pos; slot 21 NAKED: logs
// whether its entry EAX is its pos argument, returns null or one of three elements whose dword 0 is the ref half of the time), the sequence list [[this+0x154]+0x18] (slot 18;
// slot 20 NAKED like 21, writes *pos = 0 a third of the time), the event [g+0x54] (slots 133 / 132 NAKED, no argument, log their entry EAX and return it or a random value;
// slot 70 NAKED, 3 args: logs the word, the dword behind the flag pointer and the third arg, writes the flag byte 0 / non-zero, returns its entry EAX or a random value), the IK
// objects (slot 9 NAKED: logs its entry EAX, returns it or the geom `gg`; slot 33 writes 36 + 12 scripted bytes into A and B; slot 211 logs the 12 dwords behind its two pointers;
// slots 172 / 48, 1 arg). Stack pointers (pos, A, B, &flag) are never logged as values. The flag's low byte is 0 or non-zero, its upper bytes random.
#include "lab.h"
#include "sysif.h"
#include "callmock.h"
#include "../../src/engine/FUN_00492980.cpp"

namespace {
uint32_t fud_ref = 0;
uint8_t* fud_o = nullptr;
uint8_t* fud_els[3] = {};
uint8_t* fud_iks[2] = {};
uint8_t* fud_gg = nullptr;

uint32_t __fastcall fud_M4243(void* ecx, void*, uint32_t a) { lab::rec(0x00424300, ecx, a); return fud_ref; }
uint32_t __fastcall fud_M4244(void* ecx, void*, uint32_t a) {
    lab::rec(0x00424320, ecx, a);
    return lab::ret32() % 3 == 0 ? 0u : (uint32_t)(uintptr_t)fud_o;
}
uint32_t __cdecl fud_M6190(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    return lab::ret32() % 2 == 0 ? 0u : (lab::ret32() | 1u);
}
uint32_t __fastcall fud_M490(void* ecx, void*, uint32_t a) {
    lab::rec(0x00490AC0, ecx, a);
    const uint32_t r = lab::ret32() % 4;
    return r == 0 ? 0u : (uint32_t)(uintptr_t)fud_iks[r & 1];
}
// 0x005BDB40 (HasEvent(type), AL): like the real callee, false when the geom has no event ([ecx+0x54] == 0, then AL = (type == 0x200002)), else a scripted AL; junk above AL
uint32_t __fastcall fud_M5BDB(void* ecx, void*, uint32_t a) {
    lab::rec(0x005BDB40, ecx, a);
    const uint32_t junk = lab::ret32() & 0xFFFFFF00u;
    if (lab::get32(ecx, 0x54) == 0) return junk | (a == 0x200002u ? 1u : 0u);
    return junk | (lab::ret32() & 1u);
}
uint32_t __cdecl fud_M5BDA(uint32_t a) { lab::rec(0x005BDA30, nullptr, a); return lab::ret32(); }
uint32_t __fastcall fud_M18(void* self, void*, uint32_t p) {
    lab::rec(18, self);
    *(uint32_t*)(uintptr_t)p = lab::ret32();
    return lab::ret32();
}
// coll->vf21(&pos): null or an element
uint32_t __cdecl fud_H21(uint32_t eaxIn, void* self, uint32_t p) {
    lab::rec(21, self, eaxIn == p ? 1u : 0u);
    const uint32_t r = lab::ret32() % 4;
    return r == 0 ? 0u : (uint32_t)(uintptr_t)fud_els[r - 1];
}
__declspec(naked) void fud_M21() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call fud_H21
        add  esp, 12
        ret  4
    }
}
// list->vf20(&pos): writes pos, returns a handle
uint32_t __cdecl fud_H20(uint32_t eaxIn, void* self, uint32_t p) {
    lab::rec(20, self, eaxIn == p ? 1u : 0u);
    *(uint32_t*)(uintptr_t)p = (lab::ret32() % 3 == 0) ? 0u : (lab::ret32() | 1u);
    return lab::ret32();
}
__declspec(naked) void fud_M20() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call fud_H20
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl fud_HPass(uint32_t slot, uint32_t eaxIn, void* self) {
    lab::rec(slot, self, eaxIn);
    return lab::ret32() % 2 == 0 ? eaxIn : lab::ret32();
}
__declspec(naked) void fud_M133() {
    __asm {
        push ecx
        push eax
        push 133
        call fud_HPass
        add  esp, 12
        ret
    }
}
__declspec(naked) void fud_M132() {
    __asm {
        push ecx
        push eax
        push 132
        call fud_HPass
        add  esp, 12
        ret
    }
}
uint32_t __cdecl fud_H70(uint32_t eaxIn, void* self, uint32_t msg, uint32_t pflag, uint32_t c) {
    lab::rec(70, self, msg, *(uint32_t*)(uintptr_t)pflag, c, eaxIn);
    *(uint8_t*)(uintptr_t)pflag = lab::ret32() % 3 == 0 ? 0 : (uint8_t)(1 + lab::ret32() % 255);
    return lab::ret32() % 2 == 0 ? eaxIn : lab::ret32();
}
__declspec(naked) void fud_M70() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call fud_H70
        add  esp, 20
        ret  12
    }
}
uint32_t __cdecl fud_H9(uint32_t eaxIn, void* self) {
    lab::rec(9, self, eaxIn);
    return lab::ret32() % 2 == 0 ? eaxIn : (uint32_t)(uintptr_t)fud_gg;
}
__declspec(naked) void fud_M9() {
    __asm {
        push ecx
        push eax
        call fud_H9
        add  esp, 8
        ret
    }
}
uint32_t __fastcall fud_M33(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(33, self);
    for (int k = 0; k < 9; ++k) ((uint32_t*)(uintptr_t)a)[k] = lab::ret32();
    for (int k = 0; k < 3; ++k) ((uint32_t*)(uintptr_t)b)[k] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall fud_M211(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(211, self);
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(((uint32_t*)(uintptr_t)a)[k]);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(((uint32_t*)(uintptr_t)b)[k]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00492980, 719, FUN_00492980) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00492980;
    alignas(16) uint8_t self[0x160];
    alignas(16) uint8_t geom[0x60];
    alignas(16) uint8_t ev[0x10];
    alignas(16) uint8_t ev0[0x30];
    alignas(16) uint8_t els[3][0x20];
    alignas(16) uint8_t info[0x20];
    alignas(16) uint8_t lst[0x10];
    alignas(16) uint8_t obj[0x60];
    alignas(16) uint8_t iks[2][0x10];
    alignas(16) uint8_t gg[0x10];
    fud_o = obj; fud_els[0] = els[0]; fud_els[1] = els[1]; fud_els[2] = els[2]; fud_iks[0] = iks[0]; fud_iks[1] = iks[1]; fud_gg = gg;
    lab::MockVT vtColl, vtList, vtEv, vtIk;
    vtColl.set(18, (void*)&fud_M18);
    vtColl.set(21, (void*)&fud_M21);
    vtList.set(18, (void*)&fud_M18);
    vtList.set(20, (void*)&fud_M20);
    vtEv.set(133, (void*)&fud_M133);
    vtEv.set(132, (void*)&fud_M132);
    vtEv.set(70, (void*)&fud_M70);
    vtIk.set(9, (void*)&fud_M9);
    vtIk.set(33, (void*)&fud_M33);
    vtIk.set(211, (void*)&fud_M211);
    vtIk.set(172, (void*)&lab::MockU32<172, uint32_t>::fn);
    vtIk.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00424300, (void*)&fud_M4243);
    cm.mock(0x00424320, (void*)&fud_M4244);
    cm.mock(0x005BB160, (void*)&lab::MockU32<0x005BB160>::fn);
    cm.mock(0x005BDB40, (void*)&fud_M5BDB);
    cm.mock(0x005BDED0, (void*)&lab::MockU32<0x005BDED0>::fn);
    cm.mock(0x00619070, (void*)&fud_M6190);
    cm.mock(0x005BC210, (void*)&lab::MockU32<0x005BC210, uint32_t>::fn);
    cm.mock(0x00490AC0, (void*)&fud_M490);
    cm.mock(0x00492280, (void*)&lab::MockU32<0x00492280>::fn);
    cm.mock(0x005BA620, (void*)&lab::MockU32<0x005BA620>::fn);
    cm.mock(0x005BDA30, (void*)&fud_M5BDA);
    cm.sites({0x004929B1, 0x00492A0D, 0x00492A18, 0x00492A30, 0x00492A49, 0x00492B1D, 0x00492B2E, 0x00492B36, 0x00492B3C, 0x00492B4B,
              0x00492B56, 0x00492B63, 0x00492BDE, 0x00492BF4, 0x00492C03, 0x00492C37, 0x00492C3D});
    if (!cm.ok()) { c.bad++; return; }
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sc.add(ev, sizeof ev);
    sc.add(ev0, sizeof ev0);
    sc.add(els, sizeof els);
    sc.add(info, sizeof info);
    sc.add(lst, sizeof lst);
    sc.add(obj, sizeof obj);
    sc.add(iks, sizeof iks);
    sc.add(gg, sizeof gg);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, ev, sizeof ev);
        lab::fill(c.rng, ev0, sizeof ev0);
        lab::fill(c.rng, els, sizeof els);
        lab::fill(c.rng, info, sizeof info);
        lab::fill(c.rng, lst, sizeof lst);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, iks, sizeof iks);
        lab::fill(c.rng, gg, sizeof gg);
        sys.fill(c.rng);
        fud_ref = c.rng.u32();
        lab::putp(self, 0x11C, vtColl.slot);
        lab::putp(self, 0x154, c.rng.below(5) == 0 ? nullptr : (void*)info);
        lab::putp(info, 0x18, c.rng.below(5) == 0 ? nullptr : (void*)lst);
        lab::putp(lst, 0, vtList.slot);
        if (c.rng.coin()) lab::put32(self, 0xAE, fud_ref);
        lab::putp(geom, 0x54, c.rng.below(5) == 0 ? nullptr : (void*)ev);
        lab::putp(ev, 0, vtEv.slot);
        lab::putp(ev, 0xC, ev0);
        if (c.rng.coin()) lab::put32(ev0, 0x23, 0x80000Du);
        for (auto& e : els) {
            if (c.rng.coin()) lab::put32(e, 0, fud_ref);
            if (c.rng.coin()) lab::put32(e, 4, 0u);
            if (c.rng.coin()) lab::put32(e, 0x10, 0u);
        }
        for (auto& k : iks) lab::putp(k, 0, vtIk.slot);
        lab::putp(gg, 0, vtIk.slot);
        uint32_t flag = c.rng.u32();
        if (c.rng.below(4) == 0) flag &= 0xFFFFFF00u;
        const uint32_t flagIn = flag;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, geom, flagIn); },
                  [&] { return h2::impl::FUN_00492980(self, nullptr, geom, flagIn); });
    }
}
