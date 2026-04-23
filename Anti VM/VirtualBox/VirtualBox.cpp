#include "VirtualBox.h"
#include "../../Shared/Util/Utils.h"
#include "../../Shared/Common/Common.h"
#include "../../Shared/Encryption/encrypt.h"
#include <array>
#include <vector>
bool vbox_reg_key_value()
{
	std::vector<std::array<std::wstring, 3>> szEntries = {
		{ encrypt(L"HARDWARE\\DEVICEMAP\\Scsi\\Scsi Port 0\\Scsi Bus 0\\Target Id 0\\Logical Unit Id 0"), encrypt(L"Identifier"), encrypt(L"VBOX") },
		{ encrypt(L"HARDWARE\\Description\\System"), encrypt(L"SystemBiosVersion"), encrypt(L"VBOX") },
		{ encrypt(L"HARDWARE\\Description\\System"), encrypt(L"VideoBiosVersion"), encrypt(L"VIRTUALBOX") },
		{ encrypt(L"HARDWARE\\Description\\System"), encrypt(L"SystemBiosDate"), encrypt(L"06/23/99") },
	};

	WORD dwLength = (WORD)szEntries.size();

	for (int i = 0; i < dwLength; i++)
	{
		if (Is_RegKeyValueExists(
			HKEY_LOCAL_MACHINE,	const_cast<TCHAR*>(szEntries[i][0].c_str()),const_cast<TCHAR*>(szEntries[i][1].c_str()),const_cast<TCHAR*>(szEntries[i][2].c_str())))
		{
			return true;
		}
	}
	return false;
}







bool vbox_reg_keys()
{
	std::vector<std::wstring> szKeys = {
encrypt(L"HARDWARE\\ACPI\\DSDT\\VBOX__"),
encrypt(L"HARDWARE\\ACPI\\FADT\\VBOX__"),
encrypt(L"HARDWARE\\ACPI\\RSDT\\VBOX__"),
encrypt(L"SOFTWARE\\Oracle\\VirtualBox Guest Additions"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\VBoxGuest"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\VBoxMouse"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\VBoxService"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\VBoxSF"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\VBoxVideo"),
encrypt(L"SYSTEM\\CurrentControlSet\\Services\\vmci"),
encrypt(L"SYSTEM\\CurrentControlSet\\Services\\vmhgfs"),
encrypt(L"SYSTEM\\CurrentControlSet\\Services\\vmmouse"),
encrypt(L"SYSTEM\\CurrentControlSet\\Services\\vmmemctl"),
encrypt(L"SYSTEM\\CurrentControlSet\\Services\\vmusb"),
encrypt(L"SYSTEM\\CurrentControlSet\\Services\\vmusbmouse"),
encrypt(L"SYSTEM\\CurrentControlSet\\Services\\vmx_svga"),
encrypt(L"SYSTEM\\CurrentControlSet\\Services\\vmxnet"),
encrypt(L"SYSTEM\\CurrentControlSet\\Services\\vmx86"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\VMTools"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\vioscsi"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\viostor"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\VirtIO-FS Service"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\VirtioSerial"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\BALLOON"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\BalloonService"),
encrypt(L"SYSTEM\\ControlSet001\\Services\\netkvm")
	};

	WORD dwlength = (WORD)szKeys.size();

	for (int i = 0; i < dwlength; i++)
	{
		if (Is_RegKeyExists(HKEY_LOCAL_MACHINE, const_cast<TCHAR*>(szKeys[i].c_str())))
			return true;
	}
	return false;
}


bool vbox_files()
{
	std::vector<std::wstring> szPaths = {
		encrypt(L"system32\\drivers\\VBoxMouse.sys"),
		encrypt(L"system32\\drivers\\VBoxGuest.sys"),
		encrypt(L"system32\\drivers\\VBoxSF.sys"),
		encrypt(L"system32\\drivers\\VBoxVideo.sys"),
		encrypt(L"system32\\vboxdisp.dll"),
		encrypt(L"system32\\vboxhook.dll"),
		encrypt(L"system32\\vboxmrxnp.dll"),
		encrypt(L"system32\\vboxogl.dll"),
		encrypt(L"system32\\vboxoglarrayspu.dll"),
		encrypt(L"system32\\vboxoglcrutil.dll"),
		encrypt(L"system32\\vboxoglerrorspu.dll"),
		encrypt(L"system32\\vboxoglfeedbackspu.dll"),
		encrypt(L"system32\\vboxoglpackspu.dll"),
		encrypt(L"system32\\vboxoglpassthroughspu.dll"),
		encrypt(L"system32\\vboxservice.exe"),
		encrypt(L"system32\\vboxtray.exe"),
		encrypt(L"system32\\VBoxControl.exe"),
	};

	WORD dwlength = (WORD)szPaths.size();
	WCHAR szWinDir[MAX_PATH] = L"";
	WCHAR szPath[MAX_PATH] = L"";
	GetWindowsDirectory(szWinDir, MAX_PATH);

	for (int i = 0; i < dwlength; i++)
	{
		PathCombine(szPath, szWinDir, szPaths[i].c_str());
		if (is_FileExists(szPath))
			return true;
	}
	return false;
}


BOOL vbox_dir()
{
	TCHAR szProgramFile[MAX_PATH];
	TCHAR szPath[MAX_PATH] = _T("");
	std::wstring szTarget = encrypt(L"oracle\\virtualbox guest additions\\");

	if (IsWoW64())
		ExpandEnvironmentStrings(_T("%ProgramW6432%"), szProgramFile, ARRAYSIZE(szProgramFile));
	else
		SHGetSpecialFolderPath(NULL, szProgramFile, CSIDL_PROGRAM_FILES, FALSE);

	PathCombine(szPath, szProgramFile, szTarget.c_str());
	return is_DirectoryExists(szPath);
}

 
BOOL vbox_check_mac()
{
	return check_mac_addr(const_cast<TCHAR*>(encrypt(L"\x08\x00\x27").c_str()));  
}



bool vbox_devices()
{
	std::vector<std::wstring> devices = {
		encrypt(L"\\\\.\\VBoxMiniRdrDN"),
		encrypt(L"\\\\.\\VBoxGuest"),
		encrypt(L"\\\\.\\pipe\\VBoxMiniRdDN"),
		encrypt(L"\\\\.\\VBoxTrayIPC"),
		encrypt(L"\\\\.\\pipe\\VBoxTrayIPC")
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

BOOL vbox_window_class()
{
	std::wstring wClass = encrypt(L"VBoxTrayToolWndClass");
	std::wstring wWindow = encrypt(L"VBoxTrayToolWnd");
	HWND hClass = FindWindow(wClass.c_str(), NULL);
	HWND hWindow = FindWindow(NULL, wWindow.c_str());

	if (hClass || hWindow)
		return TRUE;
	else
		return FALSE;
}


BOOL vbox_network_share()
{
	TCHAR szProviderName[MAX_PATH] = _T("");
	DWORD lpBufferSize = MAX_PATH;

	if (WNetGetProviderName(WNNC_NET_RDR2SAMPLE, szProviderName, &lpBufferSize) == NO_ERROR)
	{
		if (StrCmpIW(szProviderName, encrypt(L"VirtualBox Shared Folders").c_str()) == 0) 
			return TRUE;
		else
			return FALSE;
	}
	return FALSE;
}


bool vbox_processes()
{
	std::vector<std::wstring> szProcesses = {
		encrypt(L"vboxservice.exe"),
		encrypt(L"vboxtray.exe")
	};

	WORD iLength = (WORD)szProcesses.size();
	for (int i = 0; i < iLength; i++)
	{
		if (GetProcessIdFromName(szProcesses[i].c_str()))
			return true;
	}
	return false;
}


BOOL vbox_devices_wmi()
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
		bStatus = ExecWMIQuery(&pSvc, &pLoc, &pEnumerator, encrypt(L"SELECT * FROM Win32_PnPEntity").c_str());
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

				hRes = pclsObj->Get(encrypt(L"DeviceId").c_str(), 0, &vtProp, 0, 0);

				if (vtProp.vt == VT_BSTR && vtProp.bstrVal != NULL)
				{
					if (wcsstr(vtProp.bstrVal, L"PCI\\VEN_80EE&DEV_CAFE") != NULL)
					{
						bFound = TRUE;
						VariantClear(&vtProp);
						pclsObj->Release();
						break;
					}
				}

				VariantClear(&vtProp);
				pclsObj->Release();
			}

			pSvc->Release();
			pLoc->Release();
			pEnumerator->Release();
			CoUninitialize();
		}
	}

	return bFound;
}


