// Differential test: ZWINDOWS_vf189 (0x004BDC80) against the original code. Lab v2 + global fixture lab::SysIf (0x006A8C64: the cursor floats at +0x7E4 / +0x7E8) + x87.
//  * the float arithmetic (fld/fsub/fstp m32) runs on the live FPU in both versions: inputs are special bit patterns (zeros, +-1, huge, denormal, quiet and SIGNALLING NaN, infinities, random);
//    the stored deltas are compared bit for bit in the post-state (run the test at FNLAB_PC=24/53/64);
//  * 0x005C3B40 (vec2 *= scale, __thiscall 1 arg) logs (ECX = this+0x80, the scale bits, the vector) and XORs scripted dwords into the vector (so the deltas stay visible); 0x005C39A0 (ECX = 8-byte stack frame, EDX = this+0x80, plain RET)
//    logs EDX and the frame CONTENTS (the frame address differs between the runs) and rewrites the frame; 0x005C3AF0 returns the length in ST0: 0, -0, NaN or a random float (the original compares it
//    with the constant 0.0f at 0x0063B7F0: only an exactly equal length can take the first exit, NaN must not);
//  * this vtable: slot 187 (fills the frame: 1 arg) and slot 186 (1 arg: logs the frame contents; full scripted EAX); the byte this->0x5F6 is zero about half of the time.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf189.cpp"

namespace {
uint32_t __fastcall M5C3B40(void* vec, void*, uint32_t scale) {
    lab::rec(0x005C3B40, vec, scale, lab::get32(vec, 0), lab::get32(vec, 4));       // the deltas stored just before are an input: log them
    lab::put32(vec, 0, lab::get32(vec, 0) ^ lab::ret32());                          // reversible scramble: the stored deltas stay visible in the post-state
    lab::put32(vec, 4, lab::get32(vec, 4) ^ lab::ret32());
    return lab::ret32();
}
void __fastcall M5C39A0(void* buf, void* vec) {
    lab::rec(0x005C39A0, vec, lab::get32(buf, 0), lab::get32(buf, 4), lab::get32(vec, 0), lab::get32(vec, 4));
    lab::put32(buf, 0, lab::ret32());
    lab::put32(buf, 4, lab::ret32());
}
float __fastcall M5C3AF0(void* vec, void*) {
    lab::rec(0x005C3AF0, vec, lab::get32(vec, 0), lab::get32(vec, 4));
    const uint32_t r = lab::ret32();
    uint32_t bits;
    switch (r & 7u) {
        case 0: case 1: case 2: bits = 0x00000000u; break;
        case 3: bits = 0x80000000u; break;
        case 4: bits = 0x7FC00000u; break;
        default: bits = lab::ret32(); break;
    }
    float f;
    std::memcpy(&f, &bits, 4);
    return f;
}
uint32_t __fastcall V187(void* self, void*, uint32_t* buf) {
    lab::rec(187, self);
    buf[0] = lab::ret32();
    buf[1] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall V186(void* self, void*, uint32_t* buf) {
    lab::rec(186, self, buf[0], buf[1]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BDC80, 190, ZWINDOWS_vf189) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BDC80;
    lab::MockVT selfVt;
    selfVt.set(187, (void*)&V187);
    selfVt.set(186, (void*)&V186);
    lab::CallMocks cm;
    cm.mock(0x005C3B40, (void*)&M5C3B40);
    cm.mock(0x005C39A0, (void*)&M5C39A0);
    cm.mock(0x005C3AF0, (void*)&M5C3AF0);
    cm.sites({0x004BDCD9, 0x004BDCF3, 0x004BDCFA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x600];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::put32(sys.blk, 0x7E4, lab::specialF32(c.rng));
        lab::put32(sys.blk, 0x7E8, lab::specialF32(c.rng));
        lab::put32(self, 0x78, lab::specialF32(c.rng));
        lab::put32(self, 0x7C, lab::specialF32(c.rng));
        lab::put32(self, 0x90, lab::specialF32(c.rng));
        if (c.rng.coin()) self[0x5F6] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINDOWS_vf189(self, nullptr); });
    }
}
