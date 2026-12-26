// Differential test: FUN_0040f730 (0x0040F730) against the original code. __stdcall free function (file, offset, pos), RET 12. The two CRT calls it makes are mocked by address (the real file
// functions never run): 0x005A1BBC = fseek(file, offset, whence) and 0x005A1AD4 = fread(buf, size, count, file), both __cdecl (RET 0; the original frees both rounds of pushes with `add esp,0x1C`
// / `add esp,0x3C`). The fread mock writes one scripted dword (4 bytes = the whole 4-byte slot the original reserves) into the buffer; its log holds (size, count, file) and NOT the buffer address
// (a stack address that differs between the two runs). The scripted dwords come from small sets (0 for the end marker in about 1/6 of the reads, small starts / lengths) so every outcome is
// driven: marker 0 -> 0; pos below start (next record); pos beyond start + length (next record); pos inside -> mapped - start + pos. Both fseek calls log (file, offset, whence): the offset
// advances by 0x28 per record. EAX is compared in full.
// Sites: 0x0040F744, 0x0040F753, 0x0040F76A, 0x0040F779, 0x0040F788, 0x0040F797.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040f730.cpp"

namespace {
uint32_t __cdecl MockFseek(void* f, uint32_t off, uint32_t whence) {
    lab::rec(0x005A1BBC, nullptr, f, off, whence);
    return lab::ret32();
}
uint32_t __cdecl MockFread(void* buf, uint32_t size, uint32_t count, void* f) {
    lab::rec(0x005A1AD4, nullptr, size, count, f);
    const uint32_t r = lab::ret32();
    uint32_t v;
    switch (r % 7u) {
        case 0: v = 0u; break;
        case 1: v = 1u; break;
        case 2: v = 5u; break;
        case 3: v = 10u; break;
        case 4: v = 20u; break;
        case 5: v = lab::ret32(); break;
        default: v = lab::ret32() % 40u; break;
    }
    std::memcpy(buf, &v, 4);
    return lab::ret32();
}
}

LAB_TEST(0x0040F730, 158, FUN_0040f730) {
    typedef uint32_t(__stdcall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040F730;
    lab::CallMocks cm;
    cm.mock(0x005A1BBC, (void*)&MockFseek);
    cm.mock(0x005A1AD4, (void*)&MockFread);
    cm.sites({0x0040F744, 0x0040F753, 0x0040F76A, 0x0040F779, 0x0040F788, 0x0040F797});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        void* const file = dummy + c.rng.below(8);
        const uint32_t offset = c.rng.u32() & 0xFFFFFFu;
        const uint32_t pos = c.rng.below(8) == 0 ? c.rng.u32() : c.rng.below(40);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(file, offset, pos); }, [&] { return h2::impl::FUN_0040f730(nullptr, nullptr, file, offset, pos); });
    }
}
