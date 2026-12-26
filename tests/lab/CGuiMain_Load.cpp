// Differential test: CGuiMain_Load (0x0053C3B0, __thiscall, stream argument, RET 4) against the original. Mocked (all __thiscall RET 4 on the stream): 0x0042BDE0, 0x0042C010,
// 0x0042BF60, 0x0042C0E0 (write 4 scripted bytes through the pointer, log it as an offset into `this`, return a random EAX); 0x00424330 (__thiscall on the engine object
// [g_pSysInterface+0x98], one argument, RET 4 through its tail jmp); stream slot 6 (+0x18, two arguments, writes the count of scripted bytes); slot 1 of the object at this+0xCDA:
// a NAKED pass-through (one argument, RET 4) that logs its ENTRY EAX (must be the last 0x0042BDE0 result) and returns it unchanged / AL replaced / random. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CGuiMain_Load.cpp"

namespace {
uint8_t* T53C3B0_self = nullptr;
uint32_t T53C3B0_off(const void* p) { const uint8_t* q = (const uint8_t*)p; return (q >= T53C3B0_self && q < T53C3B0_self + 0xE00) ? (uint32_t)(q - T53C3B0_self) : 0xFFFFFFFFu; }
uint32_t T53C3B0_put(uint32_t id, void* ecx, uint8_t* p) {
    lab::rec(id, ecx, T53C3B0_off(p));
    const uint32_t v = lab::ret32();
    std::memcpy(p, &v, 4);
    return lab::ret32();
}
uint32_t __fastcall T53C3B0_MDE0(void* e, void*, uint8_t* p) { return T53C3B0_put(0x0042BDE0, e, p); }
uint32_t __fastcall T53C3B0_M010(void* e, void*, uint8_t* p) { return T53C3B0_put(0x0042C010, e, p); }
uint32_t __fastcall T53C3B0_MF60(void* e, void*, uint8_t* p) { return T53C3B0_put(0x0042BF60, e, p); }
uint32_t __fastcall T53C3B0_M0E0(void* e, void*, uint8_t* p) { return T53C3B0_put(0x0042C0E0, e, p); }
uint32_t __fastcall T53C3B0_S6(void* e, void*, uint8_t* p, uint32_t n) {
    lab::rec(6, e, T53C3B0_off(p), n);
    for (uint32_t i = 0; i < n; ++i) p[i] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl T53C3B0_H1(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(1, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T53C3B0_M1() {           // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call T53C3B0_H1
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0053C3B0, 519, CGuiMain_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0053C3B0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&T53C3B0_MDE0);
    cm.mock(0x0042C010, (void*)&T53C3B0_M010);
    cm.mock(0x0042BF60, (void*)&T53C3B0_MF60);
    cm.mock(0x0042C0E0, (void*)&T53C3B0_M0E0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0053C3C9, 0x0053C3D4, 0x0053C3E2, 0x0053C3F0, 0x0053C3FE, 0x0053C40C, 0x0053C41A, 0x0053C42E, 0x0053C442, 0x0053C450, 0x0053C45E, 0x0053C46C,
              0x0053C484, 0x0053C492, 0x0053C4A0, 0x0053C4AE, 0x0053C4BC, 0x0053C4CA, 0x0053C4D8, 0x0053C4E6, 0x0053C4F4, 0x0053C502, 0x0053C516, 0x0053C52A,
              0x0053C538, 0x0053C546, 0x0053C564, 0x0053C572, 0x0053C580, 0x0053C593});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtS, vtSub;
    vtS.set(6, (void*)&T53C3B0_S6);
    vtSub.set(1, (void*)&T53C3B0_M1);
    alignas(16) uint8_t self[0xE00];
    alignas(16) uint8_t strm[0x40];
    T53C3B0_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        sys.fill(c.rng);
        lab::putp(strm, 0, vtS.slot);
        lab::putp(self, 0xCDA, vtSub.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::CGuiMain_Load(self, nullptr, strm); });
    }
}
