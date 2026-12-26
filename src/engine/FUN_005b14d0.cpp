// FUN_005b14d0 -- 0x005B14D0 -- (ccom.cpp, CCom Save) write every record of the object's record list to a save stream, then a terminating -1.
//
//   uint32_t __thiscall FUN_005b14d0(CCom* this, ZSaveGame* stream);       // RET 4; EAX = the result of the final stream write
//
//   list = this + 0x4008 (list member object, vtable 0x0063B438 stored by its constructor 0x005AE590 at 0x005B1291) ;
//   if (list != 0) { list.vt[0x48/4 = 18](&iter) ;  rec = list.vt[0x50/4 = 20](&iter) ;
//       while (iter[0] != 0) { sz = rec[0] + rec[2] + 0xC (dwords at +0 and +8) ;  stream.vt[0x10/4 = 4](&sz, 4) ;  stream.vt[4](rec, sz) ;  w = [0x006643DC] (holds 0x0042BDC0 = ZSaveGame::operator<<(int), __thiscall RET 4) ;
//                              w(stream, (int)(rec[1] - 0x006997D0) / 20) ;  rec = list.vt[20](&iter) ; } }
//   term = -1 ; return stream.vt[4](&term, 4) ;
//   (the original overwrites its own argument slot with `sz` and writes from it: `lea eax,[esp+0x28]`; here `sz` is a local; 0x006997D0 is the table the records point into (20 bytes per entry))
// iter is a 12-byte stack record next to the 4-byte `term` local (`sub esp,0x10` frame, locals contiguous: term at +0, iter at +4; R2: the local array has the same size).
// EAX AT THE RET: the result of the LAST stream write, entered with EAX = &term (`lea eax,[esp+0x10] ; push eax`): CALLEE-EAX RULE: preload thunk (EAX = the buffer argument); lab mock = naked pass-through. The
// slot-20 calls are entered with EAX = &iter, the second write with EAX = sz (`mov eax,[esp+0x24]`): same in the thunk calls. Stream slot 4 pops 8 (2 stack arguments): inferred from operator<<(int) 0x0042BDC0, which
// pushes (4, &value) before the same `call [eax+0x10]` and balances its stack; the stream's class is not known (receiver unknown slot 4).
// Verified in tests/lab/FUN_005b14d0.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ECX = obj, EDX = [obj][off], EAX = eaxIn, one stack argument; callee RET 4
__declspec(naked) uint32_t __stdcall FUN_005b14d0_VcallEax1(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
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
__declspec(naked) uint32_t __stdcall FUN_005b14d0_VcallEax2(void* /*obj*/, uint32_t /*byteOff*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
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

uint32_t __fastcall FUN_005b14d0(void* self, void* /*edx*/, void* stream) {
    uint32_t frame[4];                                                              // frame[0] = term (-1), frame[1..3] = iter
    uint32_t sz;                                                                    // the original's overwritten argument slot
    const uint32_t listAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x4008u;
    if (listAddr != 0) {
        void* const list = reinterpret_cast<void*>(static_cast<uintptr_t>(listAddr));
        uint32_t* const iter = frame + 1;
        const uint32_t ia = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(iter));
        h2::vcall<uint32_t>(list, 18, static_cast<void*>(iter));                    // slot 0x48 / 4: reset the iterator
        uint32_t rec = FUN_005b14d0_VcallEax1(list, 0x50, ia, ia);                 // slot 0x50 / 4 = 20: next (EAX = &iter)
        if (iter[0] != 0) {
            const uint32_t wint = h2::g<uint32_t>(0x006643DC);
            do {
                const uint8_t* const r = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(rec));
                sz = h2::rd<uint32_t>(r, 8) + h2::rd<uint32_t>(r, 0) + 0xCu;
                const uint32_t sa = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&sz));
                FUN_005b14d0_VcallEax2(stream, 0x10, sa, sa, 4u);
                FUN_005b14d0_VcallEax2(stream, 0x10, sz, rec, sz);
                const int32_t idx = static_cast<int32_t>(h2::rd<uint32_t>(r, 4) - 0x006997D0u) / 20;
                reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(static_cast<uintptr_t>(wint))(stream, static_cast<uint32_t>(idx));
                rec = FUN_005b14d0_VcallEax1(list, 0x50, ia, ia);
            } while (iter[0] != 0);
        }
    }
    frame[0] = 0xFFFFFFFFu;
    const uint32_t ta = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&frame[0]));
    return FUN_005b14d0_VcallEax2(stream, 0x10, ta, ta, 4u);
}

} // namespace h2::impl
