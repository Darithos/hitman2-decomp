// Differential test: ZActionArbiter_vf143 (0x00461F20) against the original code. Direct calls and virtual slots mocked:
//  * list slot 11 (this+0x40 object, +0x2C, 1 stack arg): NAKED mock returning 0, an element block, or its ENTRY EAX unchanged (the vtable pointer: like a real callee that never writes EAX);
//    the found path then writes -1 to [e+4] / [e+8] (the list's MockVT is a Scene region for the entry-EAX case);
//  * this slot 113 (+0x1C4, args (&s2, 1)): NAKED mock that writes the WHOLE 0x80-byte local (R2) and sometimes returns its entry EAX (= &s2 in each run's own frame);
//  * 0x00424320 (GeomRefToBasePtr, thiscall 1 arg), 0x005BDE90 (thiscall, args (&s1, 1): fills the whole s1, returns &s1 or a random value), 0x005B3060 / 0x005B28D0 (ZString helpers):
//    the mocks log a HASH OF THE STRING'S BYTES instead of a stack address (the frames of the original and of ours differ), so passing the wrong string shows up; the ZString destructor
//    result (last call) is scripted.
// Global fixture: 0x006A8C64 (g_pSysInterface) -> sysif block whose +0x98 holds the engine object (tests/lab/sysif.h). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZActionArbiter_vf143.cpp"

namespace {
alignas(16) uint8_t g_el[2][0x20];
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n = 0x80) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    const size_t room = static_cast<const uint8_t*>(t->StackBase) - static_cast<const uint8_t*>(p);
    if (room < n) n = room;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }
uint32_t __cdecl H11(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(11, ecxv, a);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return 0u;
        case 1: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_el[(r >> 8) & 1]));
        default: return eaxIn;                                 // returns without writing EAX
    }
}
__declspec(naked) void M11() {                                 // __thiscall(ecx, 1 stack arg), RET 4: H11(ecx, eax, a)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H11
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H113(void* ecxv, uint32_t eaxIn, void* str, uint32_t one) {
    lab::rec(113, ecxv, one);
    fillObj(str, 0x80);                                        // the callee writes the whole 0x80-byte string
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                   // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M113() {                                // __thiscall(ecx, 2 stack args), RET 8: H113(ecx, eax, a, b)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H113
        add  esp, 16
        ret  8
    }
}
uint32_t __fastcall M5B3060(void* self, void*) {
    lab::rec(0x005B3060, nullptr);
    logObj(self);
    return lab::ret32();
}
uint32_t __fastcall M5BDE90(void* self, void*, void* str, uint32_t one) {
    lab::rec(0x005BDE90, self, one);
    fillObj(str, 0x80);
    const uint32_t r = lab::ret32();
    return (r & 1) ? lab::u32Of(str) : lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00461F20, 215, ZActionArbiter_vf143) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00461F20;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&lab::MockU32<0x00424320, uint32_t>::fn);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005BDE90, (void*)&M5BDE90);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x00461F6C, 0x00461F94, 0x00461FA2, 0x00461FB1, 0x00461FC2, 0x00461FD9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtList, vtSelf;
    vtList.set(11, (void*)&M11);
    vtSelf.set(113, (void*)&M113);
    alignas(16) uint8_t obj[2][0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(g_el[0], sizeof g_el[0]);
    sc.add(g_el[1], sizeof g_el[1]);
    sc.add(vtList.slot, 16);                                   // the entry-EAX case makes the function write -1 into [vtable+4] / [vtable+8]
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, g_el[0], sizeof g_el[0]);
        lab::fill(c.rng, g_el[1], sizeof g_el[1]);
        sys.fill(c.rng);
        void* const self = obj[c.rng.u32() & 1];
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x40, vtList.slot);
        const uint32_t ref = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZActionArbiter_vf143(self, nullptr, ref); });
    }
}
