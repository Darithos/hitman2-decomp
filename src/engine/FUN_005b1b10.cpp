// FUN_005b1b10 -- 0x005B1B10 -- (ccom.cpp, CCom Save of the packed pool) write every live record of the object's record pool to a save stream, then a terminating -1.
//
//   uint32_t __thiscall FUN_005b1b10(CCom* this, ZSaveGame* stream);       // RET 4; EAX = the result of the final stream write
//
//   used = this[0xC] ;  if (used != 0) { off = 0 ;  w = [0x006643DC] (holds 0x0042BDC0 = ZSaveGame::operator<<(int), __thiscall RET 4) ;
//       do { blk = this[8] + off ;  off += blk[0] (block size) ;  if (byte blk[4] != 0) { rec = blk + 5 ;  sz = rec[0] + rec[2] + 0xC (dwords at rec+0 and rec+8) ;  stream.vt[0x10/4 = 4](&sz, 4) ;  stream.vt[4](rec, sz) ;
//                                                                              w(stream, (int)(rec[1] - 0x006997D0) / 20) ; } } while (off < this[0xC]) ; }
//   term = -1 ; return stream.vt[4](&term, 4) ;
//   (the original overwrites its own argument slot with `sz` and writes from it; here `sz` is a local; `this[0xC]` is re-read at every loop test; 0x006997D0 is the 20-byte-entry table the records point into)
// EAX AT THE RET: the result of the LAST stream write, entered with EAX = &term (`lea eax,[esp+0x10] ; push eax`): CALLEE-EAX RULE: preload thunk (EAX = the buffer argument); lab mock = naked pass-through. The
// first write is entered with EAX = the stream's vtable pointer (`mov eax,[edi]`), the second with EAX = sz: same in the thunk calls. Stream slot 4 pops 8 (2 stack arguments): inferred from operator<<(int)
// 0x0042BDC0, which pushes (4, &value) before the same `call [eax+0x10]` and balances its stack (receiver unknown slot 4). `mov edi,edi` at 0x005B1B2E is alignment filler (pad 005B1B2E(2 bytes), skipped).
// Verified in tests/lab/FUN_005b1b10.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj][off], EAX = eaxIn, one stack argument; callee RET 4
__declspec(naked) uint32_t __stdcall FUN_005b1b10_VcallEax1(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        mov  edx, [edx + eax]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
// ECX = obj, EDX = [obj][off], EAX = eaxIn, two stack arguments (a1 first); callee RET 8
__declspec(naked) uint32_t __stdcall FUN_005b1b10_VcallEax2(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        mov  edx, [edx + eax]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_005b1b10(void* self, void* /*edx*/, void* stream) {
    uint32_t term;                                                                  // the original's local at esp+0x10
    uint32_t sz;                                                                    // the original's overwritten argument slot
    if (h2::rd<uint32_t>(self, 0xC) != 0) {
        uint32_t off = 0;
        const uint32_t wint = h2::g<uint32_t>(0x006643DC);
        do {
            const uint32_t blk = h2::rd<uint32_t>(self, 8) + off;
            const uint8_t* const b = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(blk));
            const uint32_t flag = h2::rd<uint8_t>(b, 4);
            off += h2::rd<uint32_t>(b, 0);
            if (flag != 0) {
                const uint32_t rec = blk + 5;
                const uint8_t* const r = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(rec));
                sz = h2::rd<uint32_t>(r, 8) + h2::rd<uint32_t>(r, 0) + 0xCu;
                const uint32_t vtp = h2::rd<uint32_t>(stream, 0);
                FUN_005b1b10_VcallEax2(stream, 0x10, vtp, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&sz)), 4u);
                FUN_005b1b10_VcallEax2(stream, 0x10, sz, rec, sz);
                const int32_t idx = static_cast<int32_t>(h2::rd<uint32_t>(r, 4) - 0x006997D0u) / 20;
                reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(static_cast<uintptr_t>(wint))(stream, static_cast<uint32_t>(idx));
            }
        } while (off < h2::rd<uint32_t>(self, 0xC));
    }
    term = 0xFFFFFFFFu;
    const uint32_t ta = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&term));
    return FUN_005b1b10_VcallEax2(stream, 0x10, ta, ta, 4u);
}

} // namespace h2::impl
