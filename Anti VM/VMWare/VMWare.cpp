#include "VMWare.h"
#include "../../Shared/Util/Utils.h"
#include "../../Shared/Encryption/encrypt.h"
#include <vector>
#include <array>

bool vmware_reg_key_value()
{
	std::vector<std::array<std::wstring, 3>> szEntries = {
		{ encrypt(L"HARDWARE\\DEVICEMAP\\Scsi\\Scsi Port 0\\Scsi Bus 0\\Target Id 0\\Logical Unit Id 0"), encrypt(L"Identifier"), encrypt(L"VMWARE") },
		{ encrypt(L"HARDWARE\\DEVICEMAP\\Scsi\\Scsi Port 1\\Scsi Bus 0\\Target Id 0\\Logical Unit Id 0"), encrypt(L"Identifier"), encrypt(L"VMWARE") },
		{ encrypt(L"HARDWARE\\DEVICEMAP\\Scsi\\Scsi Port 2\\Scsi Bus 0\\Target Id 0\\Logical Unit Id 0"), encrypt(L"Identifier"), encrypt(L"VMWARE") },
	};

	WORD dwLength = (WORD)szEntries.size();

	for (int i = 0; i < dwLength; i++)
	{
		if (Is_RegKeyValueExists(HKEY_LOCAL_MACHINE,
			const_cast<TCHAR*>(szEntries[i][0].c_str()),
			const_cast<TCHAR*>(szEntries[i][1].c_str()),
			const_cast<TCHAR*>(szEntries[i][2].c_str())))
			return true;
	}
	return false;
}



bool vmware_reg_keys()
{
	std::vector<std::wstring> szKeys = {
		encrypt(L"SOFTWARE\\VMware, Inc.\\VMware Tools") 
	};

	WORD dwlength = (WORD)szKeys.size();

	for (int i = 0; i < dwlength; i++)
	{
		if (Is_RegKeyExists(HKEY_LOCAL_MACHINE, const_cast<TCHAR*>(szKeys[i].c_str())))  
			return true;
	}
	return false;
}


bool vmware_files()
{
	std::vector<std::wstring> szPaths = {
		encrypt(L"system32\\drivers\\vmmouse.sys"), 
		encrypt(L"system32\\drivers\\vmhgfs.sys"),
	};

	WORD dwlength = (WORD)szPaths.size();
	TCHAR szWinDir[MAX_PATH] = _T("");
	TCHAR szPath[MAX_PATH] = _T("");
	GetWindowsDirectory(szWinDir, MAX_PATH);

	for (int i = 0; i < dwlength; i++)
	{
		PathCombine(szPath, szWinDir, szPaths[i].c_str()); 
		if (is_FileExists(szPath))
			return true;
	}
	return false;
}


BOOL vmware_dir()
{
	TCHAR szProgramFile[MAX_PATH];
	TCHAR szPath[MAX_PATH] = _T("");
	std::wstring szTarget = encrypt(L"VMWare\\");  

	if (IsWoW64())
		ExpandEnvironmentStrings(_T("%ProgramW6432%"), szProgramFile, ARRAYSIZE(szProgramFile));
	else
		SHGetSpecialFolderPath(NULL, szProgramFile, CSIDL_PROGRAM_FILES, FALSE);

	PathCombine(szPath, szProgramFile, szTarget.c_str());  
	return is_DirectoryExists(szPath);
}


bool vmware_mac()
{
	std::vector<std::array<std::wstring, 2>> szMac = {
		{ encrypt(L"\x00\x05\x69"), encrypt(L"00:05:69") },
		{ encrypt(L"\x00\x0C\x29"), encrypt(L"00:0c:29") },
		{ encrypt(L"\x00\x1C\x14"), encrypt(L"00:1C:14") },
		{ encrypt(L"\x00\x50\x56"), encrypt(L"00:50:56") },
	};

	WORD dwLength = (WORD)szMac.size();

	for (int i = 0; i < dwLength; i++)
	{
		if (check_mac_addr(const_cast<wchar_t*>(szMac[i][0].c_str())))
			return true;
	}
	return false;
}


BOOL vmware_adapter_name()
{
	std::wstring szAdapterName = encrypt(L"VMWare");  
	if (check_adapter_name(const_cast<TCHAR*>(szAdapterName.c_str())))  
		return TRUE;
	else
		return FALSE;
}


bool vmware_devices()
{
	std::vector<std::wstring> devices = {
		encrypt(L"\\\\.\\HGFS"),  
		encrypt(L"\\\\.\\vmci"),
	};

	WORD iLength = (WORD)devices.size();
	for (int i = 0; i < iLength; i++)
	{
		HANDLE hFile = CreateFile(devices[i].c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

		if (hFile != INVALID_HANDLE_VALUE)
			return true;
	}
	return false;
}


bool vmware_processes()
{
	std::vector<std::wstring> szProcesses = {
		encrypt(L"vmtoolsd.exe"),    
		encrypt(L"vmwaretray.exe"),
		encrypt(L"vmwareuser.exe"),
	};

	WORD iLength = (WORD)szProcesses.size();
	for (int i = 0; i < iLength; i++)
	{
		if (GetProcessIdFromName(szProcesses[i].c_str()))  
			return true;
	}
	return false;
}

