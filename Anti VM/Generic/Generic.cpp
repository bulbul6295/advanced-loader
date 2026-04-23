#include "Generic.h"
#include "../../Shared/Util/Utils.h"
#include "../../Shared/Util/VersionHelpers.h"
#include "../../Shared/Encryption/encrypt.h"
#include <vector>

bool loaded_dlls()
{
	HMODULE hDll;

	std::vector<std::wstring> szDlls = {
		stringToWstring(encrypt("sbiedll.dll")),
	    stringToWstring(encrypt("dbghelp.dll")),
		stringToWstring(encrypt("api_log.dll")),
		stringToWstring(encrypt("dir_watch.dll")),
		stringToWstring(encrypt("pstorec.dll")),
		stringToWstring(encrypt("vmcheck.dll")),
		stringToWstring(encrypt("wpespy.dll")),
	};

	WORD dwlength = (WORD)szDlls.size();
	for (int i = 0; i < dwlength; i++)
	{
		hDll = GetModuleHandle(szDlls[i].c_str());
		if (hDll != NULL)
			return true;
	}
	return false;
}

BOOL NumberOfProcessors()
{
#if defined (ENV64BIT)
	PULONG ulNumberProcessors = (PULONG)(__readgsqword(0x30) + 0xB8);

#elif defined(ENV32BIT)
	PULONG ulNumberProcessors = (PULONG)(__readfsdword(0x30) + 0x64);

#endif

	if (*ulNumberProcessors < 2)
		return TRUE;
	else
		return FALSE;
}

BOOL idt_trick()
{
	UINT idt_base = get_idt_base();
	if ((idt_base >> 24) == 0xff)
		return TRUE;

	else
		return FALSE;
}

BOOL ldt_trick()
{
	UINT ldt_base = get_ldt_base();

	if (ldt_base == 0xdead0000)
		return FALSE;
	else
		return TRUE;
}

BOOL gdt_trick()
{
	UINT gdt_base = get_gdt_base();

	if ((gdt_base >> 24) == 0xff)
		return TRUE;

	else
		return FALSE;
}

BOOL str_trick()
{
	UCHAR* mem = get_str_base();

	if ((mem[0] == 0x00) && (mem[1] == 0x40))
		return TRUE;
	else
		return FALSE;
}


BOOL number_cores_wmi()
{
	IWbemServices* pSvc = NULL;
	IWbemLocator* pLoc = NULL;
	IEnumWbemClassObject* pEnumerator = NULL;
	BOOL bStatus = FALSE;
	HRESULT hRes;
	BOOL bFound = FALSE;

	bStatus = InitWMI(&pSvc, &pLoc);
	if (bStatus)
	{
		std::wstring query_wide = encrypt(L"SELECT * FROM Win32_Processor");
		bStatus = ExecWMIQuery(&pSvc, &pLoc, &pEnumerator, query_wide.c_str());
		if (bStatus)
		{
			IWbemClassObject* pclsObj = NULL;
			ULONG uReturn = 0;
			VARIANT vtProp;

			while (pEnumerator)
			{
				hRes = pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn);
				if (0 == uReturn)
					break;

				std::wstring propName_wide = encrypt(L"NumberOfCores");
				hRes = pclsObj->Get(propName_wide.c_str(), 0, &vtProp, 0, 0);
				if (V_VT(&vtProp) != VT_NULL)
				{
					if (vtProp.uintVal < 2)
					{
						bFound = TRUE;
						VariantClear(&vtProp);
						pclsObj->Release();
						break;
					}

					VariantClear(&vtProp);
					pclsObj->Release();
				}
			}

			pEnumerator->Release();
			pSvc->Release();
			pLoc->Release();
			CoUninitialize();
		}
	}

	return bFound;
}




