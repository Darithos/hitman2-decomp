// FUN_005b6b80 -- 0x005B6B80 (iozip.cpp) -- compresses a block of n bytes into the object's buffer. The object (this) is
// {byte owned-flag 0 = allocated / 1 = caller's buffer, buf at +1, size at +5, n at +9, level at +0x0D, stored-flag dword at +0x11} (unaligned).
// An old allocated buffer is freed first (g_pSysMem->vf3(buf), or free 0x005A0D12 without a g_pSysMem). The buffer is the caller's (ext, flag 1)
// or a new one of n + 9 bytes (g_pSysMem->vf1, or malloc 0x005A0D7B(size & 0x1FFFFFFF); flag 0; the capacity becomes n + 9). Header: dword 0 = n,
// dword 4 = total size, byte 8 = stored flag. deflateInit_(&zs, level, "1.1.3", 0x38) (0x005CF090); on failure return its result with AL = 0.
// Then deflate(&zs, Z_FINISH) (0x005CF330) into a 16 KB stack buffer, copying each chunk to buf + 9 + offset (the first chunk without its 2-byte
// zlib header) until it returns 1 (Z_STREAM_END); when the output would grow past n the data is stored raw instead (the engine's null handler is
// called first when n + 9 exceeds the capacity), the stored flag set. Finally deflateEnd(&zs) (0x005CF680), size += 9, the header written.
//
//   uint32_t __thiscall FUN_005b6b80(ZipBlock* this, const uint8_t* src, uint32_t n, uint8_t* ext, uint32_t cap);   // RET 0x10
//
// EAX at return: (buf & 0xFFFFFF00) | 1 (`mov eax,[ebp+1] ... mov al,1`), or deflateInit_'s result with AL = 0 (`xor al,al`).
// Globals: g_pSysMem 0x006A8C58 (read through the .rdata cell 0x006643CC, twice: free and allocate paths) and the null handler 0x006A8C88 (through
// 0x006643D4), both declared in the lab test. g_pSysMem's slots: 3 (+0xC) free(ptr) and 1 (+4) alloc(size), one argument each (receiver ZSysMem).
// The null handler is called through a naked thunk with EAX = the handler pointer (as the original's `call eax`); INT3 when it is 0 (the original
// then goes on with the raw copy: driven in the lab through a vectored handler that resumes after the breakpoint). The original stores n + 9 into its own `cap` argument slot (writes own arg slot, RET 0x10
// callee-pop). Frame: the original reserves 0x4040 bytes (_chkstk 0x005A1750): z_stream at [esp+0x18], the 0x4000-byte output buffer at
// [esp+0x50] (deflate may write avail_out = 0x4000 bytes: ours has the full 0x4000). zlib calls are __stdcall (RET 0x10 / 8 / 4); malloc / free
// are __cdecl, 1 argument.
// Verified in the function lab (tests/lab/FUN_005b6b80.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) void __cdecl Uic6b80CallHandler(uint32_t /*h*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        call eax
        ret
    }
}
// g_pSysMem->vf1(size) entered with EAX = 0 as in the original (callee-EAX rule: the new buffer pointer reaches EAX at the RET).
__declspec(naked) uint32_t __cdecl Uic6b80AllocEax0(void* /*sysmem*/, uint32_t /*size*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        xor  eax, eax
        push dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 4]
        ret
    }
}
inline void* Uic6b80SysMem() { return reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC)))); }
struct Uic6b80ZStream {                     // zlib 1.1.3 z_stream, 0x38 bytes
    uint32_t next_in, avail_in, total_in, next_out, avail_out, total_out, msg, state, zalloc, zfree, opaque, data_type, adler, reserved;
};
} // namespace

uint32_t __fastcall FUN_005b6b80(void* self, void* /*edx*/, const uint8_t* src, uint32_t n, uint8_t* ext, uint32_t cap) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    const uint32_t old = h2::rd<uint32_t>(s, 1);
    if (old != 0) {
        if (h2::rd<uint8_t>(s, 0) == 0) {
            void* const sm = Uic6b80SysMem();
            if (sm != nullptr) h2::vcall<uint32_t>(sm, 3, old);
            else h2::callCdecl<uint32_t>(0x005A0D12, old);
        }
        h2::wr<uint32_t>(s, 1, 0);
        h2::wr<uint32_t>(s, 5, 0);
        h2::wr<uint32_t>(s, 9, 0);
        h2::wr<uint32_t>(s, 0x11, 0);
    }
    h2::wr<uint32_t>(s, 0x11, 0);
    h2::wr<uint32_t>(s, 9, n);
    h2::wr<uint32_t>(s, 5, 0);
    uint32_t skip = 2;
    if (ext != nullptr) {
        h2::wr<uint32_t>(s, 1, (uint32_t)(uintptr_t)ext);
        h2::wr<uint8_t>(s, 0, 1);
    } else {
        void* const sm = Uic6b80SysMem();
        const uint32_t need = n + 9;
        const uint32_t p = sm != nullptr ? Uic6b80AllocEax0(sm, need) : h2::callCdecl<uint32_t>(0x005A0D7B, need & 0x1FFFFFFFu);
        h2::wr<uint32_t>(s, 1, p);
        h2::wr<uint8_t>(s, 0, 0);
        cap = need;
    }
    h2::wr<uint32_t>(h2::rdp(s, 1), 0, n);
    Uic6b80ZStream zs;
    zs.zalloc = 0;
    zs.zfree = 0;
    zs.next_in = (uint32_t)(uintptr_t)src;
    zs.avail_in = n;
    uint32_t off = 9;
    const int init = h2::callStd<int>(0x005CF090, &zs, h2::rd<uint32_t>(s, 0xD), h2::gaddr(0x00699A9C), 0x38u);   // deflateInit_
    if (init != 0) return (uint32_t)init & 0xFFFFFF00u;

    uint8_t out[0x4000];
    for (;;) {
        zs.next_out = (uint32_t)(uintptr_t)out;
        zs.avail_out = 0x4000;
        const int r = h2::callStd<int>(0x005CF330, &zs, 4u);                // deflate(Z_FINISH)
        const uint32_t chunk = 0x4000u - zs.avail_out - skip;
        const uint32_t total = h2::rd<uint32_t>(s, 5) + chunk;
        h2::wr<uint32_t>(s, 5, total);
        if ((int32_t)total > (int32_t)n) {                                  // compressed is bigger: store raw
            if (n + 9 > cap) {
                const uint32_t h = h2::g<uint32_t>(h2::g<uint32_t>(0x006643D4));
                if (h != 0) Uic6b80CallHandler(h);
                else __debugbreak();
            }
            memcpy(static_cast<uint8_t*>(h2::rdp(s, 1)) + 9, src, n);
            h2::wr<uint32_t>(s, 5, n);
            h2::wr<uint32_t>(s, 0x11, 1);
            break;
        }
        memcpy(static_cast<uint8_t*>(h2::rdp(s, 1)) + off, out + skip, chunk);
        off += chunk;
        skip = 0;
        if (r == 1) break;
    }
    h2::callStd<uint32_t>(0x005CF680, &zs);                                 // deflateEnd
    const uint32_t size = h2::rd<uint32_t>(s, 5) + 9;
    void* const hdr = h2::rdp(s, 1);
    h2::wr<uint32_t>(s, 5, size);
    h2::wr<uint32_t>(hdr, 4, size);
    uint8_t* const b = static_cast<uint8_t*>(h2::rdp(s, 1));
    h2::wr<uint8_t>(b, 8, h2::rd<uint8_t>(s, 0x11));
    return ((uint32_t)(uintptr_t)b & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
