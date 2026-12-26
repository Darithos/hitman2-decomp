// Differential test: Resource_SetKey (0x0042A710, __thiscall, path argument, RET 4, no calls; the extension string at 0x00684AE8 is read from the image) against the original. Paths of
// 0..20 characters over {'/', 'a', 'b'} (leading slashes, runs of slashes, trailing slashes, empty, only slashes), followed by zero bytes (the original reads one byte past the NUL in the
// end-with-slash cases). The object block (0x400 bytes, both 256-byte buffers) is compared in full; EAX = the source pointer after the copy (0x00684AED).
#include "lab.h"
#include "../../src/engine/Resource_SetKey.cpp"

LAB_TEST(0x0042A710, 125, Resource_SetKey) {
    typedef uint32_t(__thiscall * Fn)(void*, const uint8_t*);
    const Fn original = (Fn)0x0042A710;
    alignas(16) uint8_t self[0x400];
    alignas(16) uint8_t path[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(path, sizeof path);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        memset(path, 0, sizeof path);
        const uint32_t len = c.rng.below(21);
        const uint32_t mode = c.rng.below(4);
        for (uint32_t k = 0; k < len; ++k) {
            const uint32_t r = c.rng.below(mode == 0 ? 2 : 4);
            path[k + 8] = r == 0 ? '/' : r == 1 ? 'a' : r == 2 ? 'b' : '/';
        }
        const uint8_t* p = path + 8;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::Resource_SetKey(self, nullptr, p); });
    }
}
