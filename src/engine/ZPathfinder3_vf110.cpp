// ZPathfinder3 vtable slot 110 -- 0x0059A950 -- load the pathfinder from a property stream: base load, the node count, a fresh 0xAC-byte id list at this+0x2D filled with
// the matching world objects (by class name 0x006966A8, or from a stored list), flags / counts with clamping, an optional second id list at this+0x32, then the node arrays.
//
//   uint32_t __thiscall ZPathfinder3_vf110(ZPathfinder3* this, ZStream* in);        // RET 4; EAX = the result of the last call g_pAllocator(0x006A8C58)->vf17(saved)
//
// Frame (R2): fr[] has the original's 0xC8 bytes of locals (index = the original's [esp + 0x0C + k] after its pushes): int n (0x0C), the world-list iterator (0x10), a scratch int (0x14),
// the saved allocator state (0x18), the id-list iterator (0x1C, 12 bytes), the local id list L (0x28, 0xAC bytes up to the exception frame).
//   saved = [0x006A8C58]->vf17(0xFF00);                                  // `call [eax+0x44]`, EAX at the call = the vtable pointer (preload thunk: unknown class)
//   0x0047E340(this, in);                                                // base load (`ret 4` stub)
//   if ((int)0x005C07E0(in, &n) > 0) 0x005990E0(this, n);                // RET 4 each
//   else if (h = [0x006A8C88]) h(); else INT3;                           // the assert handler (`call eax`, EAX = h)
//   p = 0x004DFA10(0xAC) (cdecl);  this->0x2D = p ? 0x005AE590(p) : 0;   // new + list ctor (the ctor returns this; its EAX is stored)
//   it = [[g_pSysInterface 0x006A8C64]+0x98]->0xAD8->0x8;
//   while (it) { if (0x005B2020(ECX = 0x005BDED0(it), EDX = 0x006966A8) == 0 && (e = it->0x54) && (t = e->0xC->0x23) in {0x200002, 0x100001})
//                    this->0x2D->vf1(e);
//                [[g_pSysInterface]+0x98]->0xAD8->vf21(&it); }          // global re-read every round; `it` is re-read from the frame
//   if ((uint8_t)0x005BF8E0(in) == 9) { 0x005AE590(&L); 0x005C08F0(in, &L); 0x005AE270(&L, &iter); r = 0x005AE2D0(&L, &iter);
//        while (iter[0]) { o = 0x00424330([[g_pSysInterface]+0x98], r); if (o) this->0x2D->vf1(o); r = 0x005AE2D0(&L, &iter); }  0x005AE5C0(&L); }
//   this->0x46 = 0;  if (type == 3) { 0x005C0460(in, &n, 1); this->0x46 = (n != 0); }          // `type` = (uint8_t)0x005BF8E0(in), called again before every test
//   this->0x25 = 3;  if (type == 3) { 0x005C0460(in, this+0x25, 1); clamp this->0x25 to [2, 10] (signed, memory re-read) }
//   if (this->0x31 == 0) *(this->0x50) = this->0x25;
//   this->0x20 = 0;  if (type == 2) 0x005C0150(in, this+0x20, 1);
//   g 0x006965D8 (byte) = 1;  if (type == 3) { 0x005C0460(in, &n, 1); g 0x006965D8 = (n != 0); }
//   if (type == 9) { if (this->0x32) this->0x32->vf0(1);  p = 0x004DFA10(0xAC);  this->0x32 = p ? 0x005AE590(p) : 0;  0x005AE590(&L);  0x005C08F0(in, &L);  0x005AE5C0(&L); }
//   this->0x31 = 1;  if (type == 3) { 0x005C0460(in, &scratch, 1); this->0x31 = (scratch != 0); }
//   if (type == 3) 0x005C0240(in, this+0x68, 1);                          // (= jmp 0x005C0460)
//   0x0059B110(this->0x64, this->0x68);  0x005BF900(in);
//   return [0x006A8C58](re-read)->vf17(saved (re-read from the frame));   // EAX at the call = saved (`mov eax,[esp+0x18]; push eax`): preload thunk
//
// Callee-EAX audit: every call whose EAX is used writes all of EAX on every path (0x005C07E0 `lea eax,[ecx-4]`; 0x005AE590 `mov eax,ecx`; 0x004DFA10 `mov eax,[ecx]` / malloc before its result;
// 0x005BDED0; 0x005B2020 (xor eax,eax / or eax,-1 / mov eax,1 / strcmp); 0x005AE2D0 (vf21 result or [eax]); 0x00424330 (0x00428470)); 0x005BF8E0 is compared in AL only (it writes only AL on two
// paths). The two allocator vf17 calls (unknown class) go through ZPathfinder3_vf110_CallEax1 with the original's EAX (the vtable pointer / `saved`).
// Not reproduced: the MSVC exception frame (push -1 / handler 0x00637EE2 / fs:[0] and the state variable that would destroy L or delete the new'd list on an exception).
// INT3 path: `__debugbreak()` (the game continues after it only under a debugger). Globals: 0x006A8C58 (pointer, 2 reads), 0x006A8C64 (pointer, re-read per use), 0x006A8C88 (read),
// 0x006965D8 (byte, written); address-of 0x006966A8 (the class name passed in EDX).
// Verified in the function lab (tests/lab/ZPathfinder3_vf110.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;
using h2::wr;

