// Differential test: ZHM2BaseCamera_GetFocalPos (0x004EA640). __thiscall(out, flag byte), RET 8. 0x004EA330 (__thiscall, no stack argument, RET; sites 0x004EA678 / 0x004EA692 / 0x004EA6A7) is mocked
// to return the fake camera object; its slot 115 (one stack argument = 0x00200027, only AL tested: MockBool) picks the path, slots 213 and 34 (one stack argument = out) are NAKED pass-throughs that
// log ECX, the argument and the entry EAX and return the entry EAX unchanged / only AL replaced / random. The flag's upper 24 bits are random (only the low byte counts). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2BaseCamera_GetFocalPos.cpp"

namespace {
alignas(16) uint8_t g_cam[0x40];
void* __fastcall gf_Cam(void* self, void*) { lab::rec(0x004EA330, self); (void)lab::ret32(); return static_cast<void*>(g_cam); }
uint32_t __cdecl gf_H(uint32_t slot, uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(slot, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void gf_M213() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           push 213
                                           call gf_H
                                           add  esp, 16
                                           ret  4 } }
__declspec(naked) void gf_M34() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          push 34
                                          call gf_H
                                          add  esp, 16
                                          ret  4 } }
} // namespace

LAB_TEST(0x004EA640, 124, ZHM2BaseCamera_GetFocalPos) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x004EA640;
    lab::CallMocks cm;
    cm.mock(0x004EA330, (void*)&gf_Cam);
    cm.sites({0x004EA678, 0x004EA692, 0x004EA6A7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vt.set(213, (void*)&gf_M213);
    vt.set(34, (void*)&gf_M34);
    alignas(16) uint8_t self[0x180];
    alignas(16) uint8_t outb[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outb, sizeof outb);
    sc.add(g_cam, sizeof g_cam);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outb, sizeof outb);
        lab::fill(c.rng, g_cam, sizeof g_cam);
        lab::putp(g_cam, 0, vt.slot);
        uint32_t flag = c.rng.u32();
        if (i % 4 == 0) flag &= 0xFFFFFF00u;               // low byte zero, junk above: the zero path
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, outb, flag); }, [&] { return h2::impl::ZHM2BaseCamera_GetFocalPos(self, nullptr, outb, flag); });
    }
}
