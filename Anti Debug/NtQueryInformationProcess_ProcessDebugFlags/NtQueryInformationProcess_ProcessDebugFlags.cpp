#include "NtQueryInformationProcess_ProcessDebugFlags.h"
#include <string>
#include "../../Shared/Encryption/encrypt.h"

BOOL NtQueryInformationProcess_ProcessDebugFlags()
{
    typedef NTSTATUS(WINAPI* pNtQueryInformationProcess)(IN HANDLE, IN UINT, OUT PVOID, IN ULONG, OUT PULONG);

    const int ProcessDebugFlags = 0x1f;

    pNtQueryInformationProcess NtQueryInfoProcess = NULL;

    NTSTATUS Status;
    DWORD NoDebugInherit = 0;

    std::string encryptedLibName = encrypt("ntdll.dll");
    std::wstring wEncryptedLibName = stringToWstring(encryptedLibName);

    HMODULE hNtDll = LoadLibrary(wEncryptedLibName.c_str());
    if (hNtDll == NULL)
        return FALSE;

    NtQueryInfoProcess = (pNtQueryInformationProcess)GetProcAddress(hNtDll, "NtQueryInformationProcess");
    if (NtQueryInfoProcess == NULL)
        return FALSE;

    Status = NtQueryInfoProcess(GetCurrentProcess(), ProcessDebugFlags, &NoDebugInherit, sizeof(DWORD), NULL);
    if (Status == 0x00000000 && NoDebugInherit == 0)
        return TRUE;
    else
        return FALSE;
}
