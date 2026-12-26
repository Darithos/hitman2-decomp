// FUN_005ca3e0 -- 0x005CA3E0 -- zanimfile: SAVE of an object with five fields to a stream through global function pointers.
//
//   uint32_t __thiscall FUN_005ca3e0(void* this, void* stream);   // RET 4 (no direct caller measured here); ECX read (ESI = this)
//
//   w_ptr = *(fn*)0x006643F8 (EBX, read at entry), w_dw = *(fn*)0x006643F4 (EBP, read after the first call); each is a __thiscall(stream, value) RET 4 function.
//   w_ptr(stream, this) ; w_dw(stream, [this+0xC]) ; w_ptr(stream, this+0x10) ; w_ptr(stream, this+0x1C) ; return w_dw(stream, [this+0x28]) ;
// EAX AT THE RET: the result of the last call (pointed-to function; the pointer dwords are constants in .rdata, no callee-EAX preload, limit noted in the lab test).
// Not naked: plain C++ (the calls are indirect calls through .rdata dwords, mocked in the test by patching the dwords).
// Verified in the function lab (tests/lab/FUN_005ca3e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca3e0(void* self, void* /*edx*/, void* stream) {
    const uintptr_t wPtr = h2::g<uint32_t>(0x006643F8);
    h2::callThis<uint32_t>(wPtr, stream, (uint32_t)(uintptr_t)self);
    const uintptr_t wDw = h2::g<uint32_t>(0x006643F4);
    h2::callThis<uint32_t>(wDw, stream, h2::rd<uint32_t>(self, 0xC));
    h2::callThis<uint32_t>(wPtr, stream, (uint32_t)((uintptr_t)self + 0x10));
    h2::callThis<uint32_t>(wPtr, stream, (uint32_t)((uintptr_t)self + 0x1C));
    return h2::callThis<uint32_t>(wDw, stream, h2::rd<uint32_t>(self, 0x28));
}

} // namespace h2::impl
