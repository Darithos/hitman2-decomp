// Differential test: CClothBundle_LoadInit (0x004CBAF0, __thiscall, one stack argument `src`, RET 4) against the original code. Direct calls, all mocked:
//  * 0x005C1430 (record reader, __thiscall ECX = src, no stack argument, plain RET; writes EAX in full on every path): MockZ at both sites (0x004CBAFA, 0x004CBB04), zero about half of the time
//    (so the flag byte at this+0x80 takes both values);
//  * 0x004206E0 (__thiscall on the engine object [[g_pSysInterface]+0x98], four stack arguments 0x0068B398, 0, 0x0068B328, 0x85, RET 0x10): a NAKED pass-through that logs ECX, the four arguments
//    and its entry EAX (= (r2 & 0xFFFFFF00) | (r2 != 0)) and sometimes returns it unchanged / with only AL replaced / random. The full EAX of the function is compared.
// Output memory: this+0x74 (dword), this+0x80 (byte), this+0x72 (word). g_pSysInterface (0x006A8C64) comes from the ready-made fixture (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CClothBundle_LoadInit.cpp"

namespace {
uint32_t __cdecl H4206E0(uint32_t eaxIn, void* ecxv, uint32_t s0, uint32_t s1, uint32_t s2, uint32_t s3) {
    lab::rec(0x004206E0, ecxv, s0, s1, s2, s3, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M4206E0() {        // ECX input + four stack arguments, RET 0x10
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call H4206E0
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x004CBAF0, 79, CClothBundle_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004CBAF0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockZ<0x005C1430>::fn);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x004CBAFA, 0x004CBB04, 0x004CBB31});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t src[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::CClothBundle_LoadInit(self, nullptr, src); });
    }
}
