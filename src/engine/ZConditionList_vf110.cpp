// ZConditionList vtable slot 110 -- 0x0046E5A0 -- load a condition list from a property stream: create the entry list on demand, run the base load, read the two stream records (an int at
// +0x20 and a length-prefixed blob handed to 0x0046D5D0), clear the loaded entries and build the two lookup arrays [0x5A] / [0x5E] from the entries.
//
//   uint32_t __thiscall ZConditionList_vf110(ZConditionList* this, void* stream);        // RET 4; EAX = the result of 0x005BF900(stream), see below
//   fields (packed): [0x18] -> entry list object (virtual iterator), [0x20] int, [0x56] count, [0x5A] -> 16-byte records, [0x5E] -> pointer array
//
//   if ([0x18] == 0) { p = cdecl 0x004DFA10(0x1C);  h = p ? callThis(0x005ADE50, p, 0x40, 9) : 0;  [0x18] = h; }          // 5ADE50: RET 8, args (0x40, 9)
//   callThis(0x00445090, this, stream);                                                                            // base load, RET 4
//   if ((callThis(0x005BF8E0, stream) & 0xFF) == 3) {                       // record type byte (RET 0)
//        callThis(0x005C0460, stream, &L4, 1);  [0x20] = L4;                 // read 1 int into the local at +4 of the frame; [0x20] gets the value AFTER the call
//        if ((callThis(0x005BF8E0, stream) & 0xFF) == 7 && (int)(n = callThis(0x005C07E0, stream, &L0)) > 0) {   // blob: L0 = pointer to {len, data...}
//             O = { vtable 0x00648118, ptr = L0-4, ptr, end = ptr + [ptr], len = [ptr], flag 1 };  callThis(0x0046D5D0, this, &O);  callThis(0x005DE610, &O); } }
//   a = [0x18];  if (a) { a.vf18(&J);  for (it = [0x18].vf21(&J); it; it = [0x18].vf21(&J)) memset32(it + 4, 0, 9); }       // `rep stosd` x9: clear 36 bytes behind each entry (vf21 = next)
//   cnt = [0x18].vf5();  [0x56] = cnt;                                                                                // slot 5 (+0x14), no args: entry count
//   if (cnt != 0) {
//        p1 = cdecl 0x004DFA10(cnt << 4);   if (p1 != 0 && (int)cnt > 0) for (k = 0; k < cnt; ++k) [p1 + 4 + 16k] = 0;      // 16-byte records
//        [0x5A] = p1;                                                                                                  // stored BEFORE the next allocation
//        p2 = cdecl 0x004DFA10([0x56] << 2);   a = [0x18];   [0x5E] = p2;   if (a == 0) goto end(eax = p2);
//        a.vf18(&K);  item = [0x18].vf20(&K);  if (K[0] == 0) goto end(eax = item);                                     // slot 18 (+0x48) / slot 20 (+0x50), 1 arg
//        i = 0;  do { [[0x5A]+16i+8] = item;  [[0x5A]+16i+0xC] = 0;  if (&[[0x5A]+16i+4] != &L4) [[0x5A]+16i+4] = 0;    // `[0x5A]` re-read for each store
//                     [[0x5E] + 4i] = [0x5A] + 16i;  item = [0x18].vf20(&K);  ++i; } while (K[0] != 0);   goto end(eax = item);
//   }  else goto end(eax = 0);
//   end: return thiscall 0x005BF900(stream) with EAX = eax;
//
// EAX AT THE RET (callee-EAX rule, real): the original returns the result of 0x005BF900 and that routine returns WITHOUT writing EAX for a 0xFF record byte (`mov al,[edx]` only), i.e. EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry depends on the path: 0 (no entries: the count), the second allocation's result (no list object), or the last slot-20 result
// (`item`, no/last element). The call goes through a naked thunk that loads ECX = stream and EAX = that value (ZConditionList_vf110_CallEax0). The slot-5 / 18 / 20 / 21 results and 0x005C07E0 are
// full-EAX writers (tools/audit_callee_eax.py leaky=False); the other results are dead.
// String instructions: the `rep stosd` is an explicit forward dword loop through a volatile pointer. Frame: `sub esp,0x38`: L0 at +0 (blob pointer), L4 at +4 (int; its ADDRESS is compared
// with a record slot: never equal for a real record), K iterator at +8, J iterator at +0x14 (12 bytes each), the blob view O at +0x20 (0x18 bytes: vtable, begin, begin, end, len, flag byte).
// Not driven (the original would crash too): [0x18] == 0 after the creation path (the original loads the vtable of a null list) and a null record block with entries to store -- the first is traced on the
// ORIGINAL alone with a vectored handler that supplies a vtable, see the test. The MSVC exception frame (push -1 / handler 0x0062DA33 / fs:[0], state byte) is not reproduced.
// Unchecked by the lab: the real helpers (mocked), the real list object.
// Verified in the function lab (tests/lab/ZConditionList_vf110.cpp). Not hooked into the game.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }

