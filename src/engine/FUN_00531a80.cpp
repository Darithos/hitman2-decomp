// FUN_00531a80 -- 0x00531A80 -- sysmemnew.h (inline): find the idx-th entry of a name table by id (the inverse of 0x005312B0).
//
//   uint32_t __fastcall FUN_00531a80(uint32_t id /*ECX*/, void* /*edx*/);   // ECX = id is read first (`mov edi,ecx`); EDX is written before it is read; no stack argument, plain RET
//
//   hi = id >> 16;  idx = id & 0xFFFF;                                      // (the 0x42 path keeps edi = id & 0xFFFF as well)
//   obj = [[g_pSysInterface] + 0x1704];                                      // the table object; slot 29 (0x74/4, receiver class unknown, 1 stack argument assumed RET 4) returns the entry array of record n
//   arr = (hi == 0x42) ? obj->slot29(0)  :  hi == 0 ? obj->slot29(0)  :  hi == 1 ? obj->slot29(1)  :  hi == 2 ? obj->slot29(2)  :  (the id itself, taken as a pointer to an entry array);
//   hi == 0x42: walk record 0, 1, 2, ... (each fetched with obj->slot29(n), g_pSysInterface re-read before every call) until the entry has been found; a null array ends the walk with 0.
//   an entry array is a list of 12-byte entries {char* name, ...} that ends at the first entry whose NEXT name pointer is 0; `j` counts the entries stepped over and idx is decremented once per
//   step (and once per record on the 0x42 path): found when idx reaches 0 before the decrement -> return arr + 12*j ; not found -> 0.
//   For hi != 0x42 the array is walked once; an array whose first name pointer is 0 gives 0.
//
// Written as C++ (loops); the slot-29 calls go through a small naked thunk that enters the callee with the original's EAX (callee-EAX rule; the result is used as a pointer and returned
// via `lea eax,[eax+ecx*4]`). EAX at the RET is fully written on every path (`xor eax,eax` or the lea). A null result of slot 29 on the 0x42 path returns 0; on the other paths the original dereferences it (crash), the lab does not drive that.
// Globals: 0x006A8C64 (g_pSysInterface, unchecked pointer) read once per call of slot 29. EDX is not read after any call (every use is after `xor edx,edx` / a reload).
// receiver unknown slot 29 (object at [g_pSysInterface+0x1704]).
// Verified in the function lab (tests/lab/FUN_00531a80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// Slot 29 (+0x74) of the table object, entered with the ORIGINAL's EAX (callee-EAX rule: the slot target may return without writing EAX, then the result is the entry EAX).
// __fastcall(obj = ECX, arg = EDX, eaxIn on the stack): `mov eax,eaxIn ; push arg ; mov edx,[ecx] ; call [edx+0x74]` (the callee pops arg).
__declspec(naked) void* __fastcall FUN_00531a80_Slot29(void* /*obj*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        push edx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x74]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00531a80(uint32_t id, void* /*edx*/) {
    const uint32_t hi = id >> 16;
    uint32_t idx = id & 0xFFFFu;
    void* arr;
    uint32_t j;
    if (hi == 0x42) {
        uint32_t rec = 1;
        const uint32_t sys0 = h2::g<uint32_t>(0x006A8C64);
        void* obj = h2::rdp(reinterpret_cast<void*>(static_cast<uintptr_t>(sys0)), 0x1704);
        arr = FUN_00531a80_Slot29(obj, 0u, sys0);                         // eax at the call = g_pSysInterface
        for (;;) {
            if (arr == nullptr) return 0u;
            j = 0;
            if (h2::rd<uint32_t>(arr, 0) != 0) {
                const uint8_t* e = static_cast<const uint8_t*>(arr);
                for (;;) {
                    const uint32_t t = idx;
                    --idx;
                    if (t == 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arr)) + j * 12u;
                    const uint32_t nx = h2::rd<uint32_t>(e, 0xC);
                    e += 0xC;
                    ++j;
                    if (nx == 0) break;
                }
            }
            obj = h2::rdp(h2::gp(0x006A8C64), 0x1704);
            const uint32_t a = rec;
            --idx;
            ++rec;
            arr = FUN_00531a80_Slot29(obj, a, a);                            // eax at the call = the record number (`mov eax,esi`)
        }
    }
    if (hi == 0) {
        void* const obj = h2::rdp(h2::gp(0x006A8C64), 0x1704);
        arr = FUN_00531a80_Slot29(obj, 0u, h2::rd<uint32_t>(obj, 0));       // eax at the call = the object's vtable pointer (`mov eax,[ecx]`)
    } else if (hi == 1) {
        void* const obj = h2::rdp(h2::gp(0x006A8C64), 0x1704);
        arr = FUN_00531a80_Slot29(obj, 1u, 1u);                              // eax at the call = 1 (`push eax` of the compared hi)
    } else if (hi == 2) {
        const uint32_t sys0 = h2::g<uint32_t>(0x006A8C64);
        void* const obj = h2::rdp(reinterpret_cast<void*>(static_cast<uintptr_t>(sys0)), 0x1704);
        arr = FUN_00531a80_Slot29(obj, 2u, sys0);                            // eax at the call = g_pSysInterface (`mov eax,[0x6a8c64]`)
    } else {
        arr = reinterpret_cast<void*>(static_cast<uintptr_t>(id));
    }
    j = 0;
    if (h2::rd<uint32_t>(arr, 0) == 0) return 0u;
    const uint8_t* e = static_cast<const uint8_t*>(arr);
    for (;;) {
        const uint32_t t = idx;
        --idx;
        if (t == 0) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arr)) + j * 12u;
        const uint32_t nx = h2::rd<uint32_t>(e, 0xC);
        e += 0xC;
        ++j;
        if (nx == 0) return 0u;
    }
}

} // namespace h2::impl
