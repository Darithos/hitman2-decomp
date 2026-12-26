// ZHITMAN2 vtable slot 371 -- 0x0051FD00 -- per-frame movement-state update of the hitman (Ghidra calls it OnFootContact; zhitman2.cpp): stores the scaled time since the
// timer this+0xD62 (x87), then either resets the state (when the game blocks control) or reads six input actions (ZInputActions vf11 on g_pSysInterface->0x1704) and turns them into
// the movement flag dword this+0x440 / this+0xB61 and three timers (this+0xD6E, this+0x1014, this+0xD46: each "timer = now" is `if (&t != &sys->0x38) t = sys->0x38`),
// runs the follow-up virtual methods, keeps the previous flags (this+0xD6A, this+0xB65) and finally sets the timer this+0xD62 to "now".
//
//   uint32_t __thiscall ZHITMAN2_vf371(ZHITMAN2* this);      // no stack arguments, plain RET; only caller: the ZHITMAN2 vtable 0x00658B60 slot 371 (0x0065912C), no direct caller
//
// sys = [0x006A8C64];  this->0xD66 (float) = (float)(int)(sys->0x38 - this->0xD62) * [0x0063B854] (= 1/1024)        // x87: fild / fmul / fstp, kept in an __asm block (R7)
// if ([sys->0x170C]->0xF5 != 0 || byte this->0x70 || AL(this->vf319()))  {                                           // the "reset" path (0x005203BD)
//     this->0x440 &= 0xFFFE1A00; this->0xB61 &= ~0x3C; this->0x1204 = 0;
//     if (AL(0x0046FE10(this+0x293))) this->vf291(0, {0, 0, 0, -1});                                                  // 16-byte struct by value: 5 dwords
//     0x0051C720(this);  goto L382;
// }
// 0x00520950(this, 0); helper(this->0x122E)->vf4(); 0x0051CCC0(this); flag bit 0x01000000 of this->0x440 = (vf310() || vf311());
// this->0xB61 &= ~0x3C; this->0x440 &= 0xFFFE1A00 (stored twice like the original); this->0x1204 = 0;
// if (AL(vf375()) && !(this->0x440 & 0x200)) { six keys, toggle key, the "mode" byte this->0x1160 / 0x1161, the five-way key chain, then L174.. L244 } else { the [this+0x11F0]==2 branch, 0x00520530 }
// L31B .. end: see the code.
//
// EAX AT THE RET: the last block is `timer this+0xD62 = sys->0x38`: EAX = the dword copied (sys->0x38), or the ADDRESS sys+0x38 when this+0xD62 is that very address (the copy is skipped).
//   No call result reaches EAX at the RET (callee-EAX rule: nothing to preload).
// Calls (pop counts from the callee's RET n; virtual ones from the receiver class's slot target, see the test file header):
//   this = ZHITMAN2 (vtable 0x00658B60, no subclass): vf319 +0x4FC (0, AL), vf310 +0x4D8 / vf311 +0x4DC (0, full EAX tested), vf375 +0x5DC (0, AL), vf35 +0x8C (1: &vec, transforms the
//   3 floats in place), vf138 +0x228 (2, AL), vf196 +0x310 (1), vf367 +0x5BC (0), vf194 +0x308 (0), vf344 +0x560 (1), vf291 +0x48C (5), vf242 +0x3C8 (1), vf131 +0x20C (0);
//   [sys+0x1704] ZInputActions (vtable 0x0063B758) vf11 +0x2C = 0x004093A0 (RET 8, AL tested); [this+0x122E] helper (vtables 0x0065962C / 0x0065964C / 0x0065966C / 0x00659698)
//   vf4 +0x10 / vf5 +0x14 (RET 0); [this+0x1159] hitman action (base vtable 0x00659600 stored by 0x00527EC0) vf1 +0x4 = 0x00472240 (`mov eax,[ecx+4]`, RET 0) and vf7 +0x1C (RET 0).
//   Direct: 0x00520950 (RET 4), 0x0051CCC0 / 0x005208A0 / 0x0046FE10 / 0x0051C720 (RET 0), 0x005204F0 / 0x00520510 / 0x00520530 (end in tail jumps to helper slots that pop 0).
// Two compares in the original cannot be true and are not reproduced: `cmp eax,&local` at 0x0052027E / 0x005202A8 (this+0xD46 against a slot of the original's own frame: a heap
// field is never a stack address; the jz targets are join points with no instructions of their own).
// x87: the time scale (fild / fmul / fstp) and the dot product compared with 5.0f ([0x0063FEE0]; fcomp / fnstsw / test ah,0x41) are kept as the original's instructions in
// two __asm helpers; the status word does not reach EAX (EAX is overwritten afterwards).
// Global: 0x006A8C64 (g_pSysInterface, a pointer) read 22 times, re-read where the original re-reads it; 0x0068F93C passed by address to vf138 / vf196.
// Verified in the function lab (tests/lab/ZHITMAN2_vf371.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {

