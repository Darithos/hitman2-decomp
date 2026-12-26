// ZSaveGame vtable slot 9 -- 0x0042B070 -- AddSafePointer(void* p): write a (kind, offset) pair for a pointer into the save stream, the kind telling which memory region p lies in.
//
//   uint32_t __thiscall ZSaveGame_AddSafePointer(ZSaveGame* this, void* p);      // RET 4; the Ghidra signature says void, but EAX = the result of the LAST vf3 call (see below)
//
// kind = 0; off = 0;
// if (p == 0) kind = 1;                                                           // off stays 0
// else {
//     engine = [[0x006A8C64] + 0x98];                                             // g_pSysInterface (pointer, unchecked), read #1; ECX = engine stays alive through both region tests
//     base = engine->+0x1C47 (unaligned dword);
//     if (p >= base (unsigned) && base != 0 && p < base + (*(uint32_t*)(base - 8) & 0x1FFFFFFF)) { kind = 2; off = p - 0x0041C1B0(engine); }      // 0x41C1B0: `mov eax,[ecx+0x1C47]; ret`; the header is read ONLY when the first two tests pass
//     else {
//         base = engine->+0x40;
//         if (the same three tests) { kind = 3; off = p - 0x0041C1C0(engine); }                                                                      // 0x41C1C0: `mov eax,[ecx+0x40]; ret`
//         else {
//             holder = [[[0x006A8C64] + 0x18A0] + 0x18];                          // g_pSysInterface RE-READ
//             if (holder->vf5(p) & 0xFF) {                                        // [holder]+0x14, RET 4, only AL tested
//                 holder = [[[0x006A8C64] + 0x18A0] + 0x18];                      // RE-READ again
//                 kind = 4; off = holder->vf4(p);                                 // [holder]+0x10, RET 4; EAX at the call = the sys pointer just loaded (full EAX result kept)
//             }
//         }
//     }
// }
// this->vf3(kind);  return this->vf3(off);                                        // [this]+0xC = ZSaveGame_Add (RET 4); the vtable is read fresh before each call
//
// Callee-EAX: slot 3 of ZSaveGame is 0x0042AE60 (the only vtable that holds this class; non-leaky, see ZSaveGame_Add.cpp), 0x41C1B0 / 0x41C1C0 are `mov eax,[ecx+..]; ret`. The holder is an
// unknown class: slot 5 is non-leaky in every class (and only AL is tested), slot 4 has leaky targets in other classes (0x47E340, 0x5ADF70), so the vf4 call goes through a naked preload
// thunk with EAX = the sys pointer the original loaded right before (`mov eax,[0x6a8c64]` ... `call [edx+0x10]`), and its result is the offset written to the stream.
// Locals: the original keeps `this` in a stack slot (spill only). Global: 0x006A8C64 (pointer, read 3 times: once for the engine, once per holder fetch). Verified in the function lab
// (tests/lab/ZSaveGame_AddSafePointer.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSaveGame_AddSafePointer_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline void* ZSaveGame_AddSafePointer_holder(void* sysp) { return h2::rdp(h2::rdp(sysp, 0x18A0), 0x18); }
// cmp p,base ; jc no ; test base,base ; jz no ; header = [base-8] & 0x1FFFFFFF ; cmp p, base + header ; jnc no     (the header is read only after the first two tests, as in the original)
bool ZSaveGame_AddSafePointer_inRegion(uint32_t p, uint32_t base) {
    if (p < base) return false;
    if (base == 0) return false;
    const uint32_t header = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(base - 8u)), 0) & 0x1FFFFFFFu;
    return p < base + header;
}
} // namespace

uint32_t __fastcall ZSaveGame_AddSafePointer(void* self, void* /*edx*/, uint32_t p) {
    uint32_t kind = 0;
    uint32_t off = 0;
    if (p == 0) {
        kind = 1;
    } else {
        void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        uint32_t base = h2::rd<uint32_t>(engine, 0x1C47);
        if (ZSaveGame_AddSafePointer_inRegion(p, base)) {
            kind = 2;
            off = p - h2::callThis<uint32_t>(0x0041C1B0, engine);
        } else {
            base = h2::rd<uint32_t>(engine, 0x40);
            if (ZSaveGame_AddSafePointer_inRegion(p, base)) {
                kind = 3;
                off = p - h2::callThis<uint32_t>(0x0041C1C0, engine);
            } else {
                void* const sys1 = h2::gp(0x006A8C64);
                void* const holder1 = ZSaveGame_AddSafePointer_holder(sys1);
                const uint32_t al = h2::vcall<uint32_t>(holder1, 0x14 / 4, p);
                if ((al & 0xFFu) != 0) {
                    void* const sys2 = h2::gp(0x006A8C64);
                    void* const holder2 = ZSaveGame_AddSafePointer_holder(sys2);
                    kind = 4;
                    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(holder2, 0))), 0x10);
                    off = ZSaveGame_AddSafePointer_CallEax1(static_cast<uintptr_t>(fn), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(holder2)),
                                                            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys2)), p);
                }
            }
        }
    }
    h2::vcall<uint32_t>(self, 0xC / 4, kind);
    return h2::vcall<uint32_t>(self, 0xC / 4, off);
}

} // namespace h2::impl