BOOL vbox_mac_wmi()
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
		bStatus = ExecWMIQuery(&pSvc, &pLoc, &pEnumerator, encrypt(L"SELECT * FROM Win32_NetworkAdapterConfiguration").c_str());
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

				hRes = pclsObj->Get(encrypt(L"MACAddress").c_str(), 0, &vtProp, 0, 0);
				if (V_VT(&vtProp) != VT_NULL && vtProp.bstrVal != NULL)
				{
					if (wcsstr(vtProp.bstrVal, L"08:00:27") != 0)
					{
						bFound = TRUE;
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


BOOL vbox_eventlogfile_wmi()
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
		bStatus = ExecWMIQuery(&pSvc, &pLoc, &pEnumerator, encrypt(L"SELECT * FROM Win32_NTEventlogFile").c_str());
		if (bStatus)
		{
			IWbemClassObject* pclsObj = NULL;
			ULONG uReturn = 0;
			VARIANT vtProp;

			while (pEnumerator && !bFound)
			{
				hRes = pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn);
				if (0 == uReturn)
					break;

				hRes = pclsObj->Get(encrypt(L"FileName").c_str(), 0, &vtProp, 0, 0);
				if (V_VT(&vtProp) != VT_NULL) {

					if (StrCmpIW(vtProp.bstrVal, encrypt(L"System").c_str()) == 0) {

						VariantClear(&vtProp);
						hRes = pclsObj->Get(encrypt(L"Sources").c_str(), 0, &vtProp, 0, 0);

						SAFEARRAY* saSources = vtProp.parray;
						LONG* pVals;
						HRESULT hr = SafeArrayAccessData(saSources, (VOID**)&pVals);
						if (SUCCEEDED(hr)) {
							LONG lowerBound, upperBound;
							SafeArrayGetLBound(saSources, 1, &lowerBound);
							SafeArrayGetUBound(saSources, 1, &upperBound);
							LONG iLength = upperBound - lowerBound + 1;

							TCHAR* bstrItem;
							for (LONG ix = 0; ix < iLength; ix++) {
								SafeArrayGetElement(saSources, &ix, (void*)&bstrItem);
								if (_wcsicmp(bstrItem, encrypt(L"vboxvideo").c_str()) == 0) {
									bFound = TRUE;
									break;
								}
							}
						}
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

