// Differential test: FUN_004fa510 (0x004FA510, thiscall, no stack argument, plain RET). Global fixture g_pSysInterface (lab::SysIf). 0x00506310 (site 0x004FA514), 0x00422260 (sites 0x004FA524 and
// 0x004FA545; reads no ECX, returns the global-com mock object `o`, logs ECX) and 0x00507D10 (site 0x004FA574, __thiscall, ONE stack argument, RET 4) are mocked. `o` has a mock vtable: slot 8
// (two stack arguments, RET 8, plain mock) and slot 34 (two stack arguments: name, int*; a NAKED pass-through that logs ECX / the name / the entry EAX, WRITES a scripted int through the pointer
// argument: 0, 1, 2, 3, -1, INT_MAX or random, and returns the entry EAX unchanged / AL replaced / random) so a missing EAX preload or a wrong signed compare fails. The local's address is not
// logged (stack addresses differ between the two runs). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004fa510.cpp"

namespace {
uint8_t* g_o = nullptr;
void* __fastcall M422260(void* ecx, void*) { lab::rec(0x00422260u, ecx); return g_o; }
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H34(void* ecxIn, uint32_t eaxIn, uint32_t a, int32_t* out) {
    static const int32_t k[] = {0, 1, 2, 3, -1, 0x7FFFFFFF, -0x7FFFFFFF - 1};
    const uint32_t x = lab::ret32();
    *out = (x & 8) ? k[(x >> 4) % 7] : static_cast<int32_t>(lab::ret32());
    lab::rec(34, ecxIn, a, eaxIn, static_cast<uint32_t>(*out));
    return Leak(eaxIn);
}
__declspec(naked) void M34() {
    __asm {
        push edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H34
        add  esp, 16
        pop  edx
        ret  8
    }
}
} // namespace

LAB_TEST(0x004FA510, 108, FUN_004fa510) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004FA510;
    lab::CallMocks cm;
    cm.mock(0x00506310, (void*)&lab::MockU32<0x00506310>::fn);
    cm.mock(0x00422260, (void*)&M422260);
    cm.mock(0x00507D10, (void*)&lab::MockU32<0x00507D10, uint32_t>::fn);
    cm.sites({0x004FA514, 0x004FA524, 0x004FA545, 0x004FA574});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t o[0x40];
    g_o = o;
    lab::MockVT vtO;
    vtO.set(8, (void*)&lab::MockU32<8, uint32_t, uint32_t>::fn);
    vtO.set(34, (void*)&M34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(o, 0, vtO.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004fa510(self, nullptr); });
    }
}
