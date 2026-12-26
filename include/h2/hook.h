// Hook registry. A reimplementation lives in src/<area>/<Class>.cpp and registers itself at static-init time.
//
// hitman2.exe is loaded at its preferred base (0x00400000, no ASLR), so addresses from Ghidra are used as-is.
// Every hook can be switched off at runtime via h2re.ini ("[hooks]" section, key = 8-hex-digit address, value 0)
// so a bad reimplementation can be bisected without rebuilding. Progress per function: tracking/functions.csv.
//
// SAFETY: always register with the CHECKED macro and the original function's first bytes. The hook is only installed
// if those bytes are present at the address, so a patched exe, another build of the game, or a foreign process is
// skipped (and logged) instead of being corrupted.
//
// MSVC 6 member functions are __thiscall (this in ECX, args on the stack, callee cleans). The portable way to
// write a thiscall detour as a free function is __fastcall with a dummy second parameter that soaks up EDX:
//
//   // ZEngineDataBase::SetPackTime(bool) -- thiscall, 1 stack arg
//   using SetPackTime_t = void(__thiscall*)(ZEngineDataBase*, bool);
//   static SetPackTime_t SetPackTime_orig = nullptr;
//   static void __fastcall SetPackTime_hook(ZEngineDataBase* self, void* /*edx*/, bool packTime) { ... }
//   static const uint8_t SetPackTime_bytes[] = {0x8B, 0x44, 0x24, 0x04};
//   H2_REGISTER_HOOK_CHECKED(0x00401640, SetPackTime, SetPackTime_hook, &SetPackTime_orig, SetPackTime_bytes);
//
// Plain __cdecl / __stdcall functions need no trick: declare the detour with the same convention.
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

namespace h2 {

struct HookEntry {
    uintptr_t       address;      // address in hitman2.exe
    void*           detour;       // our implementation
    void**          original;     // receives the trampoline to the original; may be null
    const char*     name;
    const uint8_t*  expected;     // bytes that must be present at `address` (null = unchecked, discouraged)
    size_t          expectedLen;
};

// Constructed once per reimplemented function (static init), appends to Registry().
struct HookRegistrar {
    HookRegistrar(uintptr_t address, void* detour, void** original, const char* name,
                  const uint8_t* expected = nullptr, size_t expectedLen = 0);
};

std::vector<HookEntry>& Registry();

// Called once from the DLL's init thread, after MH_Initialize. Returns the number of hooks installed.
int InstallAllHooks();

// printf-style line to h2re.log (the game's working directory). Thread-safe, flushed.
void Log(const char* fmt, ...);

// Install the runtime tracer for the functions listed in h2trace.txt (see hook/trace.cpp). Called after InstallAllHooks.
void TraceInstall();

// Start the x87 control-word probe (hook/fpu.cpp): logs the precision setting of every thread of the process.
void FpuProbeInstall();

// Diagnostics (hook/diag.cpp): log first-chance access violations etc. with the faulting code, name a code address, list the
// return addresses found on a stack. "hitman2.exe+0x3B925  ZGEOM_vf003+0x5" style output; used by the FPU probe's main-thread sampler.
void DiagInstall();
// The calling thread's first-chance exceptions are not logged (nor counted against the 60-line budget). For threads that probe
// memory on purpose under __try/__except (bot state export): their caught faults are expected and would hide a real crash.
void DiagIgnoreCurrentThread();
void DescribeCodeAddress(uintptr_t address, char* out, size_t outSize);
void LogReturnAddresses(const char* tag, const uint32_t* stack, size_t count, int maxHits);

// True if the runtime tracer has patched `address` (h2trace.txt). The [decomp] switch leaves such addresses alone.
bool TraceCovers(uintptr_t address);

// Run `fn` once from the DLL's init thread after all hooks are installed (safe place to start a worker thread).
void AtStartup(void (*fn)());

// Run `fn` when the DLL unloads / the process exits normally (best effort; do not rely on it for important data).
void AtShutdown(void (*fn)());

} // namespace h2

#define H2_REGISTER_HOOK_CHECKED(ADDR, NAME, DETOUR, ORIG_PTR, BYTES)                                   \
    static ::h2::HookRegistrar NAME##_registrar((ADDR), reinterpret_cast<void*>(DETOUR),                 \
        reinterpret_cast<void**>(ORIG_PTR), #NAME, (BYTES), sizeof(BYTES))

// Unchecked variant: only for hooks in code you have verified is identical in every build you support.
#define H2_REGISTER_HOOK(ADDR, NAME, DETOUR, ORIG_PTR) \
    static ::h2::HookRegistrar NAME##_registrar((ADDR), reinterpret_cast<void*>(DETOUR), reinterpret_cast<void**>(ORIG_PTR), #NAME)
