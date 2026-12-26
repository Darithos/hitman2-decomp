// Differential test: FUN_005b4e20 (0x005B4E20, __thiscall(hdr, dst, unused, dstSize), RET 16) against the original code. `this` is a 0x40-byte block ([+4] last zlib result, [+0x11] file handle, [+0x15] file object with a
// mock vtable: slot 5 = read(buf, count, handle), 3 stack args). The three zlib entry points are mocked at their call sites (inflateInit2_ 0x005D0490 RET 16, inflate 0x005D05A0 RET 8, inflateEnd 0x005D0440 RET 4,
// all stdcall); 0x005A1750 (_chkstk, EAX = 0x20000) is NOT mocked (it only probes the stack). The stream lives on the original's stack, so the mocks log its deterministic fields (next_out, avail_out, zalloc, zfree,
// avail_in, whether next_in is the buffer the read mock was given, and the first bytes the read mock wrote there) and the inflate mock rewrites avail_out and returns Z_OK / Z_STREAM_END / Z_BUF_ERROR / errors.
// Cases: method 0 (stored), method 8 (deflate) with the compressed size 0, small, 0x20000, 0x20001, 0x40010 (1..3 chunks), init failing, last result 1 / -5 with avail_out 0 or not / others, other methods.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b4e20.cpp"

namespace {
alignas(16) uint8_t T4e_this[0x40], T4e_file[0x20], T4e_hdr[0x20], T4e_dst[0x100];
uint32_t T4e_lastBuf = 0, T4e_dstAddr = 0, T4e_wrote = 0;
uint32_t __fastcall T4e_Read(void* self, void*, uint32_t buf, uint32_t cnt, uint32_t handle) {
    lab::rec(0x1005u, self, buf == T4e_dstAddr ? 1u : 0u, cnt, handle);
    if (buf == T4e_dstAddr) {
        for (uint32_t i = 0; i < 16; ++i) reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(buf))[i] = static_cast<uint8_t>(lab::ret32());
    } else {
        T4e_lastBuf = buf;
        T4e_wrote = cnt < 24 ? cnt : 24;
        for (uint32_t i = 0; i < 24 && i < cnt; ++i) reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(buf))[i] = static_cast<uint8_t>(lab::ret32());
    }
    return lab::ret32() % 5u == 0u ? 0u : (lab::ret32() & 0x3FFFFu);
}
void LogStream(const uint32_t* zs) {
    lab::g_env.log.push_back(zs[3] == T4e_dstAddr ? 1u : 0u);   // next_out
    lab::g_env.log.push_back(zs[4]);                           // avail_out
    lab::g_env.log.push_back(zs[8]);                           // zalloc
    lab::g_env.log.push_back(zs[9]);                           // zfree
}
int __stdcall T4e_Init(uint32_t* zs, int wbits, uint32_t ver, uint32_t size) {
    lab::rec(0x005D0490u, nullptr, static_cast<uint32_t>(wbits), ver, size);
    LogStream(zs);
    const uint32_t r = lab::ret32();
    return r % 6u == 0u ? -2 : 0;
}
int __stdcall T4e_Inflate(uint32_t* zs, uint32_t flush) {
    lab::rec(0x005D05A0u, nullptr, flush);
    LogStream(zs);
    lab::g_env.log.push_back(zs[1]);                                              // avail_in
    lab::g_env.log.push_back(zs[0] == T4e_lastBuf ? 1u : 0u);                     // next_in is the read buffer
    const uint8_t* p = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(zs[0]));
    for (uint32_t i = 0; i < T4e_wrote && i < zs[1]; ++i) lab::g_env.log.push_back(p[i]);
    const uint32_t r = lab::ret32();
    zs[4] = (r & 1u) ? 0u : (r >> 8) & 0xFFu;
    static const int res[6] = {0, 1, -5, -3, 2, -5};
    return res[(r >> 3) % 6u];
}
uint32_t __stdcall T4e_End(uint32_t* zs) {
    lab::rec(0x005D0440u, nullptr);
    LogStream(zs);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B4E20, 278, FUN_005b4e20) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B4E20;
    lab::CallMocks cm;
    cm.mock(0x005D0490, (void*)&T4e_Init);
    cm.mock(0x005D05A0, (void*)&T4e_Inflate);
    cm.mock(0x005D0440, (void*)&T4e_End);
    cm.sites({0x005B4E81, 0x005B4ED8, 0x005B4EEA});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT fvt;
    fvt.set(5, (void*)&T4e_Read);
    lab::Scene sc;
    sc.add(T4e_this, sizeof T4e_this);
    sc.add(T4e_file, sizeof T4e_file);
    sc.add(T4e_hdr, sizeof T4e_hdr);
    sc.add(T4e_dst, sizeof T4e_dst);
    T4e_dstAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T4e_dst));
    static const uint32_t sizes[] = {0, 1, 5, 0x1FFFF, 0x20000, 0x20001, 0x40010, 0x40000, 77};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, T4e_this, sizeof T4e_this);
        lab::fill(c.rng, T4e_file, sizeof T4e_file);
        lab::fill(c.rng, T4e_hdr, sizeof T4e_hdr);
        lab::fill(c.rng, T4e_dst, sizeof T4e_dst);
        lab::putp(T4e_file, 0, fvt.slot);
        lab::putp(T4e_this, 0x15, T4e_file);
        const uint32_t m = c.rng.below(8);
        const uint16_t method = m == 0 ? 0 : (m == 1 ? static_cast<uint16_t>(1 + c.rng.below(20)) : 8);
        std::memcpy(T4e_hdr + 4, &method, 2);
        lab::put32(T4e_hdr, 0xE, sizes[c.rng.below(sizeof sizes / sizeof sizes[0])]);
        const uint32_t dstSize = c.rng.below(0x100);
        const uint32_t unused = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(T4e_this, T4e_hdr, T4e_dst, unused, dstSize); }, [&] { return h2::impl::FUN_005b4e20(T4e_this, nullptr, T4e_hdr, T4e_dst, unused, dstSize); });
    }
}