BOOL disk_size_wmi()
{
	IWbemServices* pSvc = NULL;
	IWbemLocator* pLoc = NULL;
	IEnumWbemClassObject* pEnumerator = NULL;
	BOOL bStatus = FALSE;
	HRESULT hRes;
	BOOL bFound = FALSE;
	INT64 minHardDiskSize = (80LL * (1024LL * (1024LL * (1024LL))));

	bStatus = InitWMI(&pSvc, &pLoc);
	if (bStatus)
	{
		std::wstring query = encrypt(L"SELECT * FROM Win32_LogicalDisk");
		bStatus = ExecWMIQuery(&pSvc, &pLoc, &pEnumerator, query.data()); // Use data() for std::wstring
		if (bStatus)
		{
			IWbemClassObject* pclsObj = NULL;
			ULONG uReturn = 0;
			VARIANT vtProp;

			while (pEnumerator)
			{
				hRes = pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn);
				if (0 == uReturn)
					break;

				std::wstring propName = encrypt(L"Size");
				hRes = pclsObj->Get(propName.c_str(), 0, &vtProp, 0, 0);
				if (V_VT(&vtProp) != VT_NULL)
				{
					if (vtProp.llVal < minHardDiskSize)
					{
						bFound = TRUE;
						VariantClear(&vtProp);
						pclsObj->Release();
						break;
					}

					VariantClear(&vtProp);
					pclsObj->Release();
				}
			}

			pEnumerator->Release();
			pSvc->Release();
			pLoc->Release();
			CoUninitialize();
		}
	}

	return bFound;
}


BOOL dizk_size_deviceiocontrol()
{
	HANDLE hDevice = INVALID_HANDLE_VALUE;
	BOOL bResult = FALSE;
	GET_LENGTH_INFORMATION size = { 0 };
	DWORD lpBytesReturned = 0;
	LONGLONG minHardDiskSize = (80LL * (1024LL * (1024LL * (1024LL))));

	if (!IsElevated() && IsWindowsVistaOrGreater())
		return FALSE;

	std::wstring devicePath = encrypt(L"\\\\.\\PhysicalDrive0");

	hDevice = CreateFile(devicePath.c_str(),
		GENERIC_READ,
		FILE_SHARE_READ,
		NULL,
		OPEN_EXISTING,
		0,
		NULL);

	if (hDevice == INVALID_HANDLE_VALUE) {
		return FALSE;
	}

	bResult = DeviceIoControl(
		hDevice,
		IOCTL_DISK_GET_LENGTH_INFO,
		NULL, 0,
		&size, sizeof(GET_LENGTH_INFORMATION),
		&lpBytesReturned,
		(LPOVERLAPPED)NULL);

	if (bResult) {
		if (size.Length.QuadPart < minHardDiskSize)
			bResult = TRUE;
		else
			bResult = FALSE;
	}

	CloseHandle(hDevice);
	return bResult;
}


BOOL setupdi_diskdrive()
{
	HDEVINFO hDevInfo;
	SP_DEVINFO_DATA DeviceInfoData;
	DWORD i;
	BOOL bFound = FALSE;

	hDevInfo = SetupDiGetClassDevs((LPGUID)&GUID_DEVCLASS_DISKDRIVE,
		0,
		0,
		DIGCF_PRESENT);

	if (hDevInfo == INVALID_HANDLE_VALUE)
		return FALSE;

	DeviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);

	DWORD dwPropertyRegDataType;
	LPWSTR buffer = NULL;
	DWORD dwSize = 0;

	for (i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &DeviceInfoData); i++)
	{
		while (!SetupDiGetDeviceRegistryProperty(hDevInfo, &DeviceInfoData, SPDRP_HARDWAREID,
			&dwPropertyRegDataType, (PBYTE)buffer, dwSize, &dwSize))
		{
			if (GetLastError() == ERROR_INSUFFICIENT_BUFFER) {

				if (buffer) LocalFree(buffer);

				buffer = (LPWSTR)LocalAlloc(LPTR, dwSize * 2);
			}
			else
				break;
		}

		std::wstring hardwareID(buffer);

		if (hardwareID.find(encrypt(L"vbox")) != std::wstring::npos ||
			hardwareID.find(encrypt(L"vmware")) != std::wstring::npos ||
			hardwareID.find(encrypt(L"qemu")) != std::wstring::npos ||
			hardwareID.find(encrypt(L"virtual")) != std::wstring::npos)
		{
			bFound = TRUE;
			break;
		}
	}

	if (buffer)
		LocalFree(buffer);

	if (GetLastError() != NO_ERROR && GetLastError() != ERROR_NO_MORE_ITEMS)
		return FALSE;

	SetupDiDestroyDeviceInfoList(hDevInfo);

	return bFound;
}


