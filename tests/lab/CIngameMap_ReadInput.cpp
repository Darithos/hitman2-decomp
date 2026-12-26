// Differential test: CIngameMap_ReadInput (0x0053F9C0, __thiscall, RET 4) against the original code. The stream `in` is a mock block; 0x005C1430
// (thiscall, none) returns scripted dwords, 0x005C10C0 (thiscall RET 4) logs nothing pointer-like but writes 16 scripted bytes into the buffer it is
// handed (this+0xBA). Globals: the class database D = [0x006A8C58] (Scene.globalPtr; slot 7 (+0x1C, one argument) MockZ, slot 41 (+0xA4, one argument)
// writes a scripted id into this[-4] half of the time; D[8] = 0 or a __thiscall mock without stack arguments (the `call eax` target); D[0xC] / D[0x10]
// put `this` inside, below or above the range) and g_pSysInterface (lab::SysIf: engine receives 0x00422270, which returns G). G slot 24 (+0x60, three
// arguments) is a naked mock that returns its ENTRY EAX (G) half of the time, so the preload thunk is checked. this[-4] is zero half of the time.
// Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CIngameMap_ReadInput.cpp"

namespace {
uint8_t* g_imG = nullptr;
uint8_t* g_imSelf = nullptr;
uint32_t __fastcall im_M10C0(void* self, void*, uint8_t* p) {
    lab::rec(0x005C10C0, self, (uint32_t)(p - g_imSelf));
    for (int i = 0; i < 16; ++i) p[i] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall im_M2270(void* self, void*) { lab::rec(0x00422270, self); return (uint32_t)(uintptr_t)g_imG; }
uint32_t __fastcall im_S41(void* self, void*, uint8_t* obj) {
    lab::rec(41, self, (uint32_t)(uintptr_t)obj);
    if (lab::ret32() & 1) lab::put32(obj, (size_t)-4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall im_IdFn(void* self, void*) { lab::rec(0xCA11EAA0u, self); return lab::ret32(); }
void __cdecl im_Rec24(void* self, uint32_t eax, uint32_t a, uint32_t b, uint32_t c) { lab::rec(24, self, eax, a, b, c); }
uint32_t __cdecl im_Choose(uint32_t eax) { const uint32_t r = lab::ret32(); return (r & 1) ? eax : r; }
__declspec(naked) uint32_t im_S24() {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push eax
        push ecx
        call im_Rec24
        add  esp, 20
        pop  ecx
        pop  eax
        push eax
        call im_Choose
        add  esp, 4
        ret  12
    }
}
} // namespace

LAB_TEST(0x0053F9C0, 422, CIngameMap_ReadInput) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0053F9C0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C10C0, (void*)&im_M10C0);
    cm.mock(0x00422270, (void*)&im_M2270);
    cm.sites({0x0053F9CA, 0x0053F9D7, 0x0053F9E1, 0x0053F9EB, 0x0053F9F8, 0x0053FA05, 0x0053FA12, 0x0053FA1F, 0x0053FA2C, 0x0053FA39, 0x0053FA46,
              0x0053FA53, 0x0053FA60, 0x0053FA6D, 0x0053FA81, 0x0053FA88, 0x0053FA8F, 0x0053FA9C, 0x0053FAC7, 0x0053FACE, 0x0053FB35});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtD, vtG;
    vtD.set(7, (void*)&lab::MockZ<7, uint32_t>::fn);
    vtD.set(41, (void*)&im_S41);
    vtG.set(24, (void*)&im_S24);
    alignas(16) uint8_t blk[0x304];
    uint8_t* self = blk + 4;
    g_imSelf = self;
    alignas(16) uint8_t in[0x10], D[0x20], G[0x10];
    g_imG = G;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.add(in, sizeof in);
    sc.add(G, sizeof G);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, D, sizeof D);
    const uint32_t me = (uint32_t)(uintptr_t)self;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, in, sizeof in);
        lab::fill(c.rng, D, sizeof D);
        lab::fill(c.rng, G, sizeof G);
        sys.fill(c.rng);
        lab::putp(D, 0, vtD.slot);
        lab::putp(G, 0, vtG.slot);
        const uint32_t r = c.rng.u32();
        lab::put32(D, 8, (r & 3) == 0 ? 0u : (uint32_t)(uintptr_t)&im_IdFn);
        const uint32_t k = (r >> 2) % 5;
        lab::put32(D, 0xC, k == 0 ? me + 1 : k == 1 ? me : me - 0x100);
        lab::put32(D, 0x10, k == 2 ? me : k == 3 ? me + 1 : me + 0x100);
        if ((r >> 5) & 1) lab::put32(blk, 0, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, in); }, [&] { return h2::impl::CIngameMap_ReadInput(self, nullptr, in); });
    }
}
