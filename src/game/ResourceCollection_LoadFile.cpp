// ResourceCollection_LoadFile -- 0x0042A7F0 -- locale.cpp: ask the file system object [0x006A8C60] (virtual slot 12) for the size of the file `name`; when it is positive, free the old buffer
// [this+4], allocate `size` bytes and let the same object (virtual slot 23) read the file into it.
//
//   uint32_t __thiscall ResourceCollection_LoadFile(void* this, uint32_t name);   // RET 4; EAX = the LAST virtual call's result in full (slot 12's when size <= 0, else slot 23's)
//
//   size = fs->vf12(name, 0);                          // call [[fs]+0x30], TWO stack arguments (pushed 0 then name); EAX at the call = the vtable pointer
//   if ((int32_t)size <= 0) return size;               // `jle`: EAX = that result untouched
//   if ([this+4]) 0x004029D0([this+4]);                // operator delete: __cdecl, `push ; call ; add esp,4`
//   buf = 0x004DFA10(size);                            // allocator: __cdecl, one argument (`add esp,4`)
//   [this+4] = buf;
//   return fs->vf23(name, buf, size, 0, 0);            // call [[fs]+0x5C] with fs RE-READ from the global, FIVE stack arguments (pushed 0, 0, size, buf, name); EAX at the call = buf
//
// Virtual calls: both on the global object [0x006A8C60] (receiver class not visible: receiver unknown slot 12 / slot 23; the original balances 2 resp. 5 pushed arguments itself). Both results
// reach EAX, so both go through naked preload thunks that enter the callee with the original's EAX (vtable pointer / the allocation result). Global: 0x006A8C60 (read twice, object pointer).
// Verified in the function lab (tests/lab/ResourceCollection_LoadFile.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](fs) ; mov eax,[ecx] ; push 0 ; push name ; call [eax+0x30] ; ret 8        (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall RCLF_V12(void* /*fs*/, uint32_t /*name*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0
        push dword ptr [esp + 12]
        call dword ptr [eax + 30h]
        ret  8
    }
}
// mov ecx,[esp+4](fs) ; mov eax,[esp+8](buf) ; mov edx,[ecx] ; push 0 ; push 0 ; push size ; push eax ; push name ; call [edx+0x5C] ; ret 16
__declspec(naked) uint32_t __stdcall RCLF_V23(void* /*fs*/, uint32_t /*buf*/, uint32_t /*name*/, uint32_t /*size*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push 0
        push 0
        push dword ptr [esp + 24]
        push eax
        push dword ptr [esp + 28]
        call dword ptr [edx + 5Ch]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ResourceCollection_LoadFile(void* self, void* /*edx*/, uint32_t name) {
    const uint32_t size = RCLF_V12(h2::gp(0x006A8C60), name);
    if (static_cast<int32_t>(size) <= 0) return size;
    void* const old = h2::rdp(self, 4);
    if (old) h2::callCdecl<uint32_t>(0x004029D0, old);
    const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, size);
    h2::wr<uint32_t>(self, 4, buf);
    return RCLF_V23(h2::gp(0x006A8C60), buf, name, size);
}

} // namespace h2::impl
