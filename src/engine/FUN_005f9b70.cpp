// FUN_005f9b70 -- 0x005F9B70 -- soundgraph.cpp: picks a voice (channel record) from the table this+0x803D (count this+0x805D): counts the active ones (byte +0x69) into this+0x8025 and,
// among them, those whose sub-record (+0x49) has bit 31 of +8 set; then either returns the active entry with the lowest key (+0x2D) when it is below a1 (or not above it in the "4 flagged +
// a2 flagged" mode), or falls back to the first inactive entry (counted into this+0x8025), or to the lowest-key entry when that key is below a1.
//
//   uint32_t __thiscall FUN_005f9b70(void* this, uint32_t a1, const void* a2, uint32_t a3);   // RET 0xC; a3 is never read; EAX = an entry pointer or 0 (full EAX)
//
// No calls. Plain C++ (loops as loops). The final fallback loop starts with best = 0 (every path to it leaves EDX = 0) and, when the table is empty there, the original reads [0+0x2D]
// (page-0 access: n <= 0 always reaches it, so the lab drives only n >= 1; the same read is written here). pad 005F9BEB(1 byte, executed) / 005F9BEC(4 bytes, executed): `nop` and
// `lea esp,[esp]` before the second loop, not reproduced. Verified in the function lab (tests/lab/FUN_005f9b70.cpp).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f9b70(void* self, void* /*edx*/, uint32_t a1, const void* a2, uint32_t /*a3*/) {
    const int32_t n = h2::rd<int32_t>(self, 0x805D);
    h2::wr<uint32_t>(self, 0x8025, 0u);
    uint32_t flagged = 0;
    if (n > 0) {
        void* const* arr = (void* const*)h2::rdp(self, 0x803D);
        for (int32_t i = 0; i < n; ++i) {
            void* const e = arr[i];
            if (h2::rd<uint8_t>(e, 0x69) == 0) continue;
            if (h2::rd<uint32_t>(h2::rdp(e, 0x49), 8) & 0x80000000u) ++flagged;
            h2::wr<uint32_t>(self, 0x8025, h2::rd<uint32_t>(self, 0x8025) + 1);
        }
    }
    bool mode = false;
    if (flagged == 4 && (h2::rd<uint32_t>(a2, 8) & 0x80000000u)) mode = true;
    void* best = nullptr;
    if (h2::rd<uint32_t>(self, 0x8025) == h2::rd<uint32_t>(self, 0x8029) || mode) {
        const int32_t m = h2::rd<int32_t>(self, 0x805D);
        if (m > 0) {
            void* const* arr = (void* const*)h2::rdp(self, 0x803D);
            for (int32_t i = 0; i < m; ++i) {
                void* const e = arr[i];
                if (h2::rd<uint8_t>(e, 0x69) == 0) continue;
                if (mode) {
                    if (best == nullptr) {
                        void* const s = h2::rdp(e, 0x49);
                        if (s == nullptr || !(h2::rd<uint8_t>(s, 0xB) & 0x80)) continue;
                        best = e;
                        continue;
                    }
                    if (!(h2::rd<uint8_t>(h2::rdp(best, 0x49), 0xB) & 0x80)) continue;
                } else if (best == nullptr) {
                    best = e;
                    continue;
                }
                if (h2::rd<uint32_t>(e, 0x2D) > h2::rd<uint32_t>(best, 0x2D)) continue;
                best = e;
            }
            if (best != nullptr) {
                const uint32_t key = h2::rd<uint32_t>(best, 0x2D);
                if (mode) return key > a1 ? 0u : (uint32_t)(uintptr_t)best;
                return key >= a1 ? 0u : (uint32_t)(uintptr_t)best;
            }
        }
    }
    // fallback (best == 0 on every path here)
    const int32_t k = h2::rd<int32_t>(self, 0x805D);
    if (k > 0) {
        void* const* arr = (void* const*)h2::rdp(self, 0x803D);
        for (int32_t i = 0; i < k; ++i) {
            void* const e = arr[i];
            if (h2::rd<uint8_t>(e, 0x69) == 0) {
                h2::wr<uint32_t>(self, 0x8025, h2::rd<uint32_t>(self, 0x8025) + 1);
                return (uint32_t)(uintptr_t)e;
            }
            if (best == nullptr || h2::rd<uint32_t>(e, 0x2D) < h2::rd<uint32_t>(best, 0x2D)) best = e;
        }
    }
    return h2::rd<uint32_t>(best, 0x2D) < a1 ? (uint32_t)(uintptr_t)best : 0u;
}

} // namespace h2::impl
