// Differential test: ZLNKWHANDS_vf331 (0x00481960) against the original code. EAX = 0 or the result of sub->vf192, compared in full (32 bits).
//  * the second argument is signed: negative values (random sign, plus 0, -1, INT_MIN, INT_MAX) take the ZString path and are replaced by 0 before the last call;
//  * obj's slot 113 (+0x1C4, stack args: &ZString local, 1) fills the WHOLE 0x80-byte string local (R2) with scripted dwords and returns either the out pointer (what the real
//    0x0043C550 does) or a random value: the result is ECX of 0x005B3060;
//  * this slot 329 (+0x524, one stack arg) returns 0 about a third of the time, else one of the sub-object blocks (it logs obj);
//  * the sub-objects' slot 192 (+0x300, one stack arg) is a NAKED mock that sometimes returns its ENTRY EAX unchanged (like the leaky real targets do): the full EAX is compared, so the
//    original's EAX at the call (the sub-object pointer) has to be reproduced by the reimplementation (thunk);
//  * 0x005B3060 (thiscall, no args) and 0x005B28D0 (ZString dtor, thiscall, no args) are direct-call mocks logging ECX; a stack address is replaced by a hash of the object's bytes.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf331.cpp"

namespace {
alignas(16) uint8_t g_sub[3][0x40];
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
uint32_t __fastcall V113(void* self, void*, void* str, uint32_t one) {
    lab::rec(113, self, one);
    fillObj(str, 0x80);
    const uint32_t r = lab::ret32();
    return (r & 1) ? lab::u32Of(str) : (r | 2);
}
uint32_t __fastcall V329(void* self, void*, void* obj) {
    lab::rec(329, self, obj);
    const uint32_t r = lab::ret32();
    if (r % 3 == 0) return 0u;
    return lab::u32Of(g_sub[(r >> 4) % 3]);
}
uint32_t __cdecl H192(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(192, ecxv, a);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                   // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M192() {                                // __thiscall(ecx, 1 stack arg), RET 4: H192(ecx, eax, a)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H192
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall M5B3060(void* ecxv, void*) {
    lab::rec(0x005B3060, nullptr);
    logObj(ecxv);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00481960, 159, ZLNKWHANDS_vf331) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, int32_t);
    const Fn original = (Fn)0x00481960;
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x004819B0, 0x004819C4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtSelf, vtObj, vtSub;
    vtSelf.set(329, (void*)&V329);
    vtObj.set(113, (void*)&V113);
    vtSub.set(192, (void*)&M192);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (auto& b : g_sub) sc.add(b, sizeof b);
    static const int32_t edge[] = {0, -1, (int32_t)0x80000000, 0x7FFFFFFF, 1, -2};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        for (auto& b : g_sub) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vtSub.slot); }
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(obj, 0, vtObj.slot);
        int32_t v = static_cast<int32_t>(c.rng.u32());
        if (c.rng.below(4) == 0) v = edge[c.rng.below(6)];
        void* o = obj;
        if (v >= 0 && c.rng.below(4) == 0) o = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // not dereferenced on this path: any value
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, o, v); }, [&] { return h2::impl::ZLNKWHANDS_vf331(self, nullptr, o, v); });
    }
}
