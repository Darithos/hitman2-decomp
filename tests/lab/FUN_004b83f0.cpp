// Differential test: FUN_004b83f0 (0x004B83F0) against the original code. ST0 = 0x005C1240(ECX = stream) (register call, no stack arguments, plain RET, float in ST0, EAX written in full);
// *(float*)(this+0x72) = (float)ST0 (FSTP m32); EAX = the callee's. The callee is a naked mock at its call site 0x004B83F7: it logs ECX, returns a scripted value in ST0 (floats,
// doubles that overflow / underflow / need rounding at float precision, NaNs incl. a signalling pattern loaded through FLD) and a scripted FULL EAX. EAX and the stored dword are
// compared, and Both() compares the x87 stack tag after each case.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004b83f0.cpp"

namespace {
uint32_t g_eax = 0;
double H5C1240(void* ecxv) {
    lab::rec(0x005C1240, ecxv);
    g_eax = lab::ret32();
    const uint32_t r = lab::ret32();
    uint64_t bits;
    switch (r % 8) {
        case 0: { const uint32_t b = lab::ret32(); float f; memcpy(&f, &b, 4); return (double)f; }                 // any float (NaNs included)
        case 1: return 0.0;
        case 2: return -0.0;
        case 3: return 1.0e300;                                                                                    // overflows float -> inf
        case 4: return 1.0e-300;                                                                                   // underflows float -> 0 / denormal
        case 5: return 16777217.0;                                                                                 // needs rounding at float precision
        case 6: bits = ((uint64_t)lab::ret32() << 32) | lab::ret32(); { double d; memcpy(&d, &bits, 8); return d; } // any double
        default: return (double)(int32_t)lab::ret32();
    }
}
__declspec(naked) void M5C1240() {               // ECX = stream, no stack arguments, plain RET; ST0 = float result, EAX = scripted
    __asm {
        push ecx
        call H5C1240
        add  esp, 4
        mov  eax, g_eax
        ret
    }
}
} // namespace

LAB_TEST(0x004B83F0, 19, FUN_004b83f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004B83F0;
    lab::CallMocks cm;
    cm.mock(0x005C1240, (void*)&M5C1240);
    cm.sites({0x004B83F7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t stream = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004b83f0(self, nullptr, stream); });
    }
}
