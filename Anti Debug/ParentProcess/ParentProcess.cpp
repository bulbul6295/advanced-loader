#include "ParentProcess.h"
#include "../../Shared/Encryption/encrypt.h"

typedef struct _PROCESS_BASIC_INFORMATION {
	PVOID Reserved1;
	void* PebBaseAddress;
	PVOID Reserved2[2];
	ULONG_PTR UniqueProcessId;
	ULONG_PTR ParentProcessId;
} PROCESS_BASIC_INFORMATION;

DWORD GetExplorerPIDbyShellWindow()
{
	DWORD dwProcessId = 0;
	GetWindowThreadProcessId(GetShellWindow(), &dwProcessId);
	return dwProcessId;
}

DWORD GetParentProcessId()
{
    typedef NTSTATUS(WINAPI* pNtQueryInformationProcess)(HANDLE, UINT, PVOID, ULONG, PULONG);

    pNtQueryInformationProcess NtQueryInfoProcess = NULL;
    NTSTATUS Status = 0;
    PROCESS_BASIC_INFORMATION pbi;
    SecureZeroMemory(&pbi, sizeof(PROCESS_BASIC_INFORMATION));

    std::string encryptedLibName = encrypt("ntdll.dll");
    HMODULE hNtdll = GetModuleHandleA(encryptedLibName.c_str());

    if (hNtdll == NULL)
        return 0;

    std::string encryptedProcName = encrypt("NtQueryInformationProcess");
    NtQueryInfoProcess = (pNtQueryInformationProcess)GetProcAddress(hNtdll, encryptedProcName.c_str());

    if (NtQueryInfoProcess == NULL)
        return 0;

    Status = NtQueryInfoProcess(GetCurrentProcess(), 0, (PVOID)&pbi, sizeof(PROCESS_BASIC_INFORMATION), NULL);

    if (Status != 0x00000000)
        return 0;
    else
        return (DWORD)pbi.ParentProcessId;
}

BOOL IsParentExplorerExe()
{
	DWORD dwExplorerProcessId = GetParentProcessId();
	if (dwExplorerProcessId != GetExplorerPIDbyShellWindow())
		return TRUE;
	else
		return FALSE;
}
