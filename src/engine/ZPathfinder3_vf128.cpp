// ZPathfinder3 vtable slot 128 -- 0x0059ACE0 -- register a line-of-sight "ray" (two points, raised by this+0x20 + a constant in Y) under the id a1: either run a query that may delete the
// previous registration (this+0x31 != 0) or look the id up in the pending-ray ring buffer and add / refresh the entry.
//
//   uint32_t __thiscall ZPathfinder3_vf128(ZPathfinder3* this, int a1, const float* p1, const float* p2, uint32_t a4 /*unused, popped*/);     // RET 0x10
//
//   if (this->0x78 == 0) return 0;                                    // the ring buffer object
//   Q1 = (p1.x raw, p1.y + this->0x20 + K, p1.z raw);   Q2 = (p2.x raw, p2.y + this->0x20 + K, p2.z raw);          // K = float at 0x0063B874; x87: ((y + off) + K) rounded to float once
//   if (this->0x31 != 0) {                                            // `cmp byte ptr [esi+0x31],bl`
//       r = 0x0059BEF0(ECX = this->0x64, &Q1, &Q2, this->0x48);       // __thiscall, 3 stack args (RET 12); the frame pointers go to game code
//       if (r != 0) {
//           e = 0x0059A040(this, r);                                  // RET 4
//           blk = alloc(0x20);  blk = { Q1, Q2 /*6 raw dwords read back from the frame AFTER the calls*/, [0x18] = -1, [0x1C] = e };
//           if (a1 != -1) { o = 0x00424320([[0x006A8C64]+0x98], a1);   // GeomRefToObj, 1 stack arg
//                           if (o && (c = o->0x54)) c.vf70((uint32_t)(uint16_t)this->0x94, blk, 0); }      // +0x118, 3 args; ECX = c
//           for (n = 0x599730(this->0x78); n; n = 0x599750(this->0x78)) if (n->4 == a1) n->4 = 0;          // ring-buffer iteration, ECX = [this+0x78] re-read each call
//           return 0xFFFFFFFF;                                        // `or eax,-1`
//       }
//   } else {
//       h = [0x006A8C88]; if (h) h(); else INT3;                      // assert handler `void (*)()`, then fall into the lookup below
//   }
//   for (n = 0x599730(this->0x78); n; n = 0x599750(this->0x78))       // lookup
//       if (n->4 == a1) { n->0 = this->0x74; ++this->0x74;           // ++ is a read-modify-write on memory AFTER the node store
//                         n->8.. = p1 (3 dwords), n->0x14.. = p2 (3 dwords), n->0x20 = n->0x24 = n->0x28 = 0;  return n->4; }
//   rec (frame, 11 dwords) = { idx = this->0x74, a1, p1 (3), p2 (3), 0, 0, 0 };  this->0x74 = idx + 1;
//   if ((uint8_t)0x00599780(this->0x78, &rec)) return rec.idx;           // RET 4 on ECX = [this+0x78]; AL only; rec.idx re-read from the frame
//   0x00598CD0(this, 1);                                                // RET 4
//   if ((uint8_t)0x00599780([this+0x78] re-read, &rec)) return rec.idx;
//   h = [0x006A8C88]; if (h) h(); else INT3;  return 0;                 // (the INT3 is followed by the same epilogue: `pop edi; pop esi; pop ebp; xor eax,eax; ...`)
//
// EAX AT THE RET: every path ends in a full write: `xor eax,eax` (0), `or eax,-1`, `mov eax,[node+4]` (found: the node's id), `mov eax,[esp+0x28]` (rec.idx). No callee result reaches EAX.
// Callee-EAX audit: tools/audit_callee_eax: 0x59BEF0, 0x59A040, 0x424320, 0x599730, 0x599750, 0x599780, 0x598CD0 write EAX on every path; 0x599780 returns AL (`xor al,al` / `mov al,1`) and the
// original only tests AL.
// R2: the original's locals are `sub esp,0x44` = 0x44 bytes (S+0x10 .. S+0x54): Q1 (+0x00), Q2 (+0x0C), rec (+0x18, 11 dwords = 0x2C bytes, ends at the frame end; 0x599780 `rep movsd`s all 11
// dwords from it). This reimplementation keeps one 0x44-byte frame with the same offsets and reads Q1/Q2/rec.idx back from it after the calls.
// The INT3 paths are executed with __debugbreak() and continue as the original does (the lab resumes after them with a vectored handler in both runs).
// NOT CHECKED BY THE LAB (assumptions): all callees are mocked; the handler at 0x006A8C88 is a no-argument function; 0x59BEF0 might write through the pointers it is given (the lab mock scribbles
// over the frame behind them in half of the iterations, original and ours read Q1/Q2 back identically).
// Globals read: 0x006A8C64 (pointer), 0x006A8C88 (function pointer, two paths). Verified in the function lab (tests/lab/ZPathfinder3_vf128.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint8_t* P(uint32_t a) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a)); }
inline uint32_t v32(uint32_t a) { return *reinterpret_cast<volatile const uint32_t*>(static_cast<uintptr_t>(a)); }
inline void w32(uint32_t a, uint32_t v) { *reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(a)) = v; }