inline uint32_t ZHITMAN2_vf371_U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// dst(float) = (float)((long double)diff * k): fild m32 ; fmul m32 ; fstp m32, on the live FPU (precision control as the caller set it)
void ZHITMAN2_vf371_ScaleTime(int32_t diff, uint32_t k, void* dst) {
    __asm {
        fild  dword ptr [diff]
        fmul  dword ptr [k]
        mov   eax, dst
        fstp  dword ptr [eax]
    }
}

// v[2]*f599 + v[1]*f595 + v[0]*f591 compared with 5.0f: returns the x87 status word of the fcomp (the original tests AH & 0x41)
uint32_t ZHITMAN2_vf371_DotStatus(const uint32_t* v, const void* self, uint32_t five) {
    uint32_t sw;
    __asm {
        mov    ecx, v
        mov    edx, self
        fld    dword ptr [ecx + 8]
        fmul   dword ptr [edx + 0x599]
        fld    dword ptr [ecx + 4]
        fmul   dword ptr [edx + 0x595]
        faddp  st(1), st
        fld    dword ptr [ecx]
        fmul   dword ptr [edx + 0x591]
        faddp  st(1), st
        fcomp  dword ptr [five]
        fnstsw ax
        movzx  eax, ax
        mov    sw, eax
    }
    return sw;
}

// "timer = now": `lea eax,[sys+0x38] ; lea ecx,[this+off] ; cmp ecx,eax ; jz skip ; mov edx,[eax] ; mov [ecx],edx` (g_pSysInterface read once)
void ZHITMAN2_vf371_SetNow(uint8_t* s, uint32_t off) {
    uint8_t* const src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    uint8_t* const dst = s + off;
    if (dst != src) h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
}

// ([sys+0x1704])->vf11(this->off, 0): the ZInputActions query, AL tested (g_pSysInterface re-read before each call like the original)
uint8_t ZHITMAN2_vf371_Key(uint8_t* s, uint32_t off) {
    void* const ia = h2::rdp(h2::gp(0x006A8C64), 0x1704);
    return static_cast<uint8_t>(h2::vcall<uint32_t>(ia, 11, h2::rd<uint32_t>(s, off), 0u));
}

uint8_t ZHITMAN2_vf371_Busy(uint8_t* s) { return static_cast<uint8_t>(h2::callThis<uint32_t>(0x005208A0, s)); }

void ZHITMAN2_vf371_Or440(uint8_t* s, uint32_t m) { h2::wr<uint32_t>(s, 0x440, h2::rd<uint32_t>(s, 0x440) | m); }

} // namespace

