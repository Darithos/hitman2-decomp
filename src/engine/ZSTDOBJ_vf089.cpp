// ZSTDOBJ vtable slot 89 -- 0x004551C0 -- trace a ray/segment through the engine's geometry (renderer object g_pSysInterface+0x18A0 -> +0x1C, vtable slot 25) and copy the hit data into the argument record.
//
//   uint32_t __thiscall ZSTDOBJ_vf089(ZSTDOBJ* this, uint32_t* rec, uint32_t unused);        // RET 8 (the second argument is never read)
//
// char frame[0x60];                                        // the original's `sub esp,0x60`: the callee may write all of it (R2); layout fixed by the pointers passed below
//   frame+0x00 = rec[3], +0x04 = rec[4], +0x08 = rec[5]    // first vector  (rec+0x0C, +0x10, +0x14)
//   frame+0x0C = rec[0], +0x10 = rec[1], +0x14 = rec[2]    // second vector (rec+0x00, +0x04, +0x08)
//   frame+0x18 = 1.0f (0x3F800000)                         // in/out: fraction along the segment; frame+0x18.. is the result record the callee fills
// ok = obj->vt[0x64](&frame[0x18], [this+8], &frame[0x0C], &frame[0x00], (uint8_t)rec[+0x6C], -1)        // __thiscall, callee RET 0x18, obj = [[g_pSysInterface+0x18A0]+0x1C]
// if (AL(ok) == 0) return ok;                                    // full EAX of the callee (see Callee-EAX)
// rec[0x44/4] = 0x00424300([g_pSysInterface+0x98] /*RE-READ*/, frame[0x28]);   // GeomPtrToRef (__thiscall, RET 4: `mov ecx,[ecx+4]; jmp 0x00428370`, writes EAX on every path)
// rec+0x34 = frame[0x18];  rec+0x28 = frame[0x1C];  rec+0x2C = frame[0x20];  rec+0x30 = frame[0x24];  rec+0x3C = frame[0x58];  rec+0x40 = frame[0x5C];
// return (frame[0x24] & 0xFFFFFF00) | 1;                         // `mov eax,[esp+0x30]` (the last EAX load) then `mov al,1`
//
// Callee-EAX: the vcall's result is returned on the failure path (only AL is tested), the receiver is loaded from memory (any class), so the call goes through a naked thunk (ZSTDOBJ_vf089_Vt25)
// that preloads ECX = obj, EDX = obj's vtable, and EAX = &frame[0x18] (the original's last write to EAX before the call is `lea eax,[esp+0x38]`): a callee that returns without writing EAX
// hands that address back, as the original does. The success path overwrites EAX (the 0x00424300 result is stored, not returned).
// Global read: 0x006A8C64 (pointer, twice, unchecked). Verified in the function lab (tests/lab/ZSTDOBJ_vf089.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push p5..p0 ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- __thiscall virtual method with SIX stack arguments (RET 0x18) that may leave EAX untouched
__declspec(naked) uint32_t __stdcall ZSTDOBJ_vf089_Vt25(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
                                                        uint32_t p5) {
    __asm {
        push dword ptr [esp + 40]       // p5 (each push moves ESP by 4, so p4 ... p0 are found at the same displacement)
        push dword ptr [esp + 40]       // p4
        push dword ptr [esp + 40]       // p3
        push dword ptr [esp + 40]       // p2
        push dword ptr [esp + 40]       // p1
        push dword ptr [esp + 40]       // p0
        mov  ecx, [esp + 32]            // ecxv
        mov  eax, [esp + 36]            // eaxIn
        mov  edx, [esp + 40]            // edxIn
        call dword ptr [esp + 28]       // fn
        ret  40
    }
}
} // namespace

uint32_t __fastcall ZSTDOBJ_vf089(void* self, void* /*edx*/, void* rec, uint32_t /*unused*/) {
    uint8_t frame[0x60];
    const uint32_t a0 = rd<uint32_t>(rec, 0x00);
    const uint32_t a1 = rd<uint32_t>(rec, 0x04);
    const uint32_t a2 = rd<uint32_t>(rec, 0x08);
    const uint32_t a3 = rd<uint32_t>(rec, 0x0C);
    const uint32_t a4 = rd<uint32_t>(rec, 0x10);
    const uint32_t a5 = rd<uint32_t>(rec, 0x14);
    const uint32_t flag = rd<uint8_t>(rec, 0x6C);
    const uint32_t geom = rd<uint32_t>(self, 0x08);
    wr<uint32_t>(frame, 0x0C, a0);
    wr<uint32_t>(frame, 0x10, a1);
    wr<uint32_t>(frame, 0x14, a2);
    wr<uint32_t>(frame, 0x00, a3);
    wr<uint32_t>(frame, 0x04, a4);
    wr<uint32_t>(frame, 0x08, a5);
    wr<uint32_t>(frame, 0x18, 0x3F800000u);
    const void* const obj = rdp(rdp(h2::gp(0x006A8C64), 0x18A0), 0x1C);
    const uint32_t vt = rd<uint32_t>(obj, 0);
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x64);
    const uint32_t f = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame));
    const uint32_t r = ZSTDOBJ_vf089_Vt25(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), f + 0x18, vt, f + 0x18, geom, f + 0x0C, f, flag, 0xFFFFFFFFu);
    if ((r & 0xFFu) == 0) return r;
    const uint32_t key = rd<uint32_t>(frame, 0x28);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424300, rdp(h2::gp(0x006A8C64), 0x98), key);
    const uint32_t v1c = rd<uint32_t>(frame, 0x1C);
    const uint32_t v20 = rd<uint32_t>(frame, 0x20);
    wr<uint32_t>(rec, 0x44, ref);
    wr<uint32_t>(rec, 0x34, rd<uint32_t>(frame, 0x18));
    const uint32_t v24 = rd<uint32_t>(frame, 0x24);
    wr<uint32_t>(rec, 0x28, v1c);
    const uint32_t v58 = rd<uint32_t>(frame, 0x58);
    wr<uint32_t>(rec, 0x2C, v20);
    const uint32_t v5c = rd<uint32_t>(frame, 0x5C);
    wr<uint32_t>(rec, 0x30, v24);
    wr<uint32_t>(rec, 0x3C, v58);
    wr<uint32_t>(rec, 0x40, v5c);
    return (v24 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
