// FUN_00403060 -- 0x00403060 -- crash-report source dump (startup.cpp, _ps2 build directory; caller 0x0040298A in FUN_00402950): prints the source lines around a code address.
//   1. 0x00402A40("----- Function dump ----") (the log printf: `mov eax,[0x006A5850] ; jmp eax`, __cdecl variadic), 0x00402A50() (no args).
//   2. line = SymGetLineFromAddr([0x006A584C] hProcess, addr, &disp, &IMAGEHLP_LINE{0x14}) through the .bss function pointer [0x006A5418] (__stdcall, 4 args); 0 -> return 0.
//      first = line - n (1 when n > line), last = line + n. h = CreateFileA(FileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, 0).
//   3. When that fails: the line info of this very function (address 0x00403122) gives the build's source path; the part after its second-to-last '/' or '\' is appended to
//      GetModuleFileNameA([0x006A5378]) cut at its last separator (0x00402A10) + "\Source", and opened the same way (0 when the path has fewer than two separators: then EAX = the
//      path's first character zero-extended, the last one the scan loaded; -1 when the second open fails).
//   4. size = GetFileSize(h, 0) (-1 -> tail call with EAX = -1, the file is NOT closed); buf = HeapAlloc(GetProcessHeap(), 0, size) (0 -> close); ReadFile(h, buf, size, &read, 0)
//      (0 -> free); skip first-1 lines (strchr 0x005A0ED0, __cdecl, '\n'; null -> free); print "%s (line %d to %d):\n" (FileName, first, last); skip one '\r'; then for each line up to
//      `last` (null strchr -> free): len = up to the '\r' / '\n'; wsprintfA(fmtbuf, line == current ? "%%.%ds    <<-----" : "%%.%ds", len); 0x00402A40(fmtbuf, text).
//      HeapFree(GetProcessHeap(), 0, buf); CloseHandle(h).
//   5. Tail jump to 0x00402C70 (`jmp`, a plain-RET function without stack arguments: done as a call, rule (k): target takes no stack args) entered with the EAX the original has there
//      (CloseHandle's result, or -1 from GetFileSize) through the naked preload thunk FUN_00403060_Tail: 0x00402C70 leaves EAX untouched unless its counter reaches 0.
//
//   uint32_t __fastcall FUN_00403060(uint32_t addr /*ecx_in*/, uint32_t n /*edx_in*/);   // TRUE REGISTER CONVENTION: ECX = the code address, EDX = the number of context lines; plain RET
//   EAX: 0 / FileName[0] / -1 on the early returns (above), else 0x00402C70's EAX.
//   Frame: the original's 0x14C-byte frame is mirrored by one local array `fr` indexed with the original's ESP offsets minus 0x10 (IMAGEHLP_LINE at +0x24, the second one at +0x38, the
//   module path buffer at +0x58 (0x104 bytes, to the frame end), the wsprintfA buffer at +0x38 (0x124 bytes of room, as in the original); R2).
//   String ops: the original's inline `repne scasb` / `rep movsd` / byte-copy loops are strlen / byte copies here (same bytes read and written).
// Globals: [0x006A5418] (SymGetLineFromAddr pointer), [0x006A584C] (hProcess), [0x006A5378] (hModule), each read where the original reads it; the IAT slots (.rdata) are read at each call.
// Verified in the function lab (tests/lab/FUN_00403060.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uintptr_t FUN_00403060_tgt = 0;
void __cdecl FUN_00403060_Store(uintptr_t a) { FUN_00403060_tgt = h2::resolveCall(a); }
// __stdcall(eax): 0x00402C70() entered with EAX = eax (the original's EAX at its `jmp 0x00402C70`); returns 0x00402C70's EAX.
__declspec(naked) uint32_t __stdcall FUN_00403060_Tail(uint32_t /*eax*/) {
    __asm {
        push 0x00402C70
        call FUN_00403060_Store
        add  esp, 4
        mov  eax, dword ptr [esp + 4]
        call dword ptr [FUN_00403060_tgt]
        ret  4
    }
}
inline uint32_t FUN_00403060_Api(uintptr_t iat) { return h2::g<uint32_t>(iat); }
} // namespace

