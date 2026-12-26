// Differential test: CStressMeter_Load (0x00560160; thiscall, one stack argument, RET 4) against the original. `self` carries a mock vtable whose slot 9 ([[this]+0x24], no stack argument) is a NAKED
// pass-through returning its entry EAX (= the vtable pointer in the original) / only AL written / a random EAX; its result is handed to the mocked 0x0055FA90 (ECX = this, one argument = that result).
// 0x0042BDE0 (>>int*) and 0x0042BE20 (>>bool*): __thiscall on the stream, one stack argument (a pointer into `self`), RET 4; the mocks log the pointer and write scripted bytes THROUGH it
// (4 resp. 1 byte), so a wrong field pointer shows up in the post-state. Their EAX is a random full value (the real ones end `mov eax,esi`); the original ends `mov al,1`: full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CStressMeter_Load.cpp"

namespace {
alignas(16) uint8_t g_self_560160[0x100];
uint32_t g_out_560160 = 0;
uint32_t __fastcall MRI_560160(void* self, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, self, (uint32_t)(uintptr_t)p);
    const uint32_t v = lab::ret32();
    memcpy(p, &v, 4);
    return lab::ret32();
}
uint32_t __fastcall MRB_560160(void* self, void*, uint8_t* p) {
    lab::rec(0x0042BE20, self, (uint32_t)(uintptr_t)p);
    *p = (uint8_t)lab::ret32();
    return lab::ret32();
}
void __cdecl H9_560160(void* ecxIn, uint32_t eaxIn) {
    lab::rec(9, ecxIn);
    switch (lab::ret32() % 3) {
        case 0: g_out_560160 = eaxIn; break;
        case 1: g_out_560160 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_560160 = lab::ret32(); break;
    }
}
__declspec(naked) void M9_560160() {          // thiscall, no stack argument
    __asm {
        push eax
        push ecx
        call H9_560160
        add  esp, 8
        mov  eax, dword ptr [g_out_560160]
        ret
    }
}
} // namespace

LAB_TEST(0x00560160, 295, CStressMeter_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00560160;
    alignas(16) uint8_t stream[0x20];
    lab::MockVT vt;
    vt.set(9, (void*)&M9_560160);
    lab::CallMocks cm;
    cm.mock(0x0055FA90, (void*)&lab::MockU32<0x0055FA90, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&MRI_560160);
    cm.mock(0x0042BE20, (void*)&MRB_560160);
    cm.sites({0x00560177, 0x00560189, 0x00560197, 0x005601A5, 0x005601B3, 0x005601C1, 0x005601CF, 0x005601DD, 0x005601EB, 0x005601F9, 0x00560207, 0x0056020F, 0x0056021D, 0x0056022B,
              0x00560239, 0x00560241, 0x0056024F, 0x0056025D, 0x0056026B, 0x00560279});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    sc.add(g_self_560160, sizeof g_self_560160);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self_560160, sizeof g_self_560160);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(g_self_560160, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_560160, stream); }, [&] { return h2::impl::CStressMeter_Load(g_self_560160, nullptr, stream); });
    }
}
