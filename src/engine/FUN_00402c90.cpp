// FUN_00402c90 -- 0x00402C90 -- startup.cpp (engine/startup/_ps2): the name of a Win32 exception code, for the crash report.
//
//   const char* __fastcall FUN_00402c90(const EXCEPTION_RECORD* rec);   // ECX = rec (read first: `mov edx,[ecx]`), no stack arguments, plain RET
//
// code = rec->ExceptionCode ([rec+0]). A known code returns the address of a constant string in .data (0x0068088C..0x00680B0C). EXCEPTION_ACCESS_VIOLATION (0xC0000005)
// formats wsprintfA(0x006A5380, 0x00680A50, rec[0x14] ? 0x00680A78 : 0x00680A6C, rec[0x18]) (the access kind and the faulting address) and returns the buffer 0x006A5380;
// an unknown code formats wsprintfA(0x006A5380, 0x006808CC, code) and returns the buffer too. wsprintfA is called through its IAT slot 0x0063B270 (USER32, __cdecl
// variadic: the caller pops, `add esp,0x10` / `add esp,0xC`). EAX = the string address in full on every path (EDX = the code is a scratch write, not an output).
// The original compiles the switch as a compare tree plus one jump table `jmp [eax*4+0x00402E60]` for 0xC000008C..0xC0000096 (the float / integer exceptions):
// jump table -> switch (every index and the default driven by the test).
// Convention: only one caller (0x00402EBA in FUN_00402e90) and a data reference; ECX is the only input, written as __fastcall with the unread EDX placeholder.
// Globals: only ADDRESSES of .data strings / the buffer (no access by this function). Verified in tests/lab/FUN_00402c90.cpp at FNLAB_PC=24 and 53.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00402c90(const void* rec, void* /*edx*/) {
    typedef int(__cdecl * WsprintfFn)(void*, const void*, ...);
    const uint32_t code = h2::rd<uint32_t>(rec, 0);
    switch (code) {
        case 0x00000000u: return 0x00680B04u;
        case 0x00000080u: return 0x00680B0Cu;
        case 0x000000C0u: return 0x00680AF8u;
        case 0x00000102u: return 0x00680AF0u;
        case 0x00000103u: return 0x00680AE8u;
        case 0x40000005u: return 0x00680AA0u;
        case 0x80000001u: return 0x00680AB8u;
        case 0x80000002u: return 0x00680AD0u;
        case 0x80000003u: return 0x00680A94u;
        case 0x80000004u: return 0x00680A44u;
        case 0xC0000005u: {
            const uint32_t kind = h2::rd<uint32_t>(rec, 0x14) != 0 ? 0x00680A78u : 0x00680A6Cu;
            const WsprintfFn wsp = reinterpret_cast<WsprintfFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B270)));
            wsp(h2::gaddr(0x006A5380), h2::gaddr(0x00680A50), kind, h2::rd<uint32_t>(rec, 0x18));
            return 0x006A5380u;
        }
        case 0xC0000006u: return 0x00680A84u;
        case 0xC0000008u: return 0x00680A34u;
        case 0xC0000017u: return 0x006809F8u;
        case 0xC000001Du: return 0x00680A04u;
        case 0xC0000025u: return 0x00680A18u;
        case 0xC0000026u: return 0x006809E4u;
        case 0xC000008Cu: return 0x006809CCu;
        case 0xC000008Du: return 0x006809B4u;
        case 0xC000008Eu: return 0x0068099Cu;
        case 0xC000008Fu: return 0x00680984u;
        case 0xC0000090u: return 0x0068096Cu;
        case 0xC0000091u: return 0x0068095Cu;
        case 0xC0000092u: return 0x00680948u;
        case 0xC0000093u: return 0x00680938u;
        case 0xC0000094u: return 0x00680920u;
        case 0xC0000095u: return 0x0068090Cu;
        case 0xC0000096u: return 0x006808F4u;
        case 0xC00000FDu: return 0x006808E4u;
        case 0xC000013Au: return 0x0068088Cu;
        case 0xC00002B4u: return 0x0068089Cu;
        case 0xC00002B5u: return 0x006808B4u;
        default: {
            const WsprintfFn wsp = reinterpret_cast<WsprintfFn>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B270)));
            wsp(h2::gaddr(0x006A5380), h2::gaddr(0x006808CC), code);
            return 0x006A5380u;
        }
    }
}

} // namespace h2::impl
