#include "NtQueryObject_ObjectInformation.h"
#include "../../Shared/Util/Utils.h"
#include <Windows.h>
#include <string>




std::string wstringToString(const std::wstring& wstr) {
    return std::string(wstr.begin(), wstr.end());
}

BOOL NtQueryObject_ObjectTypeInformation()
{
    typedef NTSTATUS(WINAPI* pNtQueryObject)(IN HANDLE, IN UINT, OUT PVOID, IN ULONG, OUT PULONG);
    typedef NTSTATUS(WINAPI* pNtCreateDebugObject)(OUT PHANDLE, IN ACCESS_MASK, IN POBJECT_ATTRIBUTES, IN ULONG);

    pNtQueryObject NtQueryObject = NULL;
    pNtCreateDebugObject NtCreateDebugObject = NULL;

    HANDLE DebugObjectHandle;
    OBJECT_ATTRIBUTES ObjectAttributes;
    InitializeObjectAttributes(&ObjectAttributes, NULL, 0, NULL, NULL);
    BYTE memory[0x1000] = { 0 };
    POBJECT_TYPE_INFORMATION ObjectInformation = (POBJECT_TYPE_INFORMATION)memory;
    NTSTATUS Status;

    std::string encryptedLibName = encrypt("ntdll.dll");

    HMODULE hNtdll = LoadLibraryA(encryptedLibName.c_str());
    if (hNtdll == NULL)
    {
        return FALSE;
    }

    std::string encryptedNtCreateDebugObject = encrypt("NtCreateDebugObject");
    std::string encryptedNtQueryObject = encrypt("NtQueryObject");

    NtCreateDebugObject = (pNtCreateDebugObject)GetProcAddress(hNtdll, encryptedNtCreateDebugObject.c_str());
    if (NtCreateDebugObject == NULL)
    {
        return FALSE;
    }

    NTSTATUS createStatus = NtCreateDebugObject(&DebugObjectHandle, DEBUG_ALL_ACCESS, &ObjectAttributes, FALSE);
    if (createStatus < 0)
    {
        return FALSE;
    }

    NtQueryObject = (pNtQueryObject)GetProcAddress(hNtdll, encryptedNtQueryObject.c_str());
    if (NtQueryObject == NULL)
    {
        CloseHandle(DebugObjectHandle);
        return FALSE;
    }

    Status = NtQueryObject(DebugObjectHandle, ObjectTypeInformation, ObjectInformation, sizeof(memory), NULL);

    CloseHandle(DebugObjectHandle);

    if (Status >= 0)
    {
        if (ObjectInformation->TotalNumberOfObjects == 0)
            return TRUE;
        else
            return FALSE;
    }
    else
    {
        return FALSE;
    }
}
