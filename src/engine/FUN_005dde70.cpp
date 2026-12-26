// FUN_005dde70 -- 0x005DDE70 -- scriptengine.cpp: a case-insensitive character-sequence search on a {begin, end} byte range: basic_string::find(const char* pat, size_t pos, size_t len) style.
//
//   uint32_t __thiscall FUN_005dde70(Range* this, const char* pat, uint32_t pos, uint32_t len);   // RET 12; ECX = this is read first (`mov esi,[ecx]`)
//
//   begin = this[0], end = this[1];   if (pos + len > end - begin  (unsigned)) return -1;
//   it = begin + pos ; patEnd = pat + len ;
//   if (it != end && pat != patEnd) {                              // an empty pattern or an empty range "finds" it at once (returned as an index, or -1 when it == end)
//       if (pat + 1 == patEnd) { single character: it = first position from `it` with eq(*it, *pat) (or end) }
//       else loop {                                                // std::search with the 0x005B2340 comparator
//           it = first position from `it` with eq(*it, *pat) (the original then calls the comparator ONCE MORE on that same position: the second scan below);
//           q = it + 1 ; p = pat + 1 ; if (q == end) { it = end; break; }
//           while (eq(*q, *p)) { if (++p == patEnd) goto found(it) ; if (++q == end) { it = end; goto found; } }
//           it = it + 1 ; if (it == end) goto found ; continue;        // mismatch: restart one position later
//       }
//   }
//   found: return (it == this[1]) ? -1 : it - this[0];       (both re-read from the object, as the original does)
//
// 0x005B2340 (the comparator) is a TRUE register-convention function: CL = the text character, DL = the pattern character (only the low bytes are set by the original, `mov dl,[ebx] ; mov cl,[esi]`),
// it lower-cases both (A..Z -> +0x20) and returns AL = 1 when equal (EAX = 0 / 1, `xor eax,eax ; setz al`). No stack arguments, EAX only used as `test al,al`. It is called through a naked thunk that loads
// ECX / EDX (EDX live: set only for this call, nothing keeps EDX across it); the original never reads ECX / EDX after the call.
// pad 0x005DDF2E (2 bytes `mov edi,edi`, alignment of the loop head at 0x005DDF30: executed in the original on the fall-through, skipped here).
// Convention: __thiscall RET 12; EAX = the index or 0xFFFFFFFF on every path (a full dword: `mov eax,esi` / `or eax,-1`).
// Verified in the function lab (tests/lab/FUN_005dde70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// 0x005B2340 with CL = text character, DL = pattern character; returns its AL (the callee writes all of EAX with 0 / 1).
__declspec(naked) uint32_t __stdcall FUN_005dde70_Eq(uintptr_t /*fn*/, uint32_t /*cl*/, uint32_t /*dl*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call eax
        ret  12
    }
}
inline bool Eq(const uint8_t* text, const uint8_t* pat) {
    return (FUN_005dde70_Eq(h2::resolveCall(0x005B2340), *text, *pat) & 0xFFu) != 0;
}
} // namespace

uint32_t __fastcall FUN_005dde70(void* self, void* /*edx*/, const uint8_t* pat, uint32_t pos, uint32_t len) {
    const uint8_t* begin = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)));
    const uint8_t* end = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 4)));
    if (pos + len > static_cast<uint32_t>(end - begin)) return 0xFFFFFFFFu;
    const uint8_t* const patEnd = pat + len;
    const uint8_t* it = begin + pos;
    if (it != end && pat != patEnd) {
        if (pat + 1 == patEnd) {
            // one-character pattern
            while (!Eq(it, pat)) {
                if (++it == end) break;
            }
        } else {
            for (;;) {
                // first position whose character equals the pattern's first one
                bool hit = false;
                while (true) {
                    if (Eq(it, pat)) { hit = true; break; }
                    if (++it == end) break;
                }
                if (!hit) { it = end; break; }
                // the original scans once more from the same position (second comparator call on it)
                hit = false;
                while (true) {
                    if (Eq(it, pat)) { hit = true; break; }
                    if (++it == end) break;
                }
                if (!hit) { it = end; break; }
                const uint8_t* p = pat + 1;
                const uint8_t* q = it + 1;
                if (q == end) { it = end; break; }
                bool matched = false;
                bool atEnd = false;
                if (Eq(q, p)) {
                    for (;;) {
                        if (++p == patEnd) { matched = true; break; }
                        if (++q == end) { atEnd = true; break; }
                        if (!Eq(q, p)) break;
                    }
                }
                if (matched) break;                 // the whole pattern matched at `it`
                if (atEnd) { it = end; break; }     // the text ran out inside a partial match
                ++it;                               // mismatch: restart one position later
                if (it == end) break;
            }
        }
    }
    if (reinterpret_cast<uintptr_t>(it) == h2::rd<uint32_t>(self, 4)) return 0xFFFFFFFFu;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(it)) - h2::rd<uint32_t>(self, 0);
}

} // namespace h2::impl