BOOL mouse_movement() {

	POINT positionA = {};
	POINT positionB = {};

	GetCursorPos(&positionA);

	Sleep(2000);

	GetCursorPos(&positionB);

	if ((positionA.x == positionB.x) && (positionA.y == positionB.y))
		return TRUE;

	else
		return FALSE;
}

BOOL memory_space()
{
	DWORDLONG ullMinRam = (1024LL * (1024LL * (1024LL * 1LL))); // 1GB
	MEMORYSTATUSEX statex = { 0 };

	statex.dwLength = sizeof(statex);
	GlobalMemoryStatusEx(&statex);

	return (statex.ullTotalPhys < ullMinRam) ? TRUE : FALSE;
}

BOOL disk_size_getdiskfreespace()
{
	ULONGLONG minHardDiskSize = (80ULL * (1024ULL * (1024ULL * (1024ULL))));
	LPCWSTR pszDrive = NULL;
	BOOL bStatus = FALSE;

	ULARGE_INTEGER totalNumberOfBytes;

	bStatus = GetDiskFreeSpaceEx(pszDrive, NULL, &totalNumberOfBytes, NULL);
	if (bStatus) {
		if (totalNumberOfBytes.QuadPart < minHardDiskSize)  // 80GB
			return TRUE;
	}

	return FALSE;;
}

BOOL accelerated_sleep()
{
	DWORD dwStart = 0, dwEnd = 0, dwDiff = 0;
	DWORD dwMillisecondsToSleep = 60 * 1000;

	dwStart = GetTickCount();

	Sleep(dwMillisecondsToSleep);

	dwEnd = GetTickCount();

	dwDiff = dwEnd - dwStart;
	if (dwDiff > dwMillisecondsToSleep - 1000)
		return FALSE;
	else
		return TRUE;
}

BOOL cpuid_is_hypervisor()
{
	INT CPUInfo[4] = { -1 };

	__cpuid(CPUInfo, 1);
	if ((CPUInfo[2] >> 31) & 1)
		return TRUE;
	else
		return FALSE;
}


BOOL cpuid_hypervisor_vendor()
{
	INT CPUInfo[4] = { -1 };
	CHAR szHypervisorVendor[0x40];
	std::vector<std::wstring> szBlacklistedHypervisors = {
		encrypt(L"KVMKVMKVM\0\0\0"),
		encrypt(L"Microsoft Hv"),
		encrypt(L"VMwareVMware"),
		encrypt(L"XenVMMXenVMM"),
		encrypt(L"prl hyperv  "),
		encrypt(L"VBoxVBoxVBox"),
	};
	WORD dwlength = (WORD)szBlacklistedHypervisors.size();

	__cpuid(CPUInfo, 0x40000000);
	memset(szHypervisorVendor, 0, sizeof(szHypervisorVendor));
	memcpy(szHypervisorVendor, CPUInfo + 1, 12);

	std::wstring hypervisorVendorWide = ascii_to_wide_str(szHypervisorVendor);

	for (int i = 0; i < dwlength; i++)
	{
		if (hypervisorVendorWide == szBlacklistedHypervisors[i])
			return TRUE;
	}

	return FALSE;
}


