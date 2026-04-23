#include "SeDebugPrivilege.h"

#include "../../Shared/Encryption/encrypt.h"


DWORD GetCsrssProcessId()
{
    if (IsWindowsXPOrGreater())
    {
        typedef DWORD(NTAPI* pCsrGetId)(VOID);

        std::string encryptedLibName = encrypt("ntdll.dll");
        std::string encryptedCsrGetProcessId = encrypt("CsrGetProcessId");

        HMODULE hNtdll = GetModuleHandleA(encryptedLibName.c_str());
        if (hNtdll == NULL)
        {
            return 0;
        }

        pCsrGetId CsrGetProcessId = (pCsrGetId)GetProcAddress(hNtdll, encryptedCsrGetProcessId.c_str());
        if (CsrGetProcessId)
        {
            return CsrGetProcessId();
        }
        else
        {
            return 0;
        }
    }
    else
    {
        std::wstring encryptedCsrssName = encrypt(L"csrss.exe");
        return GetProcessIdFromName(encryptedCsrssName.c_str());
    }
}



BOOL CanOpenCsrss()
{
	 HANDLE hCsrss = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, GetCsrssProcessId());
	 if (hCsrss != NULL)
	{
		CloseHandle(hCsrss);
		return TRUE;
	}
	else
		return FALSE;
}