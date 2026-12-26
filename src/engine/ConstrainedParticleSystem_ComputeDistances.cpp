// ConstrainedParticleSystem::ComputeDistances -- 0x004DFA40 -- (re)initialise the particle vectors and fill the first constraint table entries with rest distances between fixed particle pairs.
//
//   uint32_t __thiscall ComputeDistances(ConstrainedParticleSystem* this);        // plain RET; EAX = the EAX of the last callee (0x004E0300, see below)
//   packed fields (odd offsets!): [0x0F] float-ish arg, [0x13] -> array of 12-byte particle vectors, [0x17] -> constraint table (12-byte entries {a, b, float bits}), [0x2C] signed count
//
//   for (i = 0, p = [0x13]; i < [0x2C]; ++i, p += 12)      // `[0x13]` read once BEFORE the test; the count is signed (JLE / JL) and RE-READ after every call, as is [0x0F]
//        callThis(0x004DF0C0, p, [0x0F]);                  // RET 4: updates the 12-byte vector at p
//   d(a,b)   = 0x004E0C80(this, a, b)                      // __thiscall, 2 stack args (RET 8), returns a FLOAT in ST0 (distance of particles a and b)
//   set(k, a, b, bits) = callThis(0x004DF160, [0x17] + k, a, b, bits)    // RET 12: {[ecx] = a, [ecx+4] = b, [ecx+8] = bits}; [0x17] is re-read for each call
//   T = float(d(2,8) * [0x006526E0]);   set(0x00, 2, 8, T);  set(0x0C, 3, 9, T);
//   T = float(d(5,9) * [0x00645664]);   set(0x18, 5, 0xB, T); set(0x24, 6, 0xA, T);
//   T = float(d(2,6));                  set(0x30, 2, 0xB, T); set(0x3C, 3, 0xA, T);
//   T = float(d(8,0xE) * [0x0063F4BC]); set(0x48, 8, 0xE, T); set(0x54, 9, 0xF, T);
//   T = float(d(8,0xC));                set(0x60, 8, 0xF, T); set(0x6C, 9, 0xE, T);
//   T2 = float(T + T);                  set(0x78, 2, 0xF, T2); set(0x84, 3, 0xE, T2);
//   v = [0x006A8C64]->vf73(0x0068BCE8 (a string), 0xC41);  // `call [vtable+0x124]` on the global system interface object, 2 stack args, float result in ST0 (a config value)
//   if (v < [0x0063B864] (0.5f))   { T3 = float(d(3, 0xF) * [0x00645660]);  set(0x90, 3, 0xF, T3); }      // FCOMP + `test ah,5; jp`: taken (path B) for >, == and unordered (NaN)
//   else                           { T3 = float(d(2, 0xE) * [0x00645660]);  set(0x90, 2, 0xE, T3); }
//   return callThis(0x004E0300, this, 0xD);                // SetNumSpecConstraints(13): its result is the function's EAX
//
// x87: every `FMUL m32` and every `FSTP m32` stays in the original's own instruction sequence (a naked helper: call the distance function, FMUL by the constant in ST0, FSTP into a dword): the
// product is formed at the live precision control (the game's main thread runs 24 bit) and rounded to float on the store exactly like the original; C++ float arithmetic would double-round
// differently. The float compare is a plain C++ `<` (false for NaN: the original sends unordered to path B); the config callee loads a float with FLD m32, so ST0 is float-exact at the compare.
// EAX AT THE RET: the result of 0x004E0300 (its first instruction is `mov eax,[ecx+0x30]`: every path writes all of EAX, audit_callee_eax leaky=False; with the handler installed it may be the
// handler pointer / old value, and the callee's INT3 path is the callee's business), so a plain call returns what the original returns. 0x004DF160 / 0x004DF0C0 / 0x004E0C80 (leaky=False) results are dead.
// Not checked by the lab (assumptions): the real distance function's ST0 may hold a non-float-exact (extended) value (the mock returns floats): the FMUL / FSTP helper takes it straight from ST0
// as the original does; the global handler of 0x004E0300 (mocked).
// Globals: 0x006A8C64 (g_pSysInterface pointer, used unchecked, vtable slot 73). 0x0068BCE8 is passed by address (h2::gaddr). Constants in .rdata read through h2::g<>.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_ComputeDistances.cpp), also run at FNLAB_PC=24 / 53 / 64.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }

