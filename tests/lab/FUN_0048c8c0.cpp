// Differential test: FUN_0048c8c0 (0x0048C8C0, __thiscall, two stack arguments (the first unread), RET 8). The reader object (second argument) is only a pointer passed to the
// mocked readers 0x005C1430 / 0x005C1330 / 0x005C1530 (MockZ: zero half of the time, so every `!= 0` byte, the [this+0x76] == 0 test and the field values vary).
// 0x004206E0 (RegisterZMsg, RET 16) is a naked pass-through mock (entry EAX unchanged / only AX written / a full random value). [[engine]+0xAD8] is a registry block whose
// slot 144 returns 0 or a pointer o inside an arena (dword [o-4] random or 0). g_pSysMem 0x006A8C58 = a block with slot 7 (0 / non-zero), slot 41 (scribbles [o-4]), the
// function pointer [g+8] (null or a naked pass-through mock) and the range [g+0xC, g+0x10) placed around o with boundary cases. GetSceneCom 0x00422270 returns a scene-com block
// whose slot 34 logs the out-parameter's value (0) and writes a scripted one. The owner [this+0x6E] has slots 48 and 113 (113 fills the 0x80-byte by-value result and saves its
// pointer); 0x005B28D0 logs ECX relative to that pointer and the first dwords there. 0x0040D7D0 is MockZ. Slot 19 of this's own vtable is a naked pass-through mock (entry EAX
// = the vtable pointer or 0 returned half of the time): its result is the function's EAX. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0048c8c0.cpp"

namespace {
uint8_t* f48c_o = nullptr;
uint8_t* f48c_scom = nullptr;
uint8_t* f48c_p113 = nullptr;

uint32_t __cdecl f48c_HReg(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, ecxv, a, b, c, d);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void f48c_MReg() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call f48c_HReg
        add  esp, 24
        ret  16
    }
}
void* __fastcall f48c_SceneCom(void* self, void*) {
    lab::rec(0x00422270, self);
    return f48c_scom;
}
uint32_t __fastcall f48c_B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr, (uint32_t)((uint8_t*)self - f48c_p113), lab::get32(self, 0), lab::get32(self, 4), lab::get32(self, 0x7C));
    return lab::ret32();
}
uint32_t __fastcall f48c_V144(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(144, self, a, b);
    return (lab::ret32() % 5 == 0) ? 0u : (uint32_t)(uintptr_t)f48c_o;
}
uint32_t __fastcall f48c_V41(void* self, void*, uint32_t a) {
    lab::rec(41, self, a);
    const uint32_t r = lab::ret32();
    lab::put32(f48c_o, (uint32_t)-4, (r & 1) ? lab::ret32() : 0u);
    return lab::ret32();
}
uint32_t __cdecl f48c_HFn(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(0xF0F0F0F0u, (const void*)(uintptr_t)ecx, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void f48c_MFn() {
    __asm {
        push eax
        push ecx
        call f48c_HFn
        add  esp, 8
        ret
    }
}
uint32_t __fastcall f48c_V34(void* self, void*, uint32_t name, uint32_t* p) {
    lab::rec(34, self, name, *p);
    if (lab::ret32() & 3) *p = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall f48c_V113(void* self, void*, uint8_t* p, uint32_t n) {
    lab::rec(113, self, n);
    f48c_p113 = p;
    for (int i = 0; i < 0x80; i += 4) lab::put32(p, i, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl f48c_H19(void* self, uint32_t eaxIn) {
    lab::rec(19, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void f48c_M19() {
    __asm {
        push eax
        push ecx
        call f48c_H19
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0048C8C0, 532, FUN_0048c8c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x0048C8C0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockZ<0x005C1430>::fn);
    cm.mock(0x005C1330, (void*)&lab::MockZ<0x005C1330>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x004206E0, (void*)&f48c_MReg);
    cm.mock(0x00422270, (void*)&f48c_SceneCom);
    cm.mock(0x0040D7D0, (void*)&lab::MockZ<0x0040D7D0>::fn);
    cm.mock(0x005B28D0, (void*)&f48c_B28D0);
    cm.sites({0x0048C8D3, 0x0048C8DD, 0x0048C8E7, 0x0048C8F1, 0x0048C8FB, 0x0048C908, 0x0048C916, 0x0048C924, 0x0048C936, 0x0048C948,
              0x0048C971, 0x0048CA05, 0x0048CA49, 0x0048CA6F, 0x0048CA98, 0x0048CAB9});
    if (!cm.ok()) c.fail("call mock setup failed");

    lab::MockVT vtSelf, vtReg, vtG, vtScom, vtOwner;
    vtSelf.set(19, (void*)&f48c_M19);
    vtReg.set(144, (void*)&f48c_V144);
    vtG.set(7, (void*)&lab::MockZ<7, uint32_t>::fn);
    vtG.set(41, (void*)&f48c_V41);
    vtScom.set(34, (void*)&f48c_V34);
    vtOwner.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtOwner.set(113, (void*)&f48c_V113);

    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t rdr[0x40];
    alignas(16) uint8_t reg[0x40];
    alignas(16) uint8_t g58[0x40];
    alignas(16) uint8_t arena[0x80];
    alignas(16) uint8_t scom[0x40];
    alignas(16) uint8_t owner[0x40];
    f48c_o = arena + 0x20;
    f48c_scom = scom;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rdr, sizeof rdr);
    sc.add(reg, sizeof reg);
    sc.add(arena, sizeof arena);
    sc.add(scom, sizeof scom);
    sc.add(owner, sizeof owner);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, g58, sizeof g58);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rdr, sizeof rdr);
        lab::fill(c.rng, reg, sizeof reg);
        lab::fill(c.rng, g58, sizeof g58);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, scom, sizeof scom);
        lab::fill(c.rng, owner, sizeof owner);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x6E, owner);
        lab::putp(reg, 0, vtReg.slot);
        lab::putp(sys.engine, 0xAD8, reg);
        lab::putp(g58, 0, vtG.slot);
        lab::putp(scom, 0, vtScom.slot);
        lab::putp(owner, 0, vtOwner.slot);
        if (c.rng.coin()) lab::put32(arena, 0x1C, 0);
        const uint32_t h = (uint32_t)(uintptr_t)f48c_o;
        lab::put32(g58, 0x8, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)&f48c_MFn);
        switch (c.rng.below(5)) {
            case 0: lab::put32(g58, 0xC, h); lab::put32(g58, 0x10, h + 1); break;
            case 1: lab::put32(g58, 0xC, h - 4); lab::put32(g58, 0x10, h); break;
            case 2: lab::put32(g58, 0xC, h + 1); lab::put32(g58, 0x10, h + 100); break;
            case 3: lab::put32(g58, 0xC, h - 100); lab::put32(g58, 0x10, h + 100); break;
            default: lab::put32(g58, 0xC, h - 100); lab::put32(g58, 0x10, h - 50); break;
        }
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, rdr); }, [&] { return h2::impl::FUN_0048c8c0(self, nullptr, a1, rdr); });
    }
}
