// Wi-Fi功能支持

#if WIFI_ENABLED

#include <WiFi.h>
#include <WiFiAP.h>
#include <WiFiUdp.h>
#include <DNSServer.h>
#include <WebServer.h>
#include "Preferences.h"

extern Preferences storage; // 复用主存储

const int W_DISABLED = 0, W_AP = 1, W_STA = 2;
int wifiMode = W_AP;
int udpLocalPort = 14550;
int udpRemotePort = 14550;
IPAddress udpRemoteIP = "255.255.255.255";

WiFiUDP udp;

// ==================== Captive Portal（连上 AP 自动跳转控制页）====================
// DNS 把所有域名解析到 AP IP，80 端口对系统联网校验请求返回 302 → 控制页 :8080
DNSServer dnsServer;
WebServer portalServer(80);
static bool portalStarted = false;

void setupCaptivePortal() {
	if (wifiMode != W_AP) return; // 仅 AP 模式提供门户
	dnsServer.start(53, "*", WiFi.softAPIP());
	portalServer.onNotFound([]() {
		String url = "http://" + WiFi.softAPIP().toString() + ":8080/";
		portalServer.sendHeader("Location", url, true);
		portalServer.send(302, "text/plain", "");
	});
	portalServer.begin();
	portalStarted = true;
	print("✓ Captive portal: http://%s:8080/\n", WiFi.softAPIP().toString().c_str());
}

void readCaptivePortal() {
	if (!portalStarted) return;
	dnsServer.processNextRequest();
	portalServer.handleClient();
}

void setupWiFi() {
	print("Setup Wi-Fi\n");
	if (wifiMode == W_AP) {
		WiFi.softAP(
			storage.getString("WIFI_AP_SSID", "XW_Drone_WiFi").c_str(),
			storage.getString("WIFI_AP_PASS", "12345678").c_str()
		);
	} else if (wifiMode == W_STA) {
		WiFi.begin(
			storage.getString("WIFI_STA_SSID", "").c_str(),
			storage.getString("WIFI_STA_PASS", "").c_str()
		);
	}
	WiFi.setSleep(false); // disable power save
	udp.begin(udpLocalPort);
	setupCaptivePortal();
}

void sendWiFi(const uint8_t *buf, int len) {
	if (WiFi.softAPgetStationNum() == 0 && !WiFi.isConnected()) return;
	udp.beginPacket(udpRemoteIP, udpRemotePort);
	udp.write(buf, len);
	udp.endPacket();
}

int receiveWiFi(uint8_t *buf, int len) {
	udp.parsePacket();
	if (udp.remoteIP()) udpRemoteIP = udp.remoteIP();
	return udp.read(buf, len);
}

void printWiFiInfo() {
	if (WiFi.getMode() == WIFI_MODE_AP) {
		print("Mode: Access Point (AP)\n");
		print("MAC: %s\n", WiFi.softAPmacAddress().c_str());
		print("SSID: %s\n", WiFi.softAPSSID().c_str());
		print("Password: ***\n");
		print("Clients: %d\n", WiFi.softAPgetStationNum());
		print("IP: %s\n", WiFi.softAPIP().toString().c_str());
	} else if (WiFi.getMode() == WIFI_MODE_STA) {
		print("Mode: Client (STA)\n");
		print("Connected: %d\n", WiFi.isConnected());
		print("MAC: %s\n", WiFi.macAddress().c_str());
		print("SSID: %s\n", WiFi.SSID().c_str());
		print("Password: ***\n");
		print("IP: %s\n", WiFi.localIP().toString().c_str());
	} else {
		print("Mode: Disabled\n");
		return;
	}
	print("Remote IP: %s\n", udpRemoteIP.toString().c_str());
	print("MAVLink connected: %d\n", mavlinkConnected);
}

void configWiFi(bool ap, const char *ssid, const char *password) {
	if (ap) {
		storage.putString("WIFI_AP_SSID", ssid);
		storage.putString("WIFI_AP_PASS", password);
	} else {
		storage.putString("WIFI_STA_SSID", ssid);
		storage.putString("WIFI_STA_PASS", password);
	}
	print("✓ 重启后生效 Reboot to apply new settings\n");
}

#endif