struct CondFrame {
    uint32_t L0;        // 0x00
    uint32_t L4;        // 0x04
    uint32_t K[3];      // 0x08
    uint32_t J[3];      // 0x14
    uint32_t O[6];      // 0x20 .. 0x38
};
static_assert(sizeof(CondFrame) == 0x38, "frame must be the original's 0x38 bytes");

// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZConditionList_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZConditionList_vf110(void* self, void* /*edx*/, void* stream) {
    CondFrame f;
    const uint32_t me = A(self);
    const uint32_t st = A(stream);
    if (rd<uint32_t>(self, 0x18) == 0u) {
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
        uint32_t h = 0u;
        if (p != 0u) h = h2::callThis<uint32_t>(0x005ADE50, P(p), 0x40u, 9u);
        wr<uint32_t>(self, 0x18, h);
    }
    h2::callThis<uint32_t>(0x00445090, self, st);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 3u) {
        h2::callThis<uint32_t>(0x005C0460, stream, A(&f.L4), 1u);
        wr<uint32_t>(self, 0x20, f.L4);
        if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 7u) {
            const int32_t n = static_cast<int32_t>(h2::callThis<uint32_t>(0x005C07E0, stream, A(&f.L0)));
            if (n > 0) {
                f.O[1] = f.O[2] = f.O[3] = 0u;
                reinterpret_cast<uint8_t*>(f.O)[0x14] = 0u;
                f.O[0] = 0x00648118u;
                f.L0 -= 4u;
                const uint32_t len = rd<uint32_t>(P(f.L0), 0);
                f.O[1] = f.L0;
                f.O[2] = f.L0;
                f.O[4] = len;
                f.O[3] = f.L0 + len;
                reinterpret_cast<uint8_t*>(f.O)[0x14] = 1u;
                h2::callThis<uint32_t>(0x0046D5D0, self, A(f.O));
                h2::callThis<uint32_t>(0x005DE610, f.O);
            }
        }
    }
    const void* a = P(rd<uint32_t>(self, 0x18));
    if (a != nullptr) {
        h2::vcall<uint32_t>(a, 18, A(f.J));
        uint32_t it = h2::vcall<uint32_t>(P(rd<uint32_t>(self, 0x18)), 21, A(f.J));
        while (it != 0u) {
            volatile uint32_t* d = reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(it) + 4u);        // rep stosd, ECX = 9, DF clear
            for (uint32_t k = 9; k != 0; --k) *d++ = 0u;
            it = h2::vcall<uint32_t>(P(rd<uint32_t>(self, 0x18)), 21, A(f.J));
        }
    }
    const uint32_t cnt = h2::vcall<uint32_t>(P(rd<uint32_t>(self, 0x18)), 5);                                   // the list pointer is used unchecked
    wr<uint32_t>(self, 0x56, cnt);
    uint32_t eaxEnd;
    if (cnt == 0u) {
        eaxEnd = 0u;
    } else {
        const uint32_t p1 = h2::callCdecl<uint32_t>(0x004DFA10, cnt << 4);
        if (p1 != 0u && static_cast<int32_t>(cnt - 1u) >= 0) {
            volatile uint32_t* d = reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(p1) + 4u);
            for (uint32_t k = cnt; k != 0u; --k) { *d = 0u; d += 4; }
        }
        wr<uint32_t>(self, 0x5A, p1);
        const uint32_t p2 = h2::callCdecl<uint32_t>(0x004DFA10, rd<uint32_t>(self, 0x56) << 2);
        const uint32_t a2 = rd<uint32_t>(self, 0x18);
        wr<uint32_t>(self, 0x5E, p2);
        if (a2 == 0u) {
            eaxEnd = p2;
        } else {
            h2::vcall<uint32_t>(P(a2), 18, A(f.K));
            uint32_t item = h2::vcall<uint32_t>(P(rd<uint32_t>(self, 0x18)), 20, A(f.K));
            if (f.K[0] == 0u) {
                eaxEnd = item;
            } else {
                uint32_t rec = 0u, idx = 0u;
                do {
                    wr<uint32_t>(P(rd<uint32_t>(self, 0x5A) + rec), 8, item);
                    wr<uint32_t>(P(rd<uint32_t>(self, 0x5A) + rec), 0xC, 0u);
                    const uint32_t slot4 = rd<uint32_t>(self, 0x5A) + rec + 4u;
                    if (slot4 != A(&f.L4)) wr<uint32_t>(P(slot4), 0, 0u);
                    const uint32_t recPtr = rd<uint32_t>(self, 0x5A) + rec;
                    wr<uint32_t>(P(rd<uint32_t>(self, 0x5E) + idx), 0, recPtr);
                    item = h2::vcall<uint32_t>(P(rd<uint32_t>(self, 0x18)), 20, A(f.K));
                    rec += 0x10u;
                    idx += 4u;
                } while (f.K[0] != 0u);
                eaxEnd = item;
            }
        }
    }
    return ZConditionList_vf110_CallEax0(h2::resolveCall(0x005BF900), st, eaxEnd);
}

} // namespace h2::impl
