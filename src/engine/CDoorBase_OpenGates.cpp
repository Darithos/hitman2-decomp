// CDoorBase_OpenGates -- 0x004CE5A0 (doors.cpp) -- walks the entry list embedded at this+4, resolves every entry through the engine object and calls virtual slot 133 of the resolved object.
//
//   uint32_t __thiscall CDoorBase_OpenGates(void* this);    // plain RET, no stack argument; EAX = the last slot-20 result (see below)
//
//   list = this + 4;  if (list == 0) return entryEax;                                  // dead (needs this == 0xFFFFFFFC); that path never writes EAX
//   list.vf18(&it);  r = list.vf20(&it);  if (it[0] == 0) return r;                    // slots 18 (+0x48, begin) / 20 (+0x50, next): one argument = the 12-byte iterator local `it`
//   do { o = 0x00424330([[g_pSysInterface]+0x98], r);   if (o != 0) o.vf133();         // __thiscall, ONE stack argument, RET 4; slot 133 (+0x214), no argument, result ignored
//        r = list.vf20(&it);  } while (it[0] != 0);
//   return r;
// Vtables: none stored here; slot numbers = (call offset)/4; receivers: the embedded list at this+4 and the resolved object o: "receiver unknown slot 18 / 20 / 133".
// Alignment filler inside the size: NOP at 0x004CE5CB (1 byte) and LEA ESP,[ESP] at 0x004CE5CC (4 bytes) before the loop label: not reproduced by this C++ version (the original executes them).
//
// EAX AT THE RET (callee-EAX rule): the slot-20 results reach EAX, so slots 18 / 20 are called through a naked thunk (VEax1) that enters the callee with the original's EAX: slot 18: the vtable pointer
// [list]; the first slot 20: &it (`lea eax,[esp+4]`); the loop's slot 20: the vtable pointer (`mov eax,[esi]`). R2: `it` is 12 bytes (frame `sub esp,0xC`), volatile.
// Globals: g_pSysInterface 0x006A8C64 (pointer, re-read every round, unchecked).
// Verified in tests/lab/CDoorBase_OpenGates.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov edx, [ecx] ; mov eax, eaxIn ; push arg ; call [edx + slotOff]   -- a virtual call with one stack argument (RET 4) that enters with the original's EAX.
__declspec(naked) uint32_t __stdcall CDBOG_VEax1(uint32_t /*obj*/, uint32_t /*slotOff*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
inline uint32_t A(const volatile void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall CDoorBase_OpenGates(void* self, uint32_t entryEax) {
    volatile uint32_t it[3];                                        // the iterator local (12 bytes)
    const uint32_t list = A(self) + 4u;
    if (list == 0u) return entryEax;
    CDBOG_VEax1(list, 0x48, A(it), h2::rd<uint32_t>(P(list), 0));
    uint32_t r = CDBOG_VEax1(list, 0x50, A(it), A(it));
    if (it[0] == 0u) return r;
    do {
        void* const o = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), r);
        if (o != nullptr) h2::vcall<uint32_t>(o, 133);
        r = CDBOG_VEax1(list, 0x50, A(it), h2::rd<uint32_t>(P(list), 0));
    } while (it[0] != 0u);
    return r;
}

} // namespace h2::impl
