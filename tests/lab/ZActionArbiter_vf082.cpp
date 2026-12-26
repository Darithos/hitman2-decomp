// Differential test: ZActionArbiter_vf082 (0x00461440) against the original code. Direct calls mocked (callmock.h):
//  * 0x00425D50 (thiscall, no args): result dead; the `this` (ECX) is logged;
//  * 0x005B2980 (ZString constructor, thiscall, 1 arg): writes the WHOLE 0x80-byte string local with scripted dwords (R2: the frame of the original has exactly that room), logs the argument;
//  * 0x005B2B60 (assign, thiscall, 1 arg = the local string) / 0x005B28D0 (destructor): log a HASH OF THE STRING'S BYTES instead of its (stack) address, so passing the wrong object shows up;
//  * the virtual slot 62 (+0xF8, two stack args) is a NAKED mock that sometimes returns its ENTRY EAX unchanged (like real callees may): the full EAX of the function is compared, so the
//    original's EAX at the call (the vtable pointer) has to be reproduced.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced. The original's `this+0xE8 != &local` guard (a compare against its own stack frame) is never equal.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZActionArbiter_vf082.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
// log a pointer: a stack address is replaced by a marker and a hash of the object's bytes (the frames of the original and of ours differ)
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
uint32_t __fastcall M5B2980(void* self, void*, uint32_t arg) {
    lab::rec(0x005B2980, nullptr, arg);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B2B60(void* self, void*, void* src) {
    lab::rec(0x005B2B60, self);
    logObj(src);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
uint32_t __cdecl H62(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(62, ecxv, a, b);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                   // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M62() {                                 // __thiscall(ecx, 2 stack args), RET 8: H62(ecx, eax, a, b)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H62
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00461440, 176, ZActionArbiter_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00461440;
    lab::CallMocks cm;
    cm.mock(0x00425D50, (void*)&lab::MockU32<0x00425D50>::fn);
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x005B2B60, (void*)&M5B2B60);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0046145F, 0x0046149F, 0x004614B3, 0x004614C7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(62, (void*)&M62);
    alignas(16) uint8_t obj[2][0x1C0];                          // object is large; a second object is a guard (ECX = this)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActionArbiter_vf082(self, nullptr); });
    }
}
