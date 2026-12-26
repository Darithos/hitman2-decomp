// fnlab_host: a stub exe whose own image occupies 0x00400000..0x006E0000 (the pristine hitman2.exe's address range) so the OS loader claims
// that range before anything else can; it then loads fnlab.dll, which overwrites the range with the real game image and runs tests.
// No game process is started and no game code is executed except the individual functions the tests call.
//   fnlab_host.exe <path to pristine hitman2.exe> [test dll, default fnlab.dll]    (the DLL exports RunLab(const char* exePath))
#include <windows.h>
#include <cstdio>

#pragma section(".lab", read, write, execute)
__declspec(allocate(".lab")) static char g_reserve[0x2D8000];      // makes SizeOfImage cover the game's image

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    puts("host: started");
    if (argc < 2) { puts("usage: fnlab_host <hitman2.exe> [test dll]"); return 2; }
    volatile char keep = g_reserve[0];   // read only (the section is mapped read-only); this keeps the array in the image
    (void)keep;
    const char* dll = argc > 2 ? argv[2] : "fnlab.dll";
    HMODULE lab = LoadLibraryA(dll);
    if (!lab) { printf("cannot load %s (%lu)\n", dll, GetLastError()); return 3; }
    printf("host: %s loaded\n", dll);
    using RunLab_t = int(__cdecl*)(const char*);
    auto run = (RunLab_t)GetProcAddress(lab, "RunLab");
    if (!run) { puts("the test dll has no RunLab"); return 4; }
    const int rc = run(argv[1]);          // overwrites this image: never returns here (RunLab terminates the process)
    return rc;
}
