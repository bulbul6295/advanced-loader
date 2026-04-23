#include "../Common/Common.h"

#include "../../Shared/Util/Utils.h"

#include "../../Anti Debug/CheckRemoteDebuggerPresentAPI/CheckRemoteDebuggerPresentAPI.h"
#include "../../Anti Debug/IsDebuggerPresent/IsDebuggerPresent.h"
#include "../../Anti Debug/PEB_BeingDebugged/PEB_BeingDebugged.h"
#include "../../Anti Debug/ProcessHeap_Flags/ProcessHeap_Flags.h"
#include "../../Anti Debug/ProcessHeap_Flags/ProcessHeap_ForceFlags.h"
#include "../../Anti Debug/ProcessHeap_Flags/ProcessHeap_NtGlobalFlag.h"
#include "../../Anti Debug/NtQueryObject_AllTypesInformation/NtQueryInformationProcess_ProcessDebugPort.h"
#include "../../Anti Debug/NtQueryInformationProcess_ProcessDebugFlags/NtQueryInformationProcess_ProcessDebugFlags.h"
#include "../../Anti Debug/NtQueryObject_AllTypesInformation/NtQueryInformationProcess_ProcessDebugObject.h"
#include "../../Anti Debug/NtSetInformationThread_ThreadHideFromDebugger/NtSetInformationThread_ThreadHideFromDebugger.h"
#include "../../Anti Debug/CloseHandle_InvalidHandle/CloseHandle_InvalidHandle.h"
#include "../../Anti Debug/UnhandledExceptionFilter_Handler/UnhandledExceptionFilter_Handler.h"
#include "../../Anti Debug/OutputDebugStringAPI/OutputDebugStringAPI.h"
#include "../../Anti Debug/HardwareBreakpoints/HardwareBreakpoints.h"
#include "../../Anti Debug/SoftwareBreakpoints/SoftwareBreakpoints.h"
#include "../../Anti Debug/int2d_x64/Interrupt_0x2d.h"
#include "../../Anti Debug/Interrupt_3/Interrupt_3.h"
#include "../../Anti Debug/MemoryBreakpoints_PageGuard/MemoryBreakpoints_PageGuard.h"
#include "../../Anti Debug/ParentProcess/ParentProcess.h"
#include "../../Anti Debug/SeDebugPrivilege/SeDebugPrivilege.h"
#include "../../Anti Debug/NtQueryObject_AllTypesInformation/NtQueryObject_ObjectInformation.h"
#include "../../Anti Debug/NtYieldExecution/NtYieldExecution.h"
#include "../../Anti Debug/SetHandleInformation_API/SetHandleInformation_API.h"
#include "../../Anti Debug/TLS_callbacks/TLS_callbacks.h"

#include "../../Anti Dump/ErasePEHeaderFromMemory/ErasePEHeaderFromMemory.h"
#include "../../Anti Dump/SizeOfImage/SizeOfImage.h"

#include "../../Anti VM/VirtualBox/VirtualBox.h"
#include "../../Anti VM/VMware/VMware.h"
#include "../../Anti VM/Wine/Wine.h"
#include "../../Anti VM/Generic/Generic.h"

#include "../../Anti Analysis/process/process.h"







/* GENERIC CALLS */

#include <iostream>
#include <string>
#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "Crypt32.lib")


