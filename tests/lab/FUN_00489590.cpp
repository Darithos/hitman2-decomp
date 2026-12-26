// Differential test: FUN_00489590 (0x00489590). __thiscall, no stack argument, plain RET, EAX = result of 0x0048A680 in full. Direct callees mocked: 0x00489E80 (returns the list block),
// 0x00488BD0 (no stack arg, returns the object block), 0x0048A680 (1 stack arg, NAKED pass-through: returns its entry EAX / only AL replaced / random). Slot 33 (+0x84) of the object and the handler
// stored in the global 0x006A8C88 are NAKED pass-throughs as well, so every EAX hand-over (the handler result, the `mov al` merge, the vcall result) is visible in EAX and in the logs.
// The INT3 at 0x004895B0 (the null-handler path) is NOT driven: the handler is non-null in every case; that byte is the one uncovered instruction.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00489590.cpp"

namespace {
uint8_t* soe_00489590_list;
uint8_t* soe_00489590_obj;
uint32_t soe_00489590_part(uint32_t eaxIn, bool alOnly) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return alOnly ? ((eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu)) : lab::ret32();
        default: return lab::ret32();
    }
}
void* __fastcall soe_00489590_M9E80(void* self, void*) { lab::rec(0x00489E80, self); return soe_00489590_list; }
void* __fastcall soe_00489590_MBD0(void* self, void*) { lab::rec(0x00488BD0, self); return soe_00489590_obj; }
uint32_t __cdecl soe_00489590_H680(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(0x0048A680, ecxIn, a, eaxIn); return soe_00489590_part(eaxIn, true); }
uint32_t __cdecl soe_00489590_H33(uint32_t eaxIn, void* ecxIn, uint32_t a) { lab::rec(33, ecxIn, a, eaxIn); return soe_00489590_part(eaxIn, false); }
uint32_t __cdecl soe_00489590_HH(uint32_t eaxIn) { lab::rec(0x6A8C88, nullptr, eaxIn); return soe_00489590_part(eaxIn, false); }
__declspec(naked) void soe_00489590_M680() { __asm { push dword ptr [esp + 4]
                                                    push ecx
                                                    push eax
                                                    call soe_00489590_H680
                                                    add  esp, 12
                                                    ret  4 } }
__declspec(naked) void soe_00489590_M33() { __asm { push dword ptr [esp + 4]
                                                   push ecx
                                                   push eax
                                                   call soe_00489590_H33
                                                   add  esp, 12
                                                   ret  4 } }
__declspec(naked) void soe_00489590_MH() { __asm { push eax
                                                  call soe_00489590_HH
                                                  add  esp, 4
                                                  ret } }
} // namespace

LAB_TEST(0x00489590, 81, FUN_00489590) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00489590;
    lab::CallMocks cm;
    cm.mock(0x00489E80, (void*)&soe_00489590_M9E80);
    cm.mock(0x00488BD0, (void*)&soe_00489590_MBD0);
    cm.mock(0x0048A680, (void*)&soe_00489590_M680);
    cm.sites({0x00489594, 0x004895C5, 0x004895D9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t list[0x200];
    alignas(16) uint8_t obj[0x40];
    soe_00489590_list = list;
    soe_00489590_obj = obj;
    lab::MockVT vt;
    vt.set(33, (void*)&soe_00489590_M33);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(obj, sizeof obj);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&soe_00489590_MH);
        const uint32_t r = c.rng.u32() % 4;
        lab::put32(list, 0, r == 0 ? 0x1F + (c.rng.u32() % 3) : (c.rng.u32() % 0x1F));   // count: around the 0x20 boundary a quarter of the time, else below it
        if (c.rng.u32() % 3 == 0) self[0x88] = 0;
        else if (self[0x88] == 0) self[0x88] = 1;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00489590(self, nullptr); });
    }
}
