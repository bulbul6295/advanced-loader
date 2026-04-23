#include "NtSetInformationThread_ThreadHideFromDebugger.h"

#include <Windows.h>
#include <string>
#include "../../Shared/Encryption/encrypt.h"
BOOL NtSetInformationThread_ThreadHideFromDebugger()
{
    typedef NTSTATUS(WINAPI* pNtSetInformationThread)(HANDLE, UINT, PVOID, ULONG);

    const int ThreadHideFromDebugger = 0x11;

    pNtSetInformationThread NtSetInformationThread = NULL;

    NTSTATUS Status;
    BOOL IsBeingDebug = FALSE;

    std::string encryptedLibName = encrypt("ntdll.dll");
    HMODULE hNtDll = LoadLibraryA(encryptedLibName.c_str()); 
    if (hNtDll == NULL)
    {
        return FALSE;
    }

    std::string encryptedProcName = encrypt("NtSetInformationThread");
    NtSetInformationThread = (pNtSetInformationThread)GetProcAddress(hNtDll, encryptedProcName.c_str());

    if (NtSetInformationThread == NULL)
    {
        return FALSE;
    }

    Status = NtSetInformationThread(GetCurrentThread(), ThreadHideFromDebugger, NULL, 0);

    if (Status == 0) 
        IsBeingDebug = TRUE;

    return IsBeingDebug;
}