// bits = float( fn(ecx = thisv, a1, a2) [* float at constAddr] ): the original's `push b; push a; mov ecx,this; call fn; fmul dword ptr [const]; fstp dword ptr [tmp]; mov edi,[tmp]`.
// constAddr == 0: no FMUL (the original has none at those sites). fn pops its two stack arguments (RET 8) and returns the distance in ST0.
__declspec(naked) uint32_t __stdcall ComputeDistances_CallF(uintptr_t fn, uint32_t thisv, uint32_t a1, uint32_t a2, uintptr_t constAddr) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 16]           // a2 (pushed first, as `push 8` before `push 2`)
        push dword ptr [esp + 16]           // a1
        call edx
        mov  eax, [esp + 20]                // constAddr
        test eax, eax
        jz   L_nomul
        fmul dword ptr [eax]
    L_nomul:
        sub  esp, 4
        fstp dword ptr [esp]
        pop  eax
        ret  20
    }
}
// bits of float(T + T) for a float stored as bits: `fld dword ptr [esp+0xc]; fadd st(0),st(0); fstp dword ptr [esp+0xc]`
__declspec(naked) uint32_t __stdcall ComputeDistances_Double(uint32_t bits) {
    __asm {
        fld  dword ptr [esp + 4]
        fadd st(0), st(0)
        fstp dword ptr [esp + 4]
        mov  eax, [esp + 4]
        ret  4
    }
}
inline uint32_t dist(const void* self, uint32_t a, uint32_t b, uintptr_t constAddr) {
    return ComputeDistances_CallF(h2::resolveCall(0x004E0C80), A(self), a, b, constAddr);
}
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_ComputeDistances(void* self, void* /*edx*/) {
    const uint32_t vecs = rd<uint32_t>(self, 0x13);
    uint32_t n = rd<uint32_t>(self, 0x2C);
    uint32_t p = vecs;
    int32_t i = 0;
    if (static_cast<int32_t>(n) > 0) {
        do {
            h2::callThis<uint32_t>(0x004DF0C0, P(p), rd<uint32_t>(self, 0x0F));
            n = rd<uint32_t>(self, 0x2C);
            p += 0xC;
            ++i;
        } while (i < static_cast<int32_t>(n));
    }
    auto set = [&](uint32_t k, uint32_t a, uint32_t b, uint32_t bits) {
        h2::callThis<uint32_t>(0x004DF160, P(rd<uint32_t>(self, 0x17) + k), a, b, bits);
    };
    uint32_t T = dist(self, 2, 8, 0x006526E0);
    set(0x00, 2, 8, T);
    set(0x0C, 3, 9, T);
    T = dist(self, 5, 9, 0x00645664);
    set(0x18, 5, 0xB, T);
    set(0x24, 6, 0xA, T);
    T = dist(self, 2, 6, 0);
    set(0x30, 2, 0xB, T);
    set(0x3C, 3, 0xA, T);
    T = dist(self, 8, 0xE, 0x0063F4BC);
    set(0x48, 8, 0xE, T);
    set(0x54, 9, 0xF, T);
    T = dist(self, 8, 0xC, 0);
    set(0x60, 8, 0xF, T);
    set(0x6C, 9, 0xE, T);
    T = ComputeDistances_Double(T);
    set(0x78, 2, 0xF, T);
    set(0x84, 3, 0xE, T);
    const float v = h2::vcall<float>(h2::gp(0x006A8C64), 73, A(h2::gaddr(0x0068BCE8)), 0xC41u);
    if (v < h2::g<float>(0x0063B864)) {
        T = dist(self, 3, 0xF, 0x00645660);
        set(0x90, 3, 0xF, T);
    } else {
        T = dist(self, 2, 0xE, 0x00645660);
        set(0x90, 2, 0xE, T);
    }
    return h2::callThis<uint32_t>(0x004E0300, self, 0xDu);
}

} // namespace h2::impl
