#include "NtQueryInformationProcess_ProcessDebugPort.h"
#include "../../Shared/Encryption/encrypt.h"


BOOL NtQueryInformationProcess_ProcessDebugPort()
{
	typedef NTSTATUS(WINAPI* pNtQueryInformationProcess)(IN HANDLE, IN UINT, OUT PVOID, IN ULONG, OUT PULONG);

	pNtQueryInformationProcess NtQueryInfoProcess = NULL;

	const int ProcessDbgPort = 7;

	NTSTATUS Status;

#if defined (ENV64BIT)
	DWORD dProcessInformationLength = sizeof(ULONG) * 2;
	DWORD64 IsRemotePresent = 0;
#else
	DWORD dProcessInformationLength = sizeof(ULONG);
	DWORD32 IsRemotePresent = 0;
#endif
	std::string encryptedLibName = encrypt("ntdll.dll");
	std::wstring wEncryptedLibName = stringToWstring(encryptedLibName);

	HMODULE hNtdll = LoadLibraryW(wEncryptedLibName.c_str());
	if (hNtdll == NULL)
	{
		return FALSE;
	}

	std::string encryptedProcName = encrypt("NtQueryInformationProcess");

	NtQueryInfoProcess = (pNtQueryInformationProcess)GetProcAddress(hNtdll, encryptedProcName.c_str());
	if (NtQueryInfoProcess == NULL)
	{
		return FALSE;
	}

	Status = NtQueryInfoProcess(GetCurrentProcess(), ProcessDbgPort, &IsRemotePresent, dProcessInformationLength, NULL);
	if (Status == 0x00000000 && IsRemotePresent != 0)
		return TRUE;
	else
		return FALSE;
}