// Q1.y = (p1.y + off) + K ; Q2.y = (p2.y + off) + K   (x87, as the original: fld y1; fld y2; fxch; fadd off; fadd K; fstp Q1.y; fadd off; fadd K; fstp Q2.y)
__declspec(noinline) void ZPathfinder3_vf128_Ys(const void* self, const float* p1, const float* p2, float* q1y, float* q2y) {
    __asm {
        mov   ecx, self
        mov   edx, p1
        fld   dword ptr [edx + 4]
        mov   edx, p2
        fld   dword ptr [edx + 4]
        fxch  st(1)
        fadd  dword ptr [ecx + 0x20]
        fadd  dword ptr ds:[0x0063B874]
        mov   eax, q1y
        fstp  dword ptr [eax]
        fadd  dword ptr [ecx + 0x20]
        fadd  dword ptr ds:[0x0063B874]
        mov   eax, q2y
        fstp  dword ptr [eax]
    }
}
inline void callHandlerOrBreak() {
    const uint32_t h = h2::g<uint32_t>(0x006A8C88);
    if (h != 0) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
    else __debugbreak();
}
} // namespace

uint32_t __fastcall ZPathfinder3_vf128(void* self, void* /*edx*/, uint32_t a1, const float* p1, const float* p2, uint32_t /*a4*/) {
    if (h2::rd<uint32_t>(self, 0x78) == 0) return 0u;

    alignas(4) uint8_t frame[0x44];                        // S+0x10 .. S+0x54
    uint8_t* const Q1 = frame;                             // S+0x10
    uint8_t* const Q2 = frame + 0x0C;                      // S+0x1C
    uint8_t* const rec = frame + 0x18;                     // S+0x28
    const uint32_t pp1 = A32(p1), pp2 = A32(p2);

    h2::wr<uint32_t>(Q1, 0, v32(pp1 + 0));
    h2::wr<uint32_t>(Q1, 8, v32(pp1 + 8));
    h2::wr<uint32_t>(Q2, 0, v32(pp2 + 0));
    h2::wr<uint32_t>(Q2, 8, v32(pp2 + 8));
    ZPathfinder3_vf128_Ys(self, p1, p2, reinterpret_cast<float*>(Q1 + 4), reinterpret_cast<float*>(Q2 + 4));

    if (h2::rd<uint8_t>(self, 0x31) != 0) {
        const uint32_t r = h2::callThis<uint32_t>(0x0059BEF0, h2::rdp(self, 0x64), A32(Q1), A32(Q2), h2::rd<uint32_t>(self, 0x48));
        if (r != 0) {
            const uint32_t e = h2::callThis<uint32_t>(0x0059A040, self, r);
            const uint32_t blk = h2::callCdecl<uint32_t>(0x004DFA10, 0x20u);
            w32(blk + 0x00, h2::rd<uint32_t>(Q1, 0));
            w32(blk + 0x04, h2::rd<uint32_t>(Q1, 4));
            w32(blk + 0x08, h2::rd<uint32_t>(Q1, 8));
            w32(blk + 0x0C, h2::rd<uint32_t>(Q2, 0));
            w32(blk + 0x10, h2::rd<uint32_t>(Q2, 4));
            w32(blk + 0x14, h2::rd<uint32_t>(Q2, 8));
            w32(blk + 0x1C, e);
            w32(blk + 0x18, 0xFFFFFFFFu);
            if (a1 != 0xFFFFFFFFu) {
                const uint32_t o = h2::callThis<uint32_t>(0x00424320, h2::rdp(h2::gp(0x006A8C64), 0x98), a1);
                if (o != 0) {
                    const uint32_t c = h2::rd<uint32_t>(P(o), 0x54);
                    if (c != 0) h2::vcall<uint32_t>(P(c), 70, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x94)), blk, 0u);
                }
            }
            uint32_t n = h2::callThis<uint32_t>(0x00599730, h2::rdp(self, 0x78));
            while (n != 0) {
                if (h2::rd<uint32_t>(P(n), 4) == a1) h2::wr<uint32_t>(P(n), 4, 0u);
                n = h2::callThis<uint32_t>(0x00599750, h2::rdp(self, 0x78));
            }
            return 0xFFFFFFFFu;
        }
    } else {
        callHandlerOrBreak();
    }

    uint32_t n = h2::callThis<uint32_t>(0x00599730, h2::rdp(self, 0x78));
    while (n != 0) {
        if (h2::rd<uint32_t>(P(n), 4) == a1) {
            w32(n + 0, h2::rd<uint32_t>(self, 0x74));
            h2::wr<uint32_t>(self, 0x74, h2::rd<uint32_t>(self, 0x74) + 1u);
            w32(n + 0x08, v32(pp1 + 0));
            w32(n + 0x0C, v32(pp1 + 4));
            w32(n + 0x10, v32(pp1 + 8));
            w32(n + 0x14, v32(pp2 + 0));
            w32(n + 0x18, v32(pp2 + 4));
            w32(n + 0x1C, v32(pp2 + 8));
            w32(n + 0x20, 0u);
            w32(n + 0x24, 0u);
            w32(n + 0x28, 0u);
            return v32(n + 4);
        }
        n = h2::callThis<uint32_t>(0x00599750, h2::rdp(self, 0x78));
    }
    const uint32_t idx = h2::rd<uint32_t>(self, 0x74);
    h2::wr<uint32_t>(rec, 0x00, idx);
    h2::wr<uint32_t>(self, 0x74, idx + 1u);
    h2::wr<uint32_t>(rec, 0x30 - 0x28 + 0x00, v32(pp1 + 0));      // S+0x30
    h2::wr<uint32_t>(rec, 0x04, a1);                                // S+0x2C
    h2::wr<uint32_t>(rec, 0x3C - 0x28, v32(pp2 + 0));              // S+0x3C
    h2::wr<uint32_t>(rec, 0x34 - 0x28, v32(pp1 + 4));              // S+0x34
    h2::wr<uint32_t>(rec, 0x38 - 0x28, v32(pp1 + 8));              // S+0x38
    h2::wr<uint32_t>(rec, 0x40 - 0x28, v32(pp2 + 4));              // S+0x40
    h2::wr<uint32_t>(rec, 0x44 - 0x28, v32(pp2 + 8));              // S+0x44
    h2::wr<uint32_t>(rec, 0x20, 0u);
    h2::wr<uint32_t>(rec, 0x24, 0u);
    h2::wr<uint32_t>(rec, 0x28, 0u);
    if ((h2::callThis<uint32_t>(0x00599780, h2::rdp(self, 0x78), A32(rec)) & 0xFFu) != 0) return h2::rd<uint32_t>(rec, 0);
    h2::callThis<uint32_t>(0x00598CD0, self, 1u);
    if ((h2::callThis<uint32_t>(0x00599780, h2::rdp(self, 0x78), A32(rec)) & 0xFFu) != 0) return h2::rd<uint32_t>(rec, 0);
    callHandlerOrBreak();
    return 0u;
}

} // namespace h2::impl
