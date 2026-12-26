// Differential test: ZCAMERA_vf055 (0x004307A0) against the original code. x87 function: the whole float sequence of the reimplementation is an __asm block, and the test runs at
// FNLAB_PC=24 / 53 / 64 (the game's main thread is 24-bit). Lab v2 mocks:
//   0x00430790  __stdcall float tan(float) -> ST0, RET 4: a naked mock that returns a scripted 80-BIT value in ST0 (random 64-bit mantissa, zero, infinity, NaN, denormal, huge/tiny
//               exponents), so a version that rounds the callee result to float / double before the FMUL shows up at precision control 53/64;
//   slot 121    obj.vf121(a3, a4, float* v): logs the arguments and the 12 bytes v points at BY VALUE (v is a stack local of the function), then overwrites all 12 bytes (R2) and re-writes the
//               flag dword and the vtable pointer (the original re-reads both after this call);
//   slot 120    obj.vf120(a3, a4, a2, val): naked mock that sometimes returns WITHOUT writing EAX (then EAX must be the pushed value (flags >> 3) & 0xFFFFFF01) or only AL.
// The flag-clear path returns the caller's EAX: the original is called through lab::EaxThunk with a random K that is passed to the reimplementation as entryEax.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZCAMERA_vf055.cpp"

namespace {
uint8_t* g_self = nullptr;                                          // the camera object of this run
uint8_t* g_obj = nullptr;                                           // the object passed as the first argument
void*    g_vt2 = nullptr;                                           // an alternative vtable for g_obj (the original re-reads the vtable after vf121)
uint8_t  g_ext[16];                                                 // the 80-bit value the tan mock returns

void __cdecl HTan(uint32_t argBits) {
    lab::rec(0x00430790, nullptr, argBits);
    const uint32_t r = lab::ret32();
    uint64_t mant = (static_cast<uint64_t>(lab::ret32()) << 32) | lab::ret32();
    uint16_t se;
    const uint16_t sign = (r & 0x8000u) ? 0x8000u : 0u;
    switch (r & 15) {
        case 0:  se = sign;               mant = 0; break;                                                  // +-0
        case 1:  se = sign | 0x7FFFu;     mant = 0x8000000000000000ull; break;                             // +-inf
        case 2:  se = sign | 0x7FFFu;     mant |= 0xC000000000000000ull; break;                            // quiet NaN
        case 3:  se = sign | 0x7FFFu;     mant = (mant & 0x3FFFFFFFFFFFFFFFull) | 0x8000000000000000ull; if ((mant & 0x3FFFFFFFFFFFFFFFull) == 0) mant |= 1; break;   // signalling NaN
        case 4:  se = sign | 0;           mant &= 0x7FFFFFFFFFFFFFFFull; break;                            // denormal
        case 5:  se = sign | 0x7FFEu;     mant |= 0x8000000000000000ull; break;                            // huge: the product overflows
        case 6:  se = sign | 0x0001u;     mant |= 0x8000000000000000ull; break;                            // tiny
        case 7:  se = sign | (0x3FFFu - 150u + (r >> 4) % 20u); mant |= 0x8000000000000000ull; break;      // float-denormal / float-underflow range
        default: se = sign | static_cast<uint16_t>(0x3FFFu - 40u + (r >> 4) % 81u); mant |= 0x8000000000000000ull; break;   // ordinary, random 64-bit mantissa
    }
    memcpy(g_ext, &mant, 8);
    memcpy(g_ext + 8, &se, 2);
}
__declspec(naked) void MTan() {             // __stdcall(float) -> ST0, RET 4
    __asm {
        push dword ptr [esp + 4]
        call HTan
        add  esp, 4
        fld  tbyte ptr g_ext
        ret  4
    }
}
void __fastcall MSlot121(void* obj, void*, uint32_t a3, uint32_t a4, uint8_t* v) {   // RET 12
    lab::rec(121, obj, a3, a4);
    lab::g_env.log.push_back(lab::get32(v, 0));
    lab::g_env.log.push_back(lab::get32(v, 4));
    lab::g_env.log.push_back(lab::get32(v, 8));
    for (int k = 0; k < 12; k += 4) lab::put32(v, k, lab::ret32());                  // the callee may write the whole 12-byte frame area
    lab::put32(g_self, 0x14, lab::ret32());                                          // the flag dword is re-read after this call
    if (lab::ret32() & 1) lab::putp(g_obj, 0, g_vt2);                                // the vtable is re-read after this call
}
uint32_t __cdecl H120(void* obj, uint32_t a3, uint32_t a4, uint32_t a2, uint32_t val, uint32_t eaxIn) {
    lab::rec(120, obj, a3, a4, a2, val);
    lab::g_env.log.push_back(eaxIn);                                                 // the EAX the original has at this call (= val)
    const uint32_t r = lab::ret32();
    switch (r & 7) {
        case 0: case 1: return eaxIn;                                                // never writes EAX
        case 2: return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);                   // only AL written
        default: return lab::ret32();
    }
}
__declspec(naked) void MSlot120() {         // __thiscall(this=ecx, a3, a4, a2, val), RET 16: calls H120(ecx, a3, a4, a2, val, eax) and returns its result
    __asm {
        push eax
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push ecx
        call H120
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x004307A0, 126, ZCAMERA_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);   // RET 16
    lab::EaxThunk th(0x004307A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00430790, (void*)&MTan);
    cm.sites({0x004307BC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, vt2;
    vt.set(120, (void*)&MSlot120);
    vt.set(121, (void*)&MSlot121);
    vt2.set(120, (void*)&lab::MockU32<0x7120, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // the alternative vtable: a different slot 120 (logs under another tag)
    vt2.set(121, (void*)&MSlot121);
    g_vt2 = vt2.slot;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    g_self = self;
    g_obj = obj;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::put32(self, 0x58, lab::specialF32(c.rng));
        lab::put32(self, 0x3C, lab::specialF32(c.rng));
        uint32_t fl = lab::get32(self, 0x14);
        switch (i & 3) {                                            // the enable bit: set 3/4 of the time
            case 0: fl &= ~1u; break;
            default: fl |= 1u; break;
        }
        if ((i & 0x10) != 0) fl &= 0x000000FFu | (c.rng.u32() & 0xFFFFFF00u);   // vary the upper bits of the flags (mask 0xFFFFFF01 after >> 3)
        if ((i & 0x60) == 0x20) fl |= 8u; else if ((i & 0x60) == 0x40) fl &= ~8u;
        lab::put32(self, 0x14, fl);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        const uint32_t k = ((i & 0x180) == 0x80) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();   // the caller's EAX (reaches the result when the enable bit is clear)
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, a2, a3, a4); }, [&] { return h2::impl::ZCAMERA_vf055(self, k, obj, a2, a3, a4); });
    }
    g_self = nullptr;
    g_obj = nullptr;
}
