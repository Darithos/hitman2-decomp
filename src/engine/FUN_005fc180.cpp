// FUN_005fc180 -- 0x005FC180 -- move `a` towards `b` by at most `step`: returns a when |a-b| <= step (or a == b), otherwise b + step (a above b) / b - step (a below b).
//
//   int32_t __stdcall FUN_005fc180(int32_t a, int32_t b, int32_t step);   // RET 0xC, no ECX / EDX read: a __stdcall free function (vtable slot 9 of the class with vtable 0x006622A0, no direct caller)
//
//   if (a == b) return a;
//   if (a > b)  { if (a - b > step) return b + step; return a; }       // all compares signed (jle), the differences wrap in 32 bits like the original's SUB
//   else        { if (b - a > step) return b - step; return a; }
// EAX AT THE RET: all of EAX (a, b+step or b-step).
// Verified in the function lab (tests/lab/FUN_005fc180.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005fc180(void* /*ecx*/, void* /*edx*/, int32_t a, int32_t b, int32_t step) {
    if (a == b) return static_cast<uint32_t>(a);
    if (a > b) {
        const int32_t d = static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b));
        if (d > step) return static_cast<uint32_t>(b) + static_cast<uint32_t>(step);
        return static_cast<uint32_t>(a);
    }
    const int32_t d = static_cast<int32_t>(static_cast<uint32_t>(b) - static_cast<uint32_t>(a));
    if (d > step) return static_cast<uint32_t>(b) - static_cast<uint32_t>(step);
    return static_cast<uint32_t>(a);
}

} // namespace h2::impl
