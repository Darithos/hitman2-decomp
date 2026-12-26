// Differential test: ZRelayMessageList_FrameUpdate (0x004A1890, plain RET) against the original code. x87: the float at this+0x7A (ordinary values, zero, negatives, huge values, infinities,
// quiet and signalling NaNs, denormals) is multiplied by the .rdata constant (-1024.0f) and truncated by the REAL __ftol (0x005A145C, not mocked); the x87 tag word is compared after each
// case by Both(). Global fixture: g_pSysInterface (0x006A8C64, lab::SysIf); the field +0x38 is driven to t-1, t, t+1 around the compared value t = [this+0x7E] - q so the signed `jl` is
// taken and not taken (and random values besides). 0x004A18D0 (RelayMessage, __thiscall RET 4, logs ECX and the argument 0) is mocked; vf23 (RET 8: 0x10, 0) is a NAKED mock that, like a
// real callee, sometimes returns WITHOUT writing EAX (= the entry EAX = the vtable pointer), sometimes only AL, sometimes all of EAX; its entry EAX is logged. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZRelayMessageList_FrameUpdate.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
uint32_t PickFloat(lab::Rng& r, int i) {
    static const uint32_t special[] = {0x00000000u, 0x80000000u, 0x3F800000u, 0xBF800000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0xFFA00000u,
                                       0x00000001u, 0x007FFFFFu, 0x4F000000u, 0xCF000000u, 0x7F7FFFFFu, 0x3F000000u, 0xBF000000u, 0x47000000u, 0x4B000000u};
    if (i % 3 == 0) return special[r.u32() % (sizeof special / sizeof special[0])];
    if (i % 3 == 1) { const float f = r.f(-5000.0f, 5000.0f); uint32_t u; memcpy(&u, &f, 4); return u; }
    return r.u32();
}
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H23(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a1, uint32_t a2) {
    lab::rec(slot, self, a1, a2, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M23() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push ecx
                                       push eax
                                       push 23
                                       call H23
                                       add  esp, 20
                                       ret  8 } }
} // namespace

LAB_TEST(0x004A1890, 55, ZRelayMessageList_FrameUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004A1890;
    lab::CallMocks cm;
    cm.mock(0x004A18D0, (void*)&lab::MockU32<0x004A18D0, uint32_t>::fn);
    cm.sites({0x004A18B5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(23, (void*)&M23);
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    const float k = *reinterpret_cast<const float*>(0x0063BC1C);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t fbits = PickFloat(c.rng, i);
        lab::put32(self, 0x7A, fbits);
        float f; memcpy(&f, &fbits, 4);
        const double prod = static_cast<double>(f) * static_cast<double>(k);
        int32_t q = (prod != prod || prod >= 2147483648.0 || prod < -2147483648.0) ? INT32_MIN : static_cast<int32_t>(prod);
        const int32_t t = static_cast<int32_t>(lab::get32(self, 0x7E)) - q;
        switch (i % 5) {
            case 0: lab::put32(sys.blk, 0x38, static_cast<uint32_t>(t - 1)); break;
            case 1: lab::put32(sys.blk, 0x38, static_cast<uint32_t>(t)); break;
            case 2: lab::put32(sys.blk, 0x38, static_cast<uint32_t>(t + 1)); break;
            default: break;                                                  // random
        }
        lab::Both(c, sc, c.rng.u32(), [&] { Fnclex(); return original(self); }, [&] { Fnclex(); return h2::impl::ZRelayMessageList_FrameUpdate(self, nullptr); });
    }
}
