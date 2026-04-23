#include "process.h"
#include "../../Shared/Util/Utils.h"


bool analysis_tools_process()
{
	std::vector<std::wstring> encryptedProcesses = {
encrypt(L"ProcessHacker.exe"), encrypt(L"Wireshark.exe"), encrypt(L"HTTPDebugger.exe"),
encrypt(L"x64dbg.exe"), encrypt(L"x32dbg.exe"), encrypt(L"ollydbg.exe"),
encrypt(L"idaq.exe"), encrypt(L"idaq64.exe"), encrypt(L"ImmunityDebugger.exe"),
encrypt(L"dumpcap.exe"), encrypt(L"HookExplorer.exe"), encrypt(L"ImportREC.exe"),
encrypt(L"PETools.exe"), encrypt(L"LordPE.exe"), encrypt(L"SysInspector.exe"),
encrypt(L"CuckooSandbox.exe"), encrypt(L"VirusTotalUploader.exe"), encrypt(L"HybridAnalysis.exe"),
encrypt(L"Malwr.exe"), encrypt(L"JoeboxControl.exe"), encrypt(L"ApateDNS.exe"),
encrypt(L"INetSim.exe"), encrypt(L"FakeNet-NG.exe"), encrypt(L"pestudio.exe"),
encrypt(L"sysAnalyzer.exe"), encrypt(L"procmon.exe"), encrypt(L"regshot.exe"),
encrypt(L"processwalker.exe"), encrypt(L"autoruns.exe"), encrypt(L"autorunsc.exe"),
encrypt(L"filemon.exe"), encrypt(L"tcpview.exe"), encrypt(L"windbg.exe"),
encrypt(L"fiddler.exe"), encrypt(L"Wireshark.exe"), encrypt(L"OwaspZAP.exe"),
encrypt(L"BurpSuite.exe"), encrypt(L"GDB.exe"), encrypt(L"x64dbg.exe"),
encrypt(L"x32dbg.exe"), encrypt(L"CheatEngine.exe"), encrypt(L"ArtMoney.exe"),
encrypt(L"SoftICE.exe"), encrypt(L"Syser.exe"), encrypt(L"Zena.exe"),
encrypt(L"OllyDbg.exe"), encrypt(L"HIEW.exe"), encrypt(L"PEiD.exe"),
encrypt(L"PEBrowse.exe"), encrypt(L"LordPE.exe"), encrypt(L"IDA Pro.exe"),
encrypt(L"Ghidra.exe"), encrypt(L"HxD.exe"), encrypt(L"Radare2.exe"),
encrypt(L"Bytehist.exe"), encrypt(L"JEB Decompiler.exe"), encrypt(L"Scylla.exe"),
encrypt(L"Scylla_x86.exe"), encrypt(L"Scylla_x64.exe"), encrypt(L"Fibratus.exe"),
encrypt(L"InjectorCLIx86.exe"), encrypt(L"InjectorCLIx64.exe"), encrypt(L"die.exe"),
encrypt(L"die_x86.exe"), encrypt(L"die_x64.exe"), encrypt(L"dnSpy.exe"),
encrypt(L"dnSpy.Console.exe"), encrypt(L"Lunar Engine.exe"), encrypt(L"Tcpdump.exe"),
encrypt(L"WiresharkPortable.exe"), encrypt(L"WinPcap.exe"), encrypt(L"NetMon.exe"),
encrypt(L"SmartSniff.exe"), encrypt(L"EtherApe.exe"), encrypt(L"Ettercap.exe"),
encrypt(L"NetworkMiner.exe"), encrypt(L"WiFiAnalyzer.exe"), encrypt(L"PacketSender.exe"),
encrypt(L"Colasoft Capsa.exe"), encrypt(L"Kismet.exe"), encrypt(L"Snort.exe"),
encrypt(L"Tshark.exe"), encrypt(L"Scapy.exe"), encrypt(L"Npcap.exe"),
encrypt(L"Ntopng.exe"), encrypt(L"tcpflow.exe"), encrypt(L"tcpdump_win.exe"),
encrypt(L"NmapPortable.exe"), encrypt(L"RawCap.exe"), encrypt(L"WinDump.exe"),
encrypt(L"Cain.exe"), encrypt(L"Airodump-ng.exe"), encrypt(L"Airmon-ng.exe"),
encrypt(L"SSLsplit.exe"), encrypt(L"SSLstrip.exe"), encrypt(L"Proxifier.exe"),
encrypt(L"ProxyCap.exe"), encrypt(L"Burp Suite Community Edition.exe"), encrypt(L"ZAP.exe"),
encrypt(L"MITMProxy.exe"), encrypt(L"Justniffer.exe"), encrypt(L"Httpry.exe"),
encrypt(L"PacketBuilder.exe"), encrypt(L"Hexinject.exe"), encrypt(L"Xplico.exe"),
encrypt(L"FiddlerCore.exe"), encrypt(L"CommView.exe"), encrypt(L"Netwitness Investigator.exe"),
encrypt(L"LanMon.exe"), encrypt(L"NetSpot.exe"), encrypt(L"WireEdit.exe"),
encrypt(L"PacketX.exe"), encrypt(L"OmniPeek.exe"), encrypt(L"OpenFPC.exe"),
encrypt(L"NetResident.exe"), encrypt(L"Packet Monitor.exe"), encrypt(L"WiFi Monitor.exe"),
encrypt(L"PingPlotter.exe"), encrypt(L"NetSurveyor.exe"), encrypt(L"AirSnare.exe"),
encrypt(L"KisMAC.exe"), encrypt(L"tcpick.exe"), encrypt(L"pktanon.exe"),
encrypt(L"JNetMap.exe"), encrypt(L"IP Tools.exe"), encrypt(L"Port Analyzer.exe"),
encrypt(L"TcpLogView.exe"), encrypt(L"WPE.exe"), encrypt(L"SoftPerfect Network Protocol Analyzer.exe"),
encrypt(L"NetFort LanGuardian.exe"), encrypt(L"Wireshark_NG.exe"), encrypt(L"Nmap4Win.exe"),
encrypt(L"tcpdump_libpcap.exe"), encrypt(L"PacketExpert.exe"), encrypt(L"LanShark.exe"),
encrypt(L"EtherDetect.exe"), encrypt(L"PacketForge-ng.exe"), encrypt(L"OmniPeek Enterprise.exe"),
encrypt(L"WinArpAttacker.exe"), encrypt(L"Colasoft MAC Scanner.exe"), encrypt(L"NetFlow.exe"),
encrypt(L"Wireshark Dev.exe"), encrypt(L"Advanced Port Scanner.exe"), encrypt(L"PRTG Network Monitor.exe"),
encrypt(L"Angry IP Scanner.exe"), encrypt(L"BlueScanner.exe"), encrypt(L"Netcat for Windows.exe"),
encrypt(L"SuperScan.exe"), encrypt(L"Pingzapper.exe"), encrypt(L"Commix.exe"),
encrypt(L"Subbrute.exe"), encrypt(L"OpenVAS.exe"), encrypt(L"Netcat Command.exe"),
encrypt(L"Fport.exe"), encrypt(L"IPScanner.exe"), encrypt(L"TCP Optimizer.exe"),
encrypt(L"NetBalancer.exe"), encrypt(L"PortPeeker.exe"), encrypt(L"CurrPorts.exe"),
encrypt(L"Sniffer.exe"), encrypt(L"Etherboss.exe"), encrypt(L"WinDump64.exe"),
encrypt(L"Proxifier Standard Edition.exe"), encrypt(L"PacketSniffer.exe"), encrypt(L"RouterScan.exe"),
encrypt(L"NetworkActiv PIAFCTM.exe"), encrypt(L"Network Detective.exe"), encrypt(L"NetStumbler.exe"),
encrypt(L"Acrylic Wi-Fi Home.exe"), encrypt(L"Acrylic Wi-Fi Professional.exe"), encrypt(L"WiFi Hopper.exe"),
encrypt(L"WiFi Guard.exe"), encrypt(L"NetSpyHunter.exe"), encrypt(L"SniffPass.exe"),
encrypt(L"Colasoft Capsa Network Analyzer.exe"), encrypt(L"CommView for WiFi.exe"), encrypt(L"Acrylic Wi-Fi Analyzer.exe"),
encrypt(L"Wireshark Legacy.exe"), encrypt(L"WinMTR.exe"), encrypt(L"XArp.exe"),
encrypt(L"EtherVigil.exe"), encrypt(L"Microsoft Network Monitor.exe"), encrypt(L"Sniff-O-Matic.exe"),
encrypt(L"SolarWinds Network Performance Monitor.exe"), encrypt(L"NetFort LANGuardian.exe"), encrypt(L"ManageEngine NetFlow Analyzer.exe"),
encrypt(L"Vistumbler.exe"), encrypt(L"CommView Remote Agent.exe"), encrypt(L"SoftPerfect Network Scanner.exe"),
encrypt(L"WireShark Version 2.x.exe"), encrypt(L"Packet Tracker.exe"), encrypt(L"Network Signal Info Pro.exe"),
encrypt(L"LanScan Pro.exe"), encrypt(L"NetworkMiner Professional.exe"), encrypt(L"Easy WiFi Radar.exe"),
encrypt(L"PingPlotter Pro.exe"), encrypt(L"Wireshark Portable.exe"), encrypt(L"TcpLogView Pro.exe"),
encrypt(L"Wireshark WiFi.exe"), encrypt(L"Nessus.exe"), encrypt(L"WiFiInfoview.exe"),
encrypt(L"TCPTrace.exe"), encrypt(L"Network Traffic View.exe"), encrypt(L"WhatsUp Gold.exe"),
encrypt(L"NetworkView.exe"), encrypt(L"WhatsUp Gold Pro.exe"), encrypt(L"AirGrab Network Packet Analyzer.exe"),
encrypt(L"NetWorx.exe"), encrypt(L"NetSurveyor Professional.exe"), encrypt(L"Colasoft Packet Player.exe"),
encrypt(L"PacketTrap.exe"), encrypt(L"WiFi Surveyor.exe"), encrypt(L"WiFi Pro.exe"),
encrypt(L"Nmap Frontend.exe"), encrypt(L"Raven-ng.exe"), encrypt(L"Radare.exe"),
encrypt(L"pcap2c.exe"), encrypt(L"npcap-oem.exe"), encrypt(L"NetPack.exe"),
encrypt(L"EtherDetect Packet Sniffer.exe"), encrypt(L"MonitorAP.exe"), encrypt(L"Advanced IP Scanner.exe"),
encrypt(L"PortQry.exe"), encrypt(L"Xiphos.exe"), encrypt(L"Sophos Packet Capture.exe"),
encrypt(L"Net Monitor for Employees.exe"), encrypt(L"WinPcap OpenSource.exe"), encrypt(L"Wireshark 3.x.exe")

	};

	for (const auto& proc : encryptedProcesses)
	{
		if (GetProcessIdFromName(proc.c_str()))
			return true;
	}

	return false;
}




bool IsRemoteSession()
{
	const int session_metrics = GetSystemMetrics(SM_REMOTESESSION);
	return session_metrics != 0;
}

bool check_network_drivers()
{
	LPVOID drivers[1024];
	DWORD cbNeeded;
	int cDrivers, i;

	if (K32EnumDeviceDrivers(drivers, sizeof(drivers), &cbNeeded) && cbNeeded < sizeof(drivers))
	{
		TCHAR szDriver[1024];
		cDrivers = cbNeeded / sizeof(drivers[0]);

		for (i = 0; i < cDrivers; i++)
		{
			if (K32GetDeviceDriverBaseNameW(drivers[i], szDriver, sizeof(szDriver) / sizeof(szDriver[0])))
			{
				if (wcscmp(szDriver, encrypt(_T("npf.sys")).c_str()) == 0)
					return true;
			}
		}
	}
	return false;
}