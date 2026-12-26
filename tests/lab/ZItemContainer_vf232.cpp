// Differential test: ZItemContainer_vf232 (0x00479B20) against the original code. Everything the function calls is mocked:
//  * 0x005B2020 (__fastcall(ECX = name string, EDX = pattern address), plain RET, call site 0x00479B38): logs both registers, result 0 / non-zero (the zero exit returns EAX = 0);
//  * 0x00422270 (GetSceneCom, __thiscall no args, site 0x00479B50): returns a scene-com block with a vtable; its slot 34 (2 stack args: the pattern global's ADDRESS and the out pointer) writes the dword
//    `out` = 0 / non-zero / nothing. In the original `out` is the test's own argument slot on the stack (cleared by the function first), in the reimplementation a local: the mock writes exactly one dword
//    and logs the value `out` has on entry (must be 0);
//  * 0x00424330 (GeomRefToPtr, site 0x00479B8C): returns one of two geometry blocks (never null: the original uses it unchecked); slot 70 of the geometry (3 args) is a NAKED pass-through that logs ECX,
//    entry EAX (= the handle h) and the 3 stack args and returns its entry EAX unchanged half of the time;
//  * 0x004206E0 (__thiscall RET 16, 4 args, site 0x00479BAF): logs ECX and all four args, random result (EBX in the original, the first arg of vf70);
//  * g_pSysMem (0x006A8C58): slot 7, slot 41 (writes the word before a1), the function pointer at +8 (naked pass-through, EAX = its address) and the range [+0xC,+0x10) around a1;
//  * g_pSysInterface (sysif.h): the sub-object at +0x170C has a vtable whose slot 31 (2 stack args, RET 8) is a NAKED pass-through logging ECX, entry EAX (= the g_pSysInterface pointer) and both args.
//  EAX compared in full: 0 on the mismatch exit, the vf70 / vf31 result (or the preloaded EAX when the mock leaves it) otherwise.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItemContainer_vf232.cpp"

namespace {
alignas(16) uint8_t selfBlk[0x40], aArea[0x60], sceneBlk[0x20], geoms[2][0x20], subObj[0x20], gobj[0x40];
uint8_t* const g_a1 = aArea + 0x10;

uint32_t __cdecl H70(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(70u, self, eaxIn, a1, a2, a3);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock70() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H70
        add  esp, 20
        ret  12
    }
}
uint32_t __cdecl H31(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(31u, self, eaxIn, a1, a2);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock31() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H31
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl HFp(void* ecxIn, uint32_t eaxIn) {
    lab::rec(0xF0F0u, ecxIn, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MockFp() {
    __asm {
        push eax
        push ecx
        call HFp
        add  esp, 8
        ret
    }
}
uint32_t __fastcall M34(void* self, void*, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name, *out);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: *out = lab::ret32() | 1u; break;
        case 1: *out = 0u; break;
        default: break;                                                          // callee leaves the slot alone (it is 0)
    }
    return lab::ret32();
}
uint32_t __fastcall M41(void* self, void*, uint32_t p) {
    lab::rec(41, self, p);
    const uint32_t r = lab::ret32();
    lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), static_cast<size_t>(-4), (r & 3) == 0 ? 0u : lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M422270(void* ecx, void*) {
    lab::rec(0x00422270, ecx);
    lab::ret32();
    return lab::u32Of(sceneBlk);
}
uint32_t __fastcall M424330(void* ecx, void*, uint32_t ref) {
    lab::rec(0x00424330, ecx, ref);
    const uint32_t r = lab::ret32();
    return lab::u32Of(geoms[r & 1]);
}
uint32_t __fastcall M5B2020(void* ecx, uint32_t edx) {
    lab::rec(0x005B2020, ecx, edx);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x00479B20, 264, ZItemContainer_vf232) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00479B20;
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00479B38, 0x00479B50, 0x00479B8C, 0x00479BAF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT sceneVt, geomVt, subVt, gVt;
    sceneVt.set(34, (void*)&M34);
    geomVt.set(70, (void*)&Mock70);
    subVt.set(31, (void*)&Mock31);
    gVt.set(7, (void*)&lab::MockZ<7, uint32_t>::fn);
    gVt.set(41, (void*)&M41);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(aArea, sizeof aArea);
    sc.add(sceneBlk, sizeof sceneBlk);
    for (auto& b : geoms) sc.add(b, sizeof b);
    sc.add(subObj, sizeof subObj);
    sc.globalPtr(0x006A8C58, gobj, sizeof gobj);
    sys.declare(sc);
    for (int i = 0; i < 10000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, aArea, sizeof aArea);
        lab::fill(c.rng, sceneBlk, sizeof sceneBlk);
        for (auto& b : geoms) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, subObj, sizeof subObj);
        lab::fill(c.rng, gobj, sizeof gobj);
        sys.fill(c.rng);
        lab::putp(sceneBlk, 0, sceneVt.slot);
        for (auto& b : geoms) lab::putp(b, 0, geomVt.slot);
        lab::putp(subObj, 0, subVt.slot);
        lab::putp(sys.blk, 0x170C, subObj);
        lab::putp(gobj, 0, gVt.slot);
        if (c.rng.u32() % 3 == 0) lab::put32(g_a1, 4, 0u);                          // no name: the "<NONAME>" default string
        if (c.rng.u32() % 3 == 0) lab::put32(aArea, 0x10 - 4, 0u);                  // the word before a1 is zero: the vf41 path
        lab::putp(gobj, 8, (c.rng.u32() % 4 == 0) ? nullptr : (void*)&MockFp);
        const uint32_t cs = c.rng.u32() % 5, ce = c.rng.u32() % 5;
        lab::put32(gobj, 0xC, lab::u32Of(g_a1) + cs - 2u);
        lab::put32(gobj, 0x10, lab::u32Of(g_a1) + ce - 2u);
        if (c.rng.u32() % 8 == 0) lab::put32(gobj, 0xC, 0u);
        if (c.rng.u32() % 8 == 0) lab::put32(gobj, 0x10, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(selfBlk, g_a1); }, [&] { return h2::impl::ZItemContainer_vf232(selfBlk, nullptr, g_a1); });
    }
}
