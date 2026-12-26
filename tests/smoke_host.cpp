// smoke_host -- a harmless 32-bit stand-in for the game, used to test h2launch + h2hook.dll (incl. the tracer).
//
//   smoke_host.exe --addrs   print "<addr> <name> <first bytes hex>" for the functions below (h2trace.txt format) and exit
//   smoke_host.exe           wait for the hook DLL, call the functions with known arguments, verify their results
//
// Linked at a fixed base (see tests CMake) so the addresses printed by --addrs are valid in the next run.
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" __declspec(noinline) int __cdecl smoke_cdecl(int a, int b, int c) {
    volatile int x = a * 31 + b;          // enough body that MinHook can relocate the prologue
    return x - c + 7;
}

struct Widget {
    int k;
    // member functions are __thiscall on x86 MSVC: this in ECX, args on the stack, callee cleans
    __declspec(noinline) int method(int a, int b) {
        volatile int x = k * 3 + a;
        return x + b;
    }
};

static void PrintLine(const char* name, const void* fn) {
    printf("%08X %s ", (unsigned)(uintptr_t)fn, name);
    for (int i = 0; i < 12; ++i) printf("%02X", ((const unsigned char*)fn)[i]);
    printf("\n");
}

int main(int argc, char** argv) {
    int (Widget::*pm)(int, int) = &Widget::method;
    const void* methodAddr;
    memcpy(&methodAddr, &pm, sizeof(methodAddr));
    if (argc > 1 && !strcmp(argv[1], "--addrs")) {
        PrintLine("smoke_cdecl", (const void*)&smoke_cdecl);
        PrintLine("Widget_method", methodAddr);
        return 0;
    }

    printf("smoke_host: running (pid %lu); waiting for the hook DLL\n", GetCurrentProcessId());
    Sleep(1500);

    Widget w{5};
    int bad = 0;
    for (int i = 0; i < 3; ++i) {
        int r1 = smoke_cdecl(100 + i, 20, 3);                 // expect (100+i)*31 + 20 - 3 + 7
        int r2 = w.method(40 + i, 2);                          // expect 5*3 + (40+i) + 2
        if (r1 != (100 + i) * 31 + 20 - 3 + 7) { printf("FAIL smoke_cdecl #%d -> %d\n", i, r1); ++bad; }
        if (r2 != 15 + (40 + i) + 2)           { printf("FAIL Widget::method #%d -> %d\n", i, r2); ++bad; }
    }
    printf(bad ? "smoke_host: FAILED (%d wrong results)\n" : "smoke_host: PASS - results unchanged by tracing\n", bad);
    Sleep(500);
    return bad ? 1 : 0;
}
