// Differential test: ZBloodSplatters_vf082 (0x0044D800) against the original code. Lab v2 + global fixture g_pSysInterface (0x006A8C64, sysif.h).
//   * 0x00422270 (`lea eax,[ecx+0x1C4B]`, RET 0): mock that returns one of TWO mock objects (different vtables) and sometimes REPOINTS [sys+0x98] to a second engine block, so the
//     global re-read before the 0x00424310 call shows up in the logged ECX;
//   * 0x00424310 (__thiscall RET 4): NAKED pass-through logging ECX and the argument, returns its ENTRY EAX (= the object pointer) half of the time;
//   * the object's vtable slot 24 (+0x60): NAKED pass-through, __thiscall with THREE stack args (&0x685B14, id, 4: the `push 4` made before 0x00424310 stays on the stack), RET 12,
//     returns its entry EAX (= id) half of the time;
//   * the tail jump (site 0x0044D83D) to 0x0044C180 (RET 0, ECX = this) is a naked pass-through returning its entry EAX (= the slot-24 result) half of the time.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBloodSplatters_vf082.cpp"

namespace {
uint8_t* g_objs[2];
void* g_vt[2];
uint8_t* g_sysBlk = nullptr;
uint8_t* g_engine2 = nullptr;
uint32_t __fastcall M422270(void* self, void*) {
    lab::rec(0x00422270u, self);
    const uint32_t r = lab::ret32();
    if ((r & 6) == 6 && g_sysBlk) lab::putp(g_sysBlk, 0x98, g_engine2);                // the engine pointer changes under the function's feet
    return (uint32_t)(uintptr_t)g_objs[(r >> 4) & 1];
}
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t a0) {
    lab::rec(0x00424310u, self, a0);
    const uint32_t r = lab::ret32();
    if ((r & 0x18) == 0x18) { lab::putp(g_objs[0], 0, g_vt[1]); lab::putp(g_objs[1], 0, g_vt[0]); }      // the objects swap vtables during the call (the original cached the old pointer)
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M424310() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H24(unsigned tag, void* self, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2) {
    lab::rec(tag, self, a0, a1, a2);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock24A() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        push 24
        call H24
        add  esp, 24
        ret  12
    }
}
__declspec(naked) void Mock24B() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        push 124
        call H24
        add  esp, 24
        ret  12
    }
}
uint32_t __cdecl H0(void* self, uint32_t eaxIn) {
    lab::rec(0x0044C180u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M44C180() {
    __asm {
        push eax
        push ecx
        call H0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0044D800, 66, ZBloodSplatters_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044D800;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x0044C180, (void*)&M44C180);
    cm.sites({0x0044D810, 0x0044D828, 0x0044D83D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(24, (void*)&Mock24A);
    vtB.set(24, (void*)&Mock24B);
    g_vt[0] = vtA.slot;
    g_vt[1] = vtB.slot;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t engine2[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_objs[0] = objA;
    g_objs[1] = objB;
    g_sysBlk = sys.blk;
    g_engine2 = engine2;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(objA, 0, vtA.slot);
        lab::putp(objB, 0, vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBloodSplatters_vf082(self, nullptr); });
    }
    g_sysBlk = nullptr;
}
