// FUN_005b1cc0 -- 0x005B1CC0 -- ccom.cpp: stores a keyed record in the shared-value pool of a CCom object: finds an existing record with the same key (case-insensitive), reuses it when it has the right size,
// otherwise appends a new record (compacting the pool first when it does not fit), then copies the caller's descriptor into the record.
//
//   uint32_t __thiscall FUN_005b1cc0(void* this, void* desc);   // RET 4
//   this: [+4] pool capacity, [+8] pool base, [+0xC] bytes used.   Records in the pool: { dword size, byte valid, dword keyLen, ... } = the descriptor copied to rec+5; a record is size bytes long.
//   desc: [+0] key length (0 = take strlen(name) + 1), [+8] payload size, [+0xC..] the key (NUL-terminated name), then the payload.
//   need = [desc+8] + 0x11 + [desc+0] (the ORIGINAL [desc+0], also when it is 0);   len = [desc+0] ? [desc+0] : strlen(desc+0xC) + 1;
//   scan the records from offset 0 while offset < used:   rec = base + offset;  offset += [rec];
//       if (rec.valid && [rec+5] == len && memicmp(desc+0xC, rec+0x11, len) == 0) { if ([rec] == need) { reuse rec } else rec.valid = 0;  break }      // memicmp: 0x00619100, cdecl, 3 args
//   if (used + need > capacity) {                                                      // compact: move the valid records down (0x005A1EF0 = memmove, cdecl, 3 args: dst, src, size), used = the packed size
//       if (capacity < packed + need) { h = [0x006A8C88]; return h ? h() : INT3 -> 0 }   // the null-handler pattern: the code after the INT3 is live (the function returns, EAX = 0)
//   }
//   rec = base + used;  used += need;  [rec] = need;  rec.valid = 1;                  // append
//   reuse / append: copy (need - 5) bytes from desc to rec+5 (rep movsd need/4.., rep movsb the rest)
// EAX AT THE RET (full dword): reuse of an existing record: 0 (memicmp's result); append: the NEW used size (`add eax,ecx` in the original); handler path: the handler's EAX (entered with EAX = the handler pointer,
// preloaded thunk; the lab mock is a pass-through); INT3 path: 0. Convention: ECX = this (moved to EBX first), one stack argument, RET 4; callers FUN_005b1bc0 (0x005B1C28) and FUN_005b1c50 (0x005B1CAE).
// pad 0x005B1D5B(1 byte `nop`) + 0x005B1D5C(4 bytes `lea esp,[esp]`): skipped (alignment before the compaction loop head). The compaction loop and the scan are C++ loops; the original's `repne scasb` is a strlen.
// The handler is called from a thunk, not with this function's live frame: it is a plain void function of the script engine (no argument), as in FUN_005b0620's siblings.
// cov_waiver: the code after the INT3 at 0x005B1DAE (the epilogue +0xEF..) is reached only after the trap (the coverage tracer records nothing after a resumed INT3); the lab drives it with a resuming vectored handler (both sides).
// Verified in the function lab (tests/lab/FUN_005b1cc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// call eax with EAX = the handler pointer (mov eax,[global] ; call eax): the handler may return without writing EAX, which is then our EAX.
__declspec(naked) uint32_t __stdcall F1cc0_CallHandler(uint32_t /*h*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        call eax
        ret  4
    }
}
inline uint8_t* F1cc0_P(uint32_t a) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall FUN_005b1cc0(void* self, void* /*edx*/, void* descv) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    uint8_t* const desc = static_cast<uint8_t*>(descv);
    uint32_t len = rd<uint32_t>(desc, 0);
    const uint32_t need = rd<uint32_t>(desc, 8) + 0x11u + len;
    if (len == 0u) {
        uint32_t n = 0;
        while (desc[0xC + n] != 0) ++n;
        len = n + 1u;
    }
    uint8_t* rec = nullptr;
    bool reuse = false;
    uint32_t result = 0;
    uint32_t off = 0;
    if (rd<uint32_t>(s, 0xC) != 0u) {
        do {
            uint8_t* const base = F1cc0_P(rd<uint32_t>(s, 8));
            const uint32_t size = rd<uint32_t>(base, off);
            const uint8_t valid = base[off + 4];
            uint8_t* const entry = base + off;
            off += size;
            if (valid != 0 && rd<uint32_t>(entry, 5) == len) {
                result = callCdecl<uint32_t>(0x00619100, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(desc + 0xC)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry + 0x11)), len);
                if (result == 0u) {
                    if (entry != nullptr) {
                        if (rd<uint32_t>(entry, 0) == need) { rec = entry; reuse = true; }
                        else entry[4] = 0;
                    }
                    break;
                }
            }
        } while (off < rd<uint32_t>(s, 0xC));
    }
    if (!reuse) {
        if (rd<uint32_t>(s, 0xC) + need > rd<uint32_t>(s, 4)) {
            uint32_t i = 0, dst = 0;
            if (rd<uint32_t>(s, 0xC) != 0u) {
                do {
                    uint8_t* const base = F1cc0_P(rd<uint32_t>(s, 8));
                    const uint32_t size = rd<uint32_t>(base, i);
                    uint8_t* const entry = base + i;
                    i += size;
                    if (entry[4] != 0) {
                        uint8_t* const d = base + dst;
                        dst += size;
                        if (i != dst) callCdecl<uint32_t>(0x005A1EF0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(d)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry)), size);
                    }
                } while (i < rd<uint32_t>(s, 0xC));
            }
            wr<uint32_t>(s, 0xC, dst);
            if (dst + need > rd<uint32_t>(s, 4)) {
                const uint32_t h = h2::g<uint32_t>(0x006A8C88);
                if (h != 0u) return F1cc0_CallHandler(h);
                __debugbreak();                                  // the code after the INT3 is live: the original returns at once with EAX = 0
                return 0u;
            }
        }
        const uint32_t used = rd<uint32_t>(s, 0xC);
        rec = F1cc0_P(rd<uint32_t>(s, 8)) + used;
        result = used + need;
        wr<uint32_t>(s, 0xC, result);
        wr<uint32_t>(rec, 0, need);
        rec[4] = 1;
    }
    const uint32_t n = need - 5u;
    uint8_t* dp = rec + 5;
    const uint8_t* sp = desc;
    for (uint32_t k = n >> 2; k != 0; --k) { wr<uint32_t>(dp, 0, rd<uint32_t>(sp, 0)); dp += 4; sp += 4; }
    for (uint32_t k = n & 3u; k != 0; --k) *dp++ = *sp++;
    return result;
}

} // namespace h2::impl
