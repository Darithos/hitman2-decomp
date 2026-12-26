// ZActionArbiter::vf005 -- 0x00463000 -- save the arbiter's state to a save-game stream (a ZSaveGame; operator<< chains).
//
//   uint32_t __thiscall ZActionArbiter_vf005(void* this, void* stream);   // RET 4
//
// if (!0x444EA0(this, stream)) return;                       // __thiscall RET 4, AL tested (its full EAX is returned)
// S << [+0x38] << [+0x3C];                                    // 0x42BDC0 = operator<<(int), __thiscall RET 4, returns the stream (this); every `<<` continues on the returned EAX
// if ([+0x34] == 0) { h = [0x006A8C88]; if (h) h(); else INT3; }                        // handler called with EAX = h, no arguments; result unused
// else for (i = 0; i < [+0x3C]; ++i) { e = [+0x34] + i*20; S << e[0] << e[1] << e[2] << e[3] << e[4]; }     // [+0x3C] signed, re-read every iteration; the element dwords are staged
//                                                                                       // in a 5-dword stack copy (pushes e4,e3,e2,e1,e2, then 0x5E5F20 stores [e] over the dummy)
// 0x42BFF0(S, this+0x40);
// S << [+0xED] << [+0xF1] << [+0xF5] << [+0xF9];  S << [+0xFD] << [+0x101] << [+0x105] << [+0x109] (staged via 0x5E5F20 into a 3-dword copy);
// S << [+0x10D]; then 0x42BF00(char*)([+0x111]) on the returned stream; 0x42BF00(S, [this+0x115] via 0x5B3060); S << [+0x195] << [+0x199] << [+0x19D] << [+0x1A1];
// S << [+0x1A5]; 0x42BE00(S, byte[+0x1AD]) -> 0x42BE00(.., byte[+0x1AE]) -> 0x42BDC0(.., [+0x1AF]).
//
// EAX at the ret: the early exit returns 0x444EA0's EAX unchanged; the normal exit is `mov al,1` after the last 0x42BDC0 call, i.e. (that call's EAX & 0xFFFFFF00) | 1.
// 0x5E5F20 copies one dword (`[this] = [*arg]`, RET 4) and runs for real; 0x5B3060 is `mov eax,[ecx]`. The stack temporaries are exactly the pushed sizes (20 / 12 / 8 bytes).
// Global: 0x006A8C88 (g_pInt3Handler) is read only when [+0x34] == 0.
// Verified in the function lab (tests/lab/ZActionArbiter_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax, fn ; call eax   -- the Int3 handler is entered with EAX = its own address, no arguments
__declspec(naked) void __stdcall Vf005_CallHandler(uintptr_t fn) {
    __asm {
        mov eax, [esp + 4]
        call eax
        ret 4
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
uint32_t put(uint32_t stream, uint32_t v) { return h2::callThis<uint32_t>(0x0042BDC0, ptr(stream), v); }
} // namespace

uint32_t __fastcall ZActionArbiter_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t s = bits(stream);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00444EA0, self, stream);
    if ((r1 & 0xFFu) == 0) return r1;
    {
        const uint32_t c3c = h2::rd<uint32_t>(self, 0x3C);
        const uint32_t c38 = h2::rd<uint32_t>(self, 0x38);
        const uint32_t cur = put(s, c38);
        put(cur, c3c);
    }
    if (h2::rd<uint32_t>(self, 0x34) != 0) {
        if (h2::rd<int32_t>(self, 0x3C) > 0) {
            uint32_t ebx = 0, ebp = 0;
            do {
                const uint32_t elem = h2::rd<uint32_t>(self, 0x34) + ebp;
                const uint32_t e4 = h2::rd<uint32_t>(ptr(elem), 0x10);
                const uint32_t e3 = h2::rd<uint32_t>(ptr(elem), 0x0C);
                const uint32_t e2 = h2::rd<uint32_t>(ptr(elem), 0x08);
                const uint32_t e1 = h2::rd<uint32_t>(ptr(elem), 0x04);
                uint32_t tmp[5] = {e2, e1, e2, e3, e4};                 // pushes e4, e3, e2, e1, e2 (lowest address = last pushed)
                h2::callThis<uint32_t>(0x005E5F20, tmp, ptr(elem));     // tmp[0] = [elem]
                uint32_t cur = put(s, tmp[0]);
                cur = put(cur, tmp[1]);
                cur = put(cur, tmp[2]);
                cur = put(cur, tmp[3]);
                put(cur, tmp[4]);
                ++ebx;
                ebp += 0x14;
            } while (static_cast<int32_t>(ebx) < h2::rd<int32_t>(self, 0x3C));
        }
    } else {
        const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
        if (fn != 0) Vf005_CallHandler(fn);
        else __debugbreak();
    }
    h2::callThis<uint32_t>(0x0042BFF0, stream, ptr(bits(self) + 0x40));
    {
        const uint32_t f9 = h2::rd<uint32_t>(self, 0xF9);
        const uint32_t f5 = h2::rd<uint32_t>(self, 0xF5);
        const uint32_t f1 = h2::rd<uint32_t>(self, 0xF1);
        const uint32_t ed = h2::rd<uint32_t>(self, 0xED);
        uint32_t cur = put(s, ed);
        cur = put(cur, f1);
        cur = put(cur, f5);
        put(cur, f9);
    }
    {
        uint32_t tmp[3] = {0u, h2::rd<uint32_t>(self, 0x105), h2::rd<uint32_t>(self, 0x109)};   // the first slot holds junk (ECX) until 0x5E5F20 overwrites it
        h2::callThis<uint32_t>(0x005E5F20, tmp, ptr(bits(self) + 0x101));
        const uint32_t fd = h2::rd<uint32_t>(self, 0xFD);
        uint32_t cur = put(s, fd);
        cur = put(cur, tmp[0]);
        cur = put(cur, tmp[1]);
        put(cur, tmp[2]);
    }
    {
        const uint32_t v = h2::rd<uint32_t>(self, 0x111);
        uint32_t tmp[2] = {v, v};
        h2::callThis<uint32_t>(0x005E5F20, tmp, ptr(bits(self) + 0x10D));
        uint32_t cur = put(s, tmp[0]);
        h2::callThis<uint32_t>(0x0042BF00, ptr(cur), tmp[1]);
    }
    {
        const uint32_t a1a1 = h2::rd<uint32_t>(self, 0x1A1);
        const uint32_t a19d = h2::rd<uint32_t>(self, 0x19D);
        const uint32_t a199 = h2::rd<uint32_t>(self, 0x199);
        const uint32_t a195 = h2::rd<uint32_t>(self, 0x195);
        const uint32_t str = h2::callThis<uint32_t>(0x005B3060, ptr(bits(self) + 0x115));
        uint32_t cur = h2::callThis<uint32_t>(0x0042BF00, stream, str);
        cur = put(cur, a195);
        cur = put(cur, a199);
        cur = put(cur, a19d);
        put(cur, a1a1);
    }
    put(s, h2::rd<uint32_t>(self, 0x1A5));
    const uint32_t d1af = h2::rd<uint32_t>(self, 0x1AF);
    const uint32_t b1ae = h2::rd<uint8_t>(self, 0x1AE);
    const uint32_t b1ad = h2::rd<uint8_t>(self, 0x1AD);
    uint32_t cur = h2::callThis<uint32_t>(0x0042BE00, stream, b1ad);
    cur = h2::callThis<uint32_t>(0x0042BE00, ptr(cur), b1ae);
    cur = put(cur, d1af);
    return (cur & 0xFFFFFF00u) | 1u;                              // mov al,1: bits 8..31 stay the last call's EAX
}

} // namespace h2::impl
