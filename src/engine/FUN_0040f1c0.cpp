// FUN_0040f1c0 -- 0x0040F1C0 -- write a buffer to a file handle (KERNEL32!WriteFile) and report whether the call succeeded.
//
//   uint32_t __thiscall FUN_0040f1c0(void* this /*unused*/, uint32_t handle, const void* buf, uint32_t count);   // RET 0xC: three stack arguments; ECX not read; vtable slot 14 of the class at 0x0063BA40 (data ref 0x0063BA78)
//
//   r = WriteFile(handle, buf, count, &count, 0);                    // call [0x0063B060], __stdcall, 5 arguments; lpNumberOfBytesWritten = the ADDRESS OF THE THIRD STACK ARGUMENT (`lea eax,[esp+0x10]`): the API stores the count there
//   return (r & 0xFFFFFF00) | (r != 0);                              // `test eax,eax ; setnz al`: ONLY AL is written, EAX bits 8..31 stay the API's result
//
// `count` is passed by value AND by address in one call; the address of the parameter is the caller-pushed slot, so the written byte count lands where the original puts it (dead afterwards).
// The IAT slot is read at the call. The lab points it at a logging __stdcall mock that also stores through the pointer (the real API never runs; see the test header).
// Verified in the function lab (tests/lab/FUN_0040f1c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040f1c0(void* /*ecx*/, void* /*edx*/, uint32_t handle, const void* buf, uint32_t count) {
    typedef uint32_t(__stdcall * WriteFile_t)(uint32_t, const void*, uint32_t, uint32_t*, void*);
    const uint32_t r = reinterpret_cast<WriteFile_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B060)))(handle, buf, count, &count, nullptr);
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);
}

} // namespace h2::impl
