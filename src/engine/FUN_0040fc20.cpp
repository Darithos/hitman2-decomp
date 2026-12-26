// FUN_0040fc20 -- 0x0040FC20 -- convert a FILETIME (two stack dwords) to a SYSTEMTIME: FileTimeToLocalFileTime into the global 0x006A5AB8, then FileTimeToSystemTime into the caller's buffer.
//
//   uint32_t __thiscall FUN_0040fc20(void* this /*unused*/, uint32_t ftLow, uint32_t ftHigh, void* systemTime);   // RET 0xC: three stack arguments; ECX not read; vtable slot 11 of the class at 0x0063BA40 (data ref 0x0063BA6C)
//
//   FileTimeToLocalFileTime(&{ftLow, ftHigh} /*the two argument dwords, read as 8 bytes*/, (FILETIME*)0x006A5AB8);   // call [0x0063B0A0], __stdcall, 2 arguments (pushed 0x6A5AB8 first, then &ftLow); result dead
//   r = FileTimeToSystemTime((FILETIME*)0x006A5AB8, systemTime);                                                    // call [0x0063B09C], __stdcall, 2 arguments (pushed systemTime, then 0x6A5AB8)
//   return (r & 0xFFFFFF00) | (r != 0);                              // `test eax,eax ; setnz al`: ONLY AL is written, EAX bits 8..31 stay the API's result
//
// 0x006A5AB8 is an 8-byte FILETIME in .data, passed by ADDRESS only (gaddr; this function never reads or writes it itself; the first API writes it, the second reads it).
// The original passes the ADDRESS of its first two stack argument slots (the API reads 8 bytes there); a local pair {ftLow, ftHigh} holds the same 8 bytes (the API only reads them, and a compiler may not keep
// two parameters adjacent once the function is inlined).
// Both IAT slots are read at their calls. The lab points them at logging __stdcall mocks (the real APIs never run; see the test header).
// Verified in the function lab (tests/lab/FUN_0040fc20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040fc20(void* /*ecx*/, void* /*edx*/, uint32_t ftLow, uint32_t ftHigh, void* systemTime) {
    typedef uint32_t(__stdcall * FileTimeToLocalFileTime_t)(const void*, void*);
    typedef uint32_t(__stdcall * FileTimeToSystemTime_t)(const void*, void*);
    uint32_t ft[2] = {ftLow, ftHigh};                                // the original passes the address of its two argument slots; a local pair is the same 8 readable bytes (the API only reads them)
    reinterpret_cast<FileTimeToLocalFileTime_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B0A0)))(ft, h2::gaddr(0x006A5AB8));
    const uint32_t r = reinterpret_cast<FileTimeToSystemTime_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B09C)))(h2::gaddr(0x006A5AB8), systemTime);
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);
}

} // namespace h2::impl
