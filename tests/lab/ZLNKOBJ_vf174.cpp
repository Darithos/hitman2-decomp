// Differential test: ZLNKOBJ_vf174 (0x0047C9F0) against the original code. Lab v2: the CRT strchr call 0x005A0ED0 (cdecl) is mocked with its real semantics, and it logs
// the string it was handed BY VALUE (length, checksum, first 64 bytes) because the 1000-byte buffer lives on the stack. Strings with and without '#', empty, and a few
// of ~990 characters (nearly the whole buffer).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf174.cpp"

namespace {
const char* __cdecl M5A0ED0(const char* s, int ch) {
    uint32_t len = 0, sum = 0x811C9DC5u;
    for (const char* p = s; *p; ++p, ++len) sum = (sum ^ static_cast<uint8_t>(*p)) * 0x01000193u;
    lab::rec(0x005A0ED0, nullptr, len, sum, static_cast<uint32_t>(ch));
    for (uint32_t k = 0; k < len && k < 64; k += 4) {                // the first 64 characters, packed; never a byte beyond the NUL (stack garbage differs between the runs)
        uint32_t w = 0;
        for (uint32_t j = 0; j < 4 && k + j < len; ++j) w |= static_cast<uint32_t>(static_cast<uint8_t>(s[k + j])) << (8 * j);
        lab::g_env.log.push_back(w);
    }
    return std::strchr(s, ch);
}
} // namespace

LAB_TEST(0x0047C9F0, 70, ZLNKOBJ_vf174) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, uint32_t);
    const Fn original = (Fn)0x0047C9F0;
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);                        // its result reaches EAX (bits 8..31)
    lab::CallMocks cm;
    cm.mock(0x005A0ED0, (void*)&M5A0ED0);
    cm.sites({0x0047CA14});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) char str[1100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(str, sizeof str);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        uint32_t len = c.rng.below(60);
        const uint32_t sel = c.rng.below(100);
        if (sel < 5) len = 0;
        else if (sel < 7) len = 960 + c.rng.below(40);               // up to 999 characters + NUL = exactly the buffer
        memset(str, 0, sizeof str);
        for (uint32_t k = 0; k < len; ++k) str[k] = static_cast<char>('A' + c.rng.below(26));
        if (len > 0 && c.rng.below(2) == 0) str[c.rng.below(len)] = '#';
        if (len > 0 && c.rng.below(8) == 0) str[c.rng.below(len)] = '#';              // sometimes two
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, str, unused); }, [&] { return h2::impl::ZLNKOBJ_vf174(self, nullptr, str, unused); });
    }
}