uint32_t __fastcall ZHITMAN2_vf371(void* self, void* /*edx*/) {
    uint8_t* const s = static_cast<uint8_t*>(self);

    {   // this->0xD66 = (now - this->0xD62) / 1024
        void* const sys = h2::gp(0x006A8C64);
        const int32_t diff = static_cast<int32_t>(h2::rd<uint32_t>(sys, 0x38) - h2::rd<uint32_t>(s, 0xD62));
        ZHITMAN2_vf371_ScaleTime(diff, h2::g<uint32_t>(0x0063B854), s + 0xD66);
    }

    bool check560;                                                  // L370's test (the reset path jumps straight to L382)
    const bool reset = h2::rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x170C), 0xF5) != 0
                    || h2::rd<uint8_t>(s, 0x70) != 0
                    || static_cast<uint8_t>(h2::vcall<uint32_t>(s, 319)) != 0;
    if (reset) {
        const uint32_t f = h2::rd<uint32_t>(s, 0x440) & 0xFFFE1A00u;
        const uint32_t b = h2::rd<uint32_t>(s, 0xB61) & 0xFFFFFFC3u;
        h2::wr<uint32_t>(s, 0x440, f);
        h2::wr<uint32_t>(s, 0xB61, b);
        h2::wr<uint32_t>(s, 0x1204, 0u);
        if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x0046FE10, s + 0x293)) != 0)
            h2::vcall<uint32_t>(s, 291, 0u, 0u, 0u, 0u, 0xFFFFFFFFu);    // (0, struct {0, 0, 0, -1}) by value, RET 0x14
        h2::callThis<uint32_t>(0x0051C720, s);
        check560 = true;
    } else {
        h2::callThis<uint32_t>(0x00520950, s, 0u);
        h2::vcall<uint32_t>(h2::rdp(s, 0x122E), 4);
        h2::callThis<uint32_t>(0x0051CCC0, s);
        const uint32_t r310 = h2::vcall<uint32_t>(s, 310);
        const uint32_t r311 = h2::vcall<uint32_t>(s, 311);
        uint32_t f = h2::rd<uint32_t>(s, 0x440);
        f = (r310 != 0 || r311 != 0) ? (f | 0x01000000u) : (f & 0xFEFFFFFFu);
        h2::wr<uint32_t>(s, 0xB61, h2::rd<uint32_t>(s, 0xB61) & 0xFFFFFFC3u);
        h2::wr<uint32_t>(s, 0x440, f);
        h2::wr<uint32_t>(s, 0x440, f & 0xFFFE1A00u);
        h2::wr<uint32_t>(s, 0x1204, 0u);

        if (static_cast<uint8_t>(h2::vcall<uint32_t>(s, 375)) != 0 && (h2::rd<uint32_t>(s, 0x440) & 0x200u) == 0) {
            const uint8_t k3 = ZHITMAN2_vf371_Key(s, 0xC9C);
            const uint8_t k7 = ZHITMAN2_vf371_Key(s, 0xCB4);
            const uint8_t k6 = ZHITMAN2_vf371_Key(s, 0xCA8);
            const uint8_t k2 = ZHITMAN2_vf371_Key(s, 0xCAC);
            const uint8_t k1 = ZHITMAN2_vf371_Key(s, 0xCA0);
            const uint8_t k5 = ZHITMAN2_vf371_Key(s, 0xCA4);
            const bool any = k6 != 0 || k2 != 0 || k1 != 0 || k5 != 0;
            const uint8_t toggle = ZHITMAN2_vf371_Key(s, 0xCDC);
            const uint8_t k4 = ZHITMAN2_vf371_Key(s, 0xCD8);
            h2::vcall<uint32_t>(h2::rdp(s, 0x122E), 5);
            if (toggle != 0) h2::wr<uint8_t>(s, 0x1161, h2::rd<uint8_t>(s, 0x1161) ^ 1u);
            const uint32_t mode = h2::rd<uint32_t>(s, 0xD90);
            if (mode == 1) h2::wr<uint8_t>(s, 0x1160, 0);
            if (k3 != 0 && k4 == 0) {
                if (mode == 0) h2::wr<uint8_t>(s, 0x1160, h2::rd<uint8_t>(s, 0x1160) == 0 ? 1 : 0);
                else if (mode == 1) h2::wr<uint8_t>(s, 0x1160, 1);  // `mov [esi+0x1160],al` with EAX == 1
                h2::wr<uint8_t>(s, 0x1161, 0);
            }
            if (h2::rd<uint8_t>(s, 0x1160) != 0) {
                if (any) h2::wr<uint8_t>(s, 0x1160, 0);
                if (h2::rd<uint8_t>(s, 0x1160) != 0) h2::wr<uint32_t>(s, 0x1204, 0x40u);
            }

            // the five-way chain: a key counts when k3 is up, bit 0x20 of byte this->0xB65 is clear and 0x005208A0 says false
            auto gate = [&]() { return k3 == 0 && (h2::rd<uint8_t>(s, 0xB65) & 0x20) == 0 && ZHITMAN2_vf371_Busy(s) == 0; };
            bool hit = true;
            if (k1 != 0 && gate()) {
                const uint8_t again = ZHITMAN2_vf371_Busy(s);
                const uint32_t prev = h2::rd<uint32_t>(s, 0xD6A);
                if (again == 0) {
                    if ((prev & 0x10000u) == 0) ZHITMAN2_vf371_SetNow(s, 0xD6E);
                    ZHITMAN2_vf371_Or440(s, 0x12000u);
                } else {
                    if ((prev & 0x2000u) == 0) ZHITMAN2_vf371_SetNow(s, 0xD6E);
                    ZHITMAN2_vf371_Or440(s, 0x2000u);
                }
            } else if (k5 != 0 && gate()) {
                const uint8_t again = ZHITMAN2_vf371_Busy(s);
                const uint32_t prev = h2::rd<uint32_t>(s, 0xD6A);
                if (again == 0) {
                    if ((prev & 0x10000u) == 0) ZHITMAN2_vf371_SetNow(s, 0xD6E);
                    ZHITMAN2_vf371_Or440(s, 0x14000u);
                } else {
                    if ((prev & 0x4000u) == 0) ZHITMAN2_vf371_SetNow(s, 0xD6E);
                    ZHITMAN2_vf371_Or440(s, 0x4000u);
                }
            } else if (k6 != 0 && gate()) {
                if ((h2::rd<uint32_t>(s, 0xD6A) & 0x2000u) == 0) ZHITMAN2_vf371_SetNow(s, 0xD6E);
                ZHITMAN2_vf371_Or440(s, 0x2000u);
            } else if (k2 != 0 && gate()) {
                if ((h2::rd<uint32_t>(s, 0xD6A) & 0x4000u) == 0) ZHITMAN2_vf371_SetNow(s, 0xD6E);
                ZHITMAN2_vf371_Or440(s, 0x4000u);
            } else if (k7 != 0) {
                if ((h2::rd<uint8_t>(s, 0xB65) & 0x20) == 0) ZHITMAN2_vf371_SetNow(s, 0x1014);
                h2::wr<uint32_t>(s, 0xB61, h2::rd<uint32_t>(s, 0xB61) | 0x20u);
                h2::wr<uint32_t>(s, 0x1204, 0x20u);
            } else {
                hit = false;
            }
            if (hit) h2::wr<uint8_t>(s, 0x1161, 0);

            // L174
            if ((h2::rd<uint32_t>(s, 0x440) & 0x6000u) == 0) {
                const uint32_t m = h2::rd<uint32_t>(s, 0x11F0);
                if (m == 1) h2::callThis<uint32_t>(0x005204F0, s);
                else if (m == 3) h2::callThis<uint32_t>(0x00520510, s);
            }
            {
                const uint32_t g = h2::rd<uint32_t>(s, 0x440);
                if ((g & 0x1E47Fu) == 0) h2::wr<uint32_t>(s, 0x440, g | 0x100u);
            }
            if ((h2::rd<uint8_t>(s, 0xD6A) & 2) != 0 && (h2::rd<uint8_t>(s, 0x440) & 6) == 0) {
                uint32_t v[3] = {0u, 0u, 0xBF800000u};               // {0, 0, -1.0f}, transformed in place by vf35
                h2::vcall<uint32_t>(s, 35, v);
                const uint32_t sw = ZHITMAN2_vf371_DotStatus(v, s, h2::g<uint32_t>(0x0063FEE0));
                if ((sw & 0x4100u) == 0 && h2::rd<uint32_t>(s, 0xD46) == 0) ZHITMAN2_vf371_SetNow(s, 0xD46);
            }
            // L244
            const uint32_t t46 = h2::rd<uint32_t>(s, 0xD46);
            if (t46 != 0) {
                const uint32_t g = h2::rd<uint32_t>(s, 0x440);
                if ((g & 0x1Fu) != 0) {
                    if (static_cast<int32_t>(h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38) - t46) > 0xA3) h2::wr<uint32_t>(s, 0xD46, 0u);
                } else {
                    if (static_cast<int32_t>(h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x38) - t46) > 0x4CC) h2::wr<uint32_t>(s, 0xD46, 0u);
                    else h2::wr<uint32_t>(s, 0x440, g | 0x80u);
                }
            }
        } else if (h2::rd<uint32_t>(s, 0x11F0) == 2) {              // L2C2
            if (ZHITMAN2_vf371_Key(s, 0xCB4) != 0) {
                if ((h2::rd<uint8_t>(s, 0xB65) & 0x20) == 0) ZHITMAN2_vf371_SetNow(s, 0x1014);
                h2::wr<uint32_t>(s, 0xB61, h2::rd<uint32_t>(s, 0xB61) | 0x20u);   // EBX = 0x20 since the prologue
                h2::wr<uint32_t>(s, 0x1204, 0x20u);
            }
            h2::callThis<uint32_t>(0x00520530, s);
        }

        // L31B
        if (h2::rd<uint8_t>(s, 0x1018) != 0) h2::wr<uint32_t>(s, 0xB61, h2::rd<uint32_t>(s, 0xB61) | 0x20u);
        if ((h2::rd<uint32_t>(s, 0x440) & 0xE07Fu) != 0) {
            const uint32_t tag = ZHITMAN2_vf371_U(h2::gaddr(0x0068F93C));
            if (static_cast<uint8_t>(h2::vcall<uint32_t>(s, 138, tag, 0u)) != 0) {
                h2::vcall<uint32_t>(s, 196, tag);
                h2::vcall<uint32_t>(s, 367);
                h2::vcall<uint32_t>(s, 194);
            }
        }
        check560 = (h2::rd<uint8_t>(s, 0x440) & 2) != 0 || (h2::rd<uint8_t>(s, 0xB61) & 0x10) != 0;
    }

    // L382
    if (check560 && (h2::rd<uint32_t>(s, 0x440) & 0x800u) != 0) h2::vcall<uint32_t>(s, 344, 0u);

    // L399
    if (h2::rd<uint8_t>(s, 0x1160) != 0) {
        const uint32_t f = h2::rd<uint32_t>(s, 0x440);
        if ((f & 2u) != 0) h2::wr<uint8_t>(s, 0x1160, 0);
        else if ((h2::rd<uint8_t>(s, 0xB61) & 0x20) != 0) h2::wr<uint8_t>(s, 0x1160, 0);
        else h2::wr<uint32_t>(s, 0x440, f | 0x400u);
    }

    // L449: the current action (this+0x1159); type 0x1000000F (pick lock) is finished here
    void* const act = h2::rdp(s, 0x1159);
    if (act != nullptr && (h2::rd<uint8_t>(s, 0x440) & 0x19) != 0) {
        if (h2::vcall<uint32_t>(act, 1) == 0x1000000Fu) {
            h2::vcall<uint32_t>(h2::rdp(s, 0x1159), 7);
            h2::vcall<uint32_t>(s, 242, h2::rd<uint32_t>(s, 0x1159));
            h2::vcall<uint32_t>(s, 131);
        }
    }

    // L48E: keep the previous flags
    {
        const uint32_t f = h2::rd<uint32_t>(s, 0x440);
        const uint32_t b = h2::rd<uint32_t>(s, 0xB61);
        h2::wr<uint32_t>(s, 0xD6A, f);
        const uint32_t n = h2::rd<uint32_t>(s, 0xB69);
        h2::wr<uint32_t>(s, 0xB65, b);
        if ((n & 2u) != 0) h2::wr<uint32_t>(s, 0x1204, 0x40u);
        else if ((n & 1u) != 0) h2::wr<uint32_t>(s, 0x1204, 0x20u);
    }

    // L4CA: this->0xD62 = now; EAX = the dword copied, or the address sys+0x38 when the copy is skipped
    uint8_t* const src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    uint8_t* const dst = s + 0xD62;
    if (dst == src) return ZHITMAN2_vf371_U(src);
    const uint32_t now = h2::rd<uint32_t>(src, 0);
    h2::wr<uint32_t>(dst, 0, now);
    return now;
}

} // namespace h2::impl
