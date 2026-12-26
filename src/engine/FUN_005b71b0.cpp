// FUN_005b71b0 -- 0x005B71B0 -- iozip.cpp: seek of the embedded stream object at this+4: new position = off, pos + off or end + off by `mode`, clamped to [0, end].
//
//   uint32_t __thiscall FUN_005b71b0(void* this, void* obj, int off, int mode);    // RET 0xC; EAX = the new position (all of EAX), or the handler's EAX on the error path
//
//   o = this + 4;                                    obj (arg 1) must equal o, else the error path:
//   error path: handler = *(*(0x006643D4)) (0x006643D4 = .rdata constant 0x006A8C88, the address of the handler-pointer global); handler != 0 -> `call handler` (ECX = this, EDX = 0x006A8C88, EAX = handler,
//               no stack args) and return its EAX as it leaves it (naked preload thunk); handler == 0 -> INT3 (the LAST byte of the function, 0x005B7213; not driven: cov_waiver +0x63).
//   o+4 = position, o+8 = end:   mode 0: pos = off;  mode 1: pos = o[4] + off;  mode 2: pos = o[8] + off;  other modes: pos unchanged (the store is skipped);
//   if (mode in 0..2) o[4] = pos;  if ((int)o[4] > (int)o[8]) o[4] = o[8];   if ((int)o[4] < 0) o[4] = 0;   return o[4];      (every field re-read from memory as in the original)
//
// Globals: 0x006643D4 .rdata constant; the handler-pointer global 0x006A8C88 is declared (and read) by the lab test.
// Verified in the function lab (tests/lab/FUN_005b71b0.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// call handler with ECX = this, EDX = the global's address, EAX = handler (nothing pushed); returns EAX as the handler leaves it
__declspec(naked) uint32_t __stdcall FUN_005b71b0_CallHandler(uint32_t /*handler*/, uint32_t /*ecxv*/, uint32_t /*edxv*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call eax
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005b71b0(void* self, void* /*edx*/, uint32_t obj, uint32_t off, uint32_t mode) {
    uint8_t* const o = static_cast<uint8_t*>(self) + 4;
    if (obj != static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o))) {
        const uint32_t pg = h2::g<uint32_t>(0x006643D4);
        const uint32_t handler = h2::g<uint32_t>(pg);
        if (handler == 0u) {
            __debugbreak();
            return 0u;
        }
        return FUN_005b71b0_CallHandler(handler, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), pg);
    }
    if (mode == 0u) {
        h2::wr<uint32_t>(o, 4, off);
    } else if (mode == 1u) {
        h2::wr<uint32_t>(o, 4, h2::rd<uint32_t>(o, 4) + off);
    } else if (mode == 2u) {
        h2::wr<uint32_t>(o, 4, h2::rd<uint32_t>(o, 8) + off);
    }
    const int32_t end = static_cast<int32_t>(h2::rd<uint32_t>(o, 8));
    if (static_cast<int32_t>(h2::rd<uint32_t>(o, 4)) > end) h2::wr<uint32_t>(o, 4, static_cast<uint32_t>(end));
    if (static_cast<int32_t>(h2::rd<uint32_t>(o, 4)) < 0) h2::wr<uint32_t>(o, 4, 0u);
    return h2::rd<uint32_t>(o, 4);
}

} // namespace h2::impl