uint32_t __fastcall FUN_00403060(uint32_t addr /*ecx_in*/, uint32_t n /*edx_in*/) {
    uint8_t fr[0x14C];                                       // fr[k] = the original's [esp + 0x10 + k]
    auto at = [&](uint32_t off) -> uint8_t* { return fr + (off - 0x10); };
    auto d = [&](uint32_t off) -> uint32_t& { return *reinterpret_cast<uint32_t*>(at(off)); };
    h2::callCdecl<uint32_t>(0x00402A40, 0x00680BF4u);
    h2::callCdecl<uint32_t>(0x00402A50);
    d(0x24) = 0; d(0x28) = 0; d(0x2C) = 0; d(0x30) = 0; d(0x34) = 0;
    d(0x24) = 0x14;
    {
        const uint32_t hProc = h2::g<uint32_t>(0x006A584C);          // read before the function pointer, as the original does
        if (h2::callStd<uint32_t>(h2::g<uint32_t>(0x006A5418), hProc, addr, at(0x20), at(0x24)) == 0) return 0;
    }
    const uint32_t line = d(0x2C);
    d(0x1C) = n > line ? 1u : line - n;
    d(0x14) = line + n;
    uint32_t h = h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B1A0), d(0x30), 0x80000000u, 1u, 0u, 3u, 0x08000000u, 0u);
    if (h == 0xFFFFFFFFu) {
        d(0x38) = 0; d(0x3C) = 0; d(0x40) = 0; d(0x44) = 0; d(0x48) = 0;
        d(0x38) = 0x14;
        d(0x10) = 0;
        d(0x10) = 0x00403122u;
        const uint32_t hProc = h2::g<uint32_t>(0x006A584C);
        if (h2::callStd<uint32_t>(h2::g<uint32_t>(0x006A5418), hProc, d(0x10), at(0x18), at(0x38)) == 0) return 0;
        const char* const path = reinterpret_cast<const char*>(static_cast<uintptr_t>(d(0x44)));
        const char* p = path + std::strlen(path);
        uint32_t seps = 2;
        uint8_t last = 0;
        for (;;) {
            if (p < path) return last;                       // fewer than two separators: EAX = the last character loaded
            last = static_cast<uint8_t>(*p);
            if (last == '/' || last == '\\') --seps;
            --p;
            if (seps == 0) break;
        }
        const char* const tail = p + 1;
        h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B194), h2::g<uint32_t>(0x006A5378), at(0x58), 0x104u);
        char* const dst = reinterpret_cast<char*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00402A10, at(0x58))));
        {
            const char* s = reinterpret_cast<const char*>(0x00680BECu);      // "\Source"
            char* o = dst;
            char ch;
            do { ch = *s++; *o++ = ch; } while (ch);
        }
        const size_t tl = std::strlen(tail) + 1;
        std::memcpy(dst + std::strlen(dst), tail, tl);
        h = h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B1A0), at(0x58), 0x80000000u, 1u, 0u, 3u, 0x08000000u, 0u);
        if (h == 0xFFFFFFFFu) return h;
    }
    const uint32_t size = h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B04C), h, 0u);
    if (size == 0xFFFFFFFFu) return FUN_00403060_Tail(size);
    const uint32_t heap = h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B048));
    const uint32_t buf = h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B044), heap, 0u, size);
    d(0x10) = buf;
    if (buf != 0) {
        if (h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B03C), h, buf, size, at(0x18), 0u) != 0) {
            const char* s = reinterpret_cast<const char*>(static_cast<uintptr_t>(buf));
            const uint32_t first = d(0x1C);
            uint32_t k = 1;
            bool ok = true;
            for (; k < first; ++k) {
                s = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x005A0ED0, s, 0x0Au)));
                if (!s) { ok = false; break; }
                ++s;
            }
            if (ok) {
                h2::callCdecl<uint32_t>(0x00402A40, 0x00680BD4u, d(0x30), first, d(0x14));
                if (*s == '\r') ++s;
                while (k <= d(0x14)) {
                    const char* const nl = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callCdecl<uint32_t>(0x005A0ED0, s, 0x0Au)));
                    if (!nl) break;
                    const char* end = nl;
                    if (nl[-1] == '\r') end = nl - 1;
                    const uint32_t len = static_cast<uint32_t>(end - s);
                    h2::callCdecl<uint32_t>(FUN_00403060_Api(0x0063B270), at(0x38), k == d(0x2C) ? 0x00680BC0u : 0x00680BB8u, len);
                    h2::callCdecl<uint32_t>(0x00402A40, at(0x38), s);
                    ++k;
                    s = nl + 1;
                }
            }
        }
        const uint32_t heap2 = h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B048));
        h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B038), heap2, 0u, d(0x10));
    }
    return FUN_00403060_Tail(h2::callStd<uint32_t>(FUN_00403060_Api(0x0063B1A4), h));
}

} // namespace h2::impl
