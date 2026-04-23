#include "NtQueryInformationProcess_ProcessDebugObject.h"
#include "../../Shared/Encryption/encrypt.h"


BOOL NtQueryInformationProcess_ProcessDebugObject()
{
    typedef NTSTATUS(WINAPI* pNtQueryInformationProcess)(IN HANDLE, IN UINT, OUT PVOID, IN ULONG, OUT PULONG);

    const int ProcessDebugObjectHandle = 0x1e;

    pNtQueryInformationProcess NtQueryInfoProcess = NULL;

    NTSTATUS Status;
    HANDLE hDebugObject = NULL;


#if defined (ENV64BIT)
	DWORD dProcessInformationLength = sizeof(ULONG) * 2;
	DWORD64 IsRemotePresent = 0;
#else
	DWORD dProcessInformationLength = sizeof(ULONG);
	DWORD32 IsRemotePresent = 0;
#endif


    std::string encryptedLibName = encrypt("ntdll.dll");
    std::wstring wEncryptedLibName = stringToWstring(encryptedLibName);

    HMODULE hNtDll = LoadLibrary(wEncryptedLibName.c_str());
    if (hNtDll == NULL)
    {
        return FALSE;
    }

    std::string encryptedProcName = encrypt("NtQueryInformationProcess");

    NtQueryInfoProcess = (pNtQueryInformationProcess)GetProcAddress(hNtDll, encryptedProcName.c_str());
    if (NtQueryInfoProcess == NULL)
    {
        return FALSE;
    }

    Status = NtQueryInfoProcess(GetCurrentProcess(), ProcessDebugObjectHandle, &hDebugObject, dProcessInformationLength, NULL);
    if (Status == 0x00000000 && hDebugObject)
        return TRUE;
    else
        return FALSE;
}