namespace {
inline uint32_t u32p(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   (a __thiscall method with one stack argument, RET 4, that may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZPathfinder3_vf110_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// ECX = ecxv, EDX = edxv, no stack arguments (0x005B2020)
__declspec(naked) uint32_t __stdcall ZPathfinder3_vf110_CallEcxEdx(uintptr_t fn, uint32_t ecxv, uint32_t edxv) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call eax
        ret  12
    }
}
// mov eax, h ; call eax   (the assert handler, no arguments)
__declspec(naked) void __stdcall ZPathfinder3_vf110_CallHandler(uintptr_t h) {
    __asm {
        mov  eax, [esp + 4]
        call eax
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZPathfinder3_vf110(void* self, void* /*edx*/, void* in) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    alignas(4) uint8_t fr[0xC8];                                  // the original's [esp+0x0C .. esp+0xD4)
    uint32_t* const n = reinterpret_cast<uint32_t*>(fr + 0x00);   // 0x0C
    uint32_t* const wit = reinterpret_cast<uint32_t*>(fr + 0x04); // 0x10
    uint32_t* const scr = reinterpret_cast<uint32_t*>(fr + 0x08); // 0x14
    uint32_t* const sav = reinterpret_cast<uint32_t*>(fr + 0x0C); // 0x18
    uint32_t* const iter = reinterpret_cast<uint32_t*>(fr + 0x10);// 0x1C
    uint8_t* const L = fr + 0x1C;                                 // 0x28 .. 0xD4

    {
        void* const a = h2::gp(0x006A8C58);
        const uint32_t vt = rd<uint32_t>(a, 0);
        *sav = ZPathfinder3_vf110_CallEax1(rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0x44), u32p(a), vt, 0xFF00u);
    }
    h2::callThis<uint32_t>(0x0047E340, self, in);
    if (static_cast<int32_t>(h2::callThis<uint32_t>(0x005C07E0, in, n)) > 0) {
        h2::callThis<uint32_t>(0x005990E0, self, *n);
    } else {
        const uint32_t h = h2::g<uint32_t>(0x006A8C88);
        if (h != 0u) ZPathfinder3_vf110_CallHandler(h);
        else __debugbreak();
    }
    {
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0xACu);
        *scr = p;
        const uint32_t v = p != 0u ? h2::callThis<uint32_t>(0x005AE590, reinterpret_cast<void*>(static_cast<uintptr_t>(p))) : 0u;
        wr<uint32_t>(self, 0x2D, v);
    }
    *wit = 0;
    *wit = rd<uint32_t>(rdp(rdp(h2::gp(0x006A8C64), 0x98), 0xAD8), 0x8);
    if (*wit != 0u) {
        do {
            const uint32_t name = h2::callThis<uint32_t>(0x005BDED0, reinterpret_cast<void*>(static_cast<uintptr_t>(*wit)));
            if (ZPathfinder3_vf110_CallEcxEdx(h2::resolveCall(0x005B2020), name, u32p(h2::gaddr(0x006966A8))) == 0u) {
                void* const e = rdp(reinterpret_cast<void*>(static_cast<uintptr_t>(*wit)), 0x54);
                if (e != nullptr) {
                    const uint32_t cls = rd<uint32_t>(rdp(e, 0xC), 0x23);
                    if (cls == 0x200002u || cls == 0x100001u) h2::vcall<uint32_t>(rdp(self, 0x2D), 1, e);
                }
            }
            h2::vcall<uint32_t>(rdp(rdp(h2::gp(0x006A8C64), 0x98), 0xAD8), 21, wit);
        } while (*wit != 0u);
    }
    if ((h2::callThis<uint32_t>(0x005BF8E0, in) & 0xFFu) == 9u) {
        h2::callThis<uint32_t>(0x005AE590, L);
        h2::callThis<uint32_t>(0x005C08F0, in, L);
        h2::callThis<uint32_t>(0x005AE270, L, iter);
        uint32_t r = h2::callThis<uint32_t>(0x005AE2D0, L, iter);
        if (iter[0] != 0u) {
            do {
                const uint32_t o = h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), r);
                if (o != 0u) h2::vcall<uint32_t>(rdp(self, 0x2D), 1, o);
                r = h2::callThis<uint32_t>(0x005AE2D0, L, iter);
            } while (iter[0] != 0u);
        }
        h2::callThis<uint32_t>(0x005AE5C0, L);
    }
    wr<uint8_t>(self, 0x46, 0);
    if ((h2::callThis<uint32_t>(0x005BF8E0, in) & 0xFFu) == 3u) {
        h2::callThis<uint32_t>(0x005C0460, in, n, 1u);
        wr<uint8_t>(self, 0x46, *n != 0u ? 1u : 0u);
    }
    wr<uint32_t>(self, 0x25, 3u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, in) & 0xFFu) == 3u) {
        h2::callThis<uint32_t>(0x005C0460, in, t + 0x25, 1u);
        if (rd<int32_t>(self, 0x25) < 2) wr<uint32_t>(self, 0x25, 2u);
        if (rd<int32_t>(self, 0x25) > 10) wr<uint32_t>(self, 0x25, 10u);
    }
    if (rd<uint8_t>(self, 0x31) == 0u) {
        const uint32_t v = rd<uint32_t>(self, 0x25);
        wr<uint32_t>(rdp(self, 0x50), 0, v);
    }
    wr<uint32_t>(self, 0x20, 0u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, in) & 0xFFu) == 2u) h2::callThis<uint32_t>(0x005C0150, in, t + 0x20, 1u);
    h2::gset<uint8_t>(0x006965D8, 1);
    if ((h2::callThis<uint32_t>(0x005BF8E0, in) & 0xFFu) == 3u) {
        h2::callThis<uint32_t>(0x005C0460, in, n, 1u);
        h2::gset<uint8_t>(0x006965D8, *n != 0u ? 1u : 0u);
    }
    if ((h2::callThis<uint32_t>(0x005BF8E0, in) & 0xFFu) == 9u) {
        void* const old = rdp(self, 0x32);
        if (old != nullptr) h2::vcall<uint32_t>(old, 0, 1u);
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0xACu);
        *scr = p;
        const uint32_t v = p != 0u ? h2::callThis<uint32_t>(0x005AE590, reinterpret_cast<void*>(static_cast<uintptr_t>(p))) : 0u;
        wr<uint32_t>(self, 0x32, v);
        h2::callThis<uint32_t>(0x005AE590, L);
        h2::callThis<uint32_t>(0x005C08F0, in, L);
        h2::callThis<uint32_t>(0x005AE5C0, L);
    }
    wr<uint8_t>(self, 0x31, 1);
    if ((h2::callThis<uint32_t>(0x005BF8E0, in) & 0xFFu) == 3u) {
        h2::callThis<uint32_t>(0x005C0460, in, scr, 1u);
        wr<uint8_t>(self, 0x31, *scr != 0u ? 1u : 0u);
    }
    if ((h2::callThis<uint32_t>(0x005BF8E0, in) & 0xFFu) == 3u) h2::callThis<uint32_t>(0x005C0240, in, t + 0x68, 1u);
    h2::callThis<uint32_t>(0x0059B110, rdp(self, 0x64), rd<uint32_t>(self, 0x68));
    h2::callThis<uint32_t>(0x005BF900, in);
    void* const a = h2::gp(0x006A8C58);
    const uint32_t s = *reinterpret_cast<volatile uint32_t*>(sav);
    return ZPathfinder3_vf110_CallEax1(rd<uint32_t>(rdp(a, 0), 0x44), u32p(a), s, s);
}

} // namespace h2::impl
