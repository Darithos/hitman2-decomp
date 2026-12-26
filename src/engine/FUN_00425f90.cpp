// FUN_00425f90 -- 0x00425F90 -- eventlist.cpp: dump an iterable engine list into the stream `stm`: tag 0xF, then every value produced by iterating the list, then the terminator 0xFFFFFFFF.
//
//   uint32_t __stdcall FUN_00425f90(void* stm);     // RET 4: ECX is overwritten before it is read (`mov ecx,esi`), no register input; one stack argument (the stream object)
//
//   stm.vf2(0xF) ;                                                  // call [vt+8], one argument (RET 4 family)
//   it = [[g_pSysInterface + 0x98] + 8] ;                            // list object (read through the global; re-read EVERY time, the original reloads it after each call)
//   if (it != 0) {
//       it.vf18(&iter) ;                                             // call [vt+0x48]: begin, out parameter = the local iterator slot at esp+8 (12 bytes of room inside the frame)
//       v = [[[g]+0x98]+8].vf20(&iter) ;                             // call [vt+0x50]: next, returns the value (stored in the argument slot, i.e. kept in a variable)
//       while (iter[0] != 0) { stm.vf4(&v, 4) ;                      // call [vt+0x10]: write 4 bytes
//                              v = [[[g]+0x98]+8].vf20(&iter) ; }
//   }
//   tmp = 0xFFFFFFFF ; return stm.vf4(&tmp, 4) ;                    // the last call's EAX is the function's EAX
//
// Frame (R2): the original reserves 0x10 bytes (`sub esp,0x10`): +4 = the terminator slot (written with -1), +8.. = the iterator out area passed to vf18 / vf20: this version keeps a
// 16-byte local array and passes the same relative addresses (terminator = frame[0], iterator = &frame[1], 12 bytes of room).
// EAX at the RET = the result of the final vf4 call, which is entered with EAX = the vtable pointer (`mov eax,[esi]`): a naked preload thunk. The vf20 calls are entered with EAX = the iterator
// pointer (first call, `lea eax,[esp+8]`) and the vtable pointer (the call inside the loop, `mov eax,[ecx]`): both go through preload thunks, their value is written to the stream.
// The slot pop counts: every pushed argument is popped by the very next call (no leftover pushes); receiver classes not narrowed (the stream's vf4 takes (ptr, 4) = 2, vf2 one, vf18 / vf20 one).
// Verified in the function lab (tests/lab/FUN_00425f90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ecx = obj ; eax = [ecx] ; push 4 ; push ptr ; call [eax+0x10]   (EAX = vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5F90_Call4(void* /*obj*/, void* /*ptr*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 4
        push dword ptr [esp + 12]
        call dword ptr [eax + 0x10]
        ret  8
    }
}
// ecx = obj ; edx = [ecx] ; eax = ptr ; push eax ; call [edx+0x50]   (EAX = ptr at the call)
__declspec(naked) uint32_t __stdcall F5F90_Call20a(void* /*obj*/, void* /*ptr*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push eax
        call dword ptr [edx + 0x50]
        ret  8
    }
}
// ecx = obj ; eax = [ecx] ; push ptr ; call [eax+0x50]   (EAX = vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5F90_Call20b(void* /*obj*/, void* /*ptr*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x50]
        ret  8
    }
}
inline void* F5F90_It() { return h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 8); }
} // namespace

uint32_t __fastcall FUN_00425f90(void* /*ecx*/, void* /*edx*/, void* stm) {
    uint32_t frame[4];
    h2::vcall<uint32_t>(stm, 2, 0xFu);
    void* it = F5F90_It();
    if (it != nullptr) {
        h2::vcall<uint32_t>(it, 18, &frame[1]);
        uint32_t v = F5F90_Call20a(F5F90_It(), &frame[1]);
        if (frame[1] != 0u) {
            do {
                h2::vcall<uint32_t>(stm, 4, &v, 4u);
                v = F5F90_Call20b(F5F90_It(), &frame[1]);
            } while (frame[1] != 0u);
        }
    }
    frame[0] = 0xFFFFFFFFu;
    return F5F90_Call4(stm, &frame[0]);
}

} // namespace h2::impl
