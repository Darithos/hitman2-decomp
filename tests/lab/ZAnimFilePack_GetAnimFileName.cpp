// Differential test: ZAnimFilePack_GetAnimFileName (0x005C9B70): `h = [this+4]; f = [h+4] & 0xC0000000; return (f is 0x40000000/0x80000000/0xC0000000) ? h + [h+8] : h + 8` (__thiscall, no stack
// argument, plain RET, EAX = an address). The header block is a test block; its flag dword takes each of the four top-bit patterns (with random low bits) and the offset dword is random
// (the sum wraps modulo 2^32). EAX compared in full.
#include "lab.h"
#include "../../src/engine/ZAnimFilePack_GetAnimFileName.cpp"

LAB_TEST(0x005C9B70, 42, ZAnimFilePack_GetAnimFileName) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C9B70;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t hdr[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hdr, sizeof hdr);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hdr, sizeof hdr);
        lab::putp(self, 4, hdr);
        const uint32_t top = (c.rng.u32() & 3u) << 30;
        lab::put32(hdr, 4, (lab::get32(hdr, 4) & 0x3FFFFFFFu) | top);
        if (c.rng.below(4) == 0) lab::put32(hdr, 8, c.rng.below(0x40));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAnimFilePack_GetAnimFileName(self, nullptr); });
    }
}
