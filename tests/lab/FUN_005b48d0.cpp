// Differential test: FUN_005b48d0 (0x005B48D0, __thiscall(hdr, src), RET 8) against the original code. `this` is a 0x40-byte block ([+0x11] file handle, [+0x15] file object with a mock vtable: slot 6 = write(buf, count,
// handle), 3 stack args; [+0x1D] the deflate level). The three zlib entry points are mocked at their call sites (deflateInit_ 0x005CF090 RET 16, deflate 0x005CF330 RET 8, deflateEnd 0x005CF680 RET 4, all stdcall);
// 0x005A1750 (_chkstk) is NOT mocked. The z_stream and the 16 KB output buffer live on the original's stack, so the mocks log the deterministic stream fields (next_in, avail_in, zalloc, zfree, avail_out), write a scripted
// number of bytes (0..39) into next_out and set avail_out, and the write mock logs the offset of its buffer into that output (0 or the 2-byte zlib header skip) and the bytes. deflate returns Z_OK / Z_BUF_ERROR until a scripted
// call (0..2) and Z_STREAM_END after (rule (z): the loop only ends through that result). The system log object (global 0x006A8C5C, logger with a cdecl slot 13) receives the short-write messages.
// Cases: method 0 / 8 / other, short / exact / long writes, init failing, 1..3 chunks, header bytes written 0 / 1 / 2 / more (count wraps for the first chunk when fewer than 2 bytes come out).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b48d0.cpp"

namespace {
alignas(16) uint8_t T48_this[0x40], T48_file[0x20], T48_hdr[0x20], T48_src[0x40], T48_logger[0x20];
uint32_t T48_calls = 0, T48_limit = 0, T48_lastOut = 0, T48_wrote = 0, T48_srcAddr = 0;
uint32_t __fastcall T48_Write(void* self, void*, uint32_t buf, uint32_t count, uint32_t handle) {
    if (buf == T48_srcAddr) {
        lab::rec(0x1006u, self, 1u, count, handle);
    } else {
        const uint32_t skip = buf - T48_lastOut;
        lab::rec(0x1006u, self, 0x100u + skip, count, handle);
        const uint32_t valid = T48_wrote > skip ? T48_wrote - skip : 0u;
        for (uint32_t i = 0; i < count && i < 16u && i < valid; ++i) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(buf))[i]);
    }
    const uint32_t r = lab::ret32() % 3u;
    return r == 0 ? count - 1 : (r == 1 ? count : count + 2);
}
void LogStream(const uint32_t* zs) {
    lab::g_env.log.push_back(zs[0]);   // next_in (test memory)
    lab::g_env.log.push_back(zs[1]);   // avail_in
    lab::g_env.log.push_back(zs[8]);   // zalloc
    lab::g_env.log.push_back(zs[9]);   // zfree
}
int __stdcall T48_Init(uint32_t* zs, uint32_t level, uint32_t ver, uint32_t size) {
    lab::rec(0x005CF090u, nullptr, level, ver, size);
    LogStream(zs);
    return lab::ret32() % 5u == 0u ? -2 : 0;
}
int __stdcall T48_Deflate(uint32_t* zs, uint32_t flush) {
    lab::rec(0x005CF330u, nullptr, flush);
    lab::g_env.log.push_back(zs[4]);                   // avail_out on entry
    const uint32_t n = lab::ret32() % 40u;
    T48_lastOut = zs[3];
    T48_wrote = n;
    for (uint32_t i = 0; i < n; ++i) reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(zs[3]))[i] = static_cast<uint8_t>(lab::ret32());
    zs[4] = 0x4000u - n;
    const uint32_t idx = T48_calls++;
    return idx >= T48_limit ? 1 : ((lab::ret32() & 1u) ? 0 : -5);
}
uint32_t __stdcall T48_End(uint32_t* zs) {
    lab::rec(0x005CF680u, nullptr);
    (void)zs;
    return lab::ret32();
}
uint32_t __cdecl T48_H13(uint32_t self, uint32_t fmt) { lab::rec(13u, nullptr, self, fmt); return lab::ret32(); }
__declspec(naked) void T48_M13() { __asm { push dword ptr [esp + 8]
                                          push dword ptr [esp + 8]
                                          call T48_H13
                                          add  esp, 8
                                          ret } }
} // namespace

LAB_TEST(0x005B48D0, 316, FUN_005b48d0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005B48D0;
    lab::CallMocks cm;
    cm.mock(0x005CF090, (void*)&T48_Init);
    cm.mock(0x005CF330, (void*)&T48_Deflate);
    cm.mock(0x005CF680, (void*)&T48_End);
    cm.sites({0x005B492C, 0x005B4958, 0x005B498A, 0x005B49B5});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT fvt, lvt;
    fvt.set(6, (void*)&T48_Write);
    lvt.set(13, (void*)&T48_M13);
    lab::Scene sc;
    sc.add(T48_this, sizeof T48_this);
    sc.add(T48_file, sizeof T48_file);
    sc.add(T48_hdr, sizeof T48_hdr);
    sc.add(T48_src, sizeof T48_src);
    sc.add(T48_logger, sizeof T48_logger);
    sc.globalPtr(0x006A8C5C, T48_logger, 0);
    T48_srcAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T48_src));
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, T48_this, sizeof T48_this);
        lab::fill(c.rng, T48_file, sizeof T48_file);
        lab::fill(c.rng, T48_hdr, sizeof T48_hdr);
        lab::fill(c.rng, T48_src, sizeof T48_src);
        lab::fill(c.rng, T48_logger, sizeof T48_logger);
        lab::putp(T48_file, 0, fvt.slot);
        lab::putp(T48_logger, 0, lvt.slot);
        sc.globalPtr(0x006A8C5C, T48_logger, 0);
        lab::putp(T48_this, 0x15, T48_file);
        const uint32_t m = c.rng.below(8);
        const uint16_t method = m == 0 ? 0 : (m == 1 ? static_cast<uint16_t>(1 + c.rng.below(20)) : 8);
        std::memcpy(T48_hdr + 6, &method, 2);
        lab::put32(T48_hdr, 0x14, c.rng.below(5) == 0 ? 0u : c.rng.below(0x200));
        T48_limit = c.rng.below(3);
        lab::Both(c, sc, c.rng.u32(), [&] { T48_calls = 0; return original(T48_this, T48_hdr, T48_src); }, [&] { T48_calls = 0; return h2::impl::FUN_005b48d0(T48_this, nullptr, T48_hdr, T48_src); });
    }
}
