#include "Common.h"
#include "../Util/Utils.h"
#include <windows.h>
#include <tchar.h>
#include <strsafe.h>

VOID print_detected(TCHAR* szMsg)
{
	HANDLE nStdHandle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO ConsoleScreenBufferInfo;
	SecureZeroMemory(&ConsoleScreenBufferInfo, sizeof(CONSOLE_SCREEN_BUFFER_INFO));

	GetConsoleScreenBufferInfo(nStdHandle, &ConsoleScreenBufferInfo);
	WORD OriginalColors = *(&ConsoleScreenBufferInfo.wAttributes);

	SetConsoleTextAttribute(nStdHandle, 12);
	_tprintf(szMsg);
	SetConsoleTextAttribute(nStdHandle, OriginalColors);
}

template <typename StringType>
VOID print_last_error(const StringType& functionName)
{
	LPVOID lpMsgBuf;
	LPVOID lpDisplayBuf;
	DWORD dw = GetLastError();

	FormatMessage(
		FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL, dw, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&lpMsgBuf, 0, NULL);

	size_t size = lstrlen((LPCTSTR)lpMsgBuf) + functionName.length() + 40;
	lpDisplayBuf = (LPVOID)LocalAlloc(LMEM_ZEROINIT, size * sizeof(TCHAR));

	if (lpDisplayBuf != NULL)
	{
		StringCchPrintf((LPTSTR)lpDisplayBuf, size, _T("%s failed with error %d: %s"),
			functionName.c_str(), dw, (LPCTSTR)lpMsgBuf);
		_tprintf(_T("%s\n"), (LPCTSTR)lpDisplayBuf);
		LocalFree(lpDisplayBuf);
	}
	LocalFree(lpMsgBuf);
}

TCHAR* ascii_to_wide_str(CHAR* lpMultiByteStr)
{
	CONST INT iSizeRequired = MultiByteToWideChar(CP_ACP, 0, lpMultiByteStr, -1, NULL, 0);
	TCHAR* lpWideCharStr = (TCHAR*)MALLOC(12 * sizeof(TCHAR));
	MultiByteToWideChar(CP_ACP, 0, lpMultiByteStr, -1, lpWideCharStr, iSizeRequired);
	return lpWideCharStr;
}

CHAR* wide_str_to_multibyte(TCHAR* lpWideStr)
{
	errno_t status;
	int* pRetValue = NULL;
	CHAR* mbchar = NULL;
	size_t sizeInBytes = 0;
	status = wctomb_s(pRetValue, mbchar, sizeInBytes, *lpWideStr);
	return mbchar;
}
