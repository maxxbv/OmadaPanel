#include "SetupPortal.h"

#include <ESP.h>
#include <WiFi.h>

#include "ConfigManager.h"

SetupPortalClass SetupPortal;

namespace
{
    const char* SETUP_SSID = "OmadaPanel-Setup";
    const char* SETUP_PASSWORD = "OmadaPanel2026";
    const IPAddress SETUP_IP(192, 168, 4, 1);
    const IPAddress SETUP_GATEWAY(192, 168, 4, 1);
    const IPAddress SETUP_SUBNET(255, 255, 255, 0);

    String htmlEscape(const String& value)
    {
        String escaped;
        escaped.reserve(value.length());

        for (unsigned int i = 0; i < value.length(); i++) {
            char c = value.charAt(i);
            if (c == '&') escaped += "&amp;";
            else if (c == '"') escaped += "&quot;";
            else if (c == '<') escaped += "&lt;";
            else if (c == '>') escaped += "&gt;";
            else escaped += c;
        }

        return escaped;
    }

    String htmlInput(const char* label, const char* name, const String& value, const char* type = "text", const char* placeholder = "")
    {
        String html = "<label>";
        html += label;
        html += "<input name=\"";
        html += name;
        html += "\" type=\"";
        html += type;
        html += "\" value=\"";
        html += htmlEscape(value);
        html += "\" placeholder=\"";
        html += placeholder;
        html += "\" required></label>";
        return html;
    }

    bool invalidControllerHost(String value)
    {
        value.trim();
        return value.length() == 0 ||
               value.indexOf("://") >= 0 ||
               value.indexOf('/') >= 0 ||
               value.indexOf('\\') >= 0 ||
               value.indexOf(':') >= 0;
    }
}

SetupPortalClass::SetupPortalClass()
    : server(80)
{
}

void SetupPortalClass::begin()
{
    if (running) return;

    if (ConfigManager.isConfigured()) {
        WiFi.softAPdisconnect(true);
        Serial.println("Config found, setup portal disabled");
        return;
    }

    WiFi.mode(WIFI_AP_STA);
    WiFi.softAPConfig(SETUP_IP, SETUP_GATEWAY, SETUP_SUBNET);
    WiFi.softAP(SETUP_SSID, SETUP_PASSWORD);

    scanNetworks();

    server.on("/", HTTP_GET, [this]() { handleRoot(); });
    server.on("/refresh", HTTP_GET, [this]() { handleRefresh(); });
    server.on("/save", HTTP_POST, [this]() { handleSave(); });
    server.begin();

    running = true;

    Serial.println("Setup portal started");
    Serial.println("Setup portal secured");
    Serial.print("SSID: ");
    Serial.println(SETUP_SSID);
    Serial.print("IP: ");
    Serial.println(WiFi.softAPIP());
}

void SetupPortalClass::update()
{
    if (!running) return;
    server.handleClient();
}

bool SetupPortalClass::isRunning() const
{
    return running;
}

void SetupPortalClass::scanNetworks()
{
    networkCount = 0;

    int found = WiFi.scanNetworks();
    if (found <= 0) {
        WiFi.scanDelete();
        return;
    }

    for (int i = 0; i < found && networkCount < 20; i++) {
        String ssid = WiFi.SSID(i);
        ssid.trim();
        if (ssid.length() == 0) continue;

        bool duplicate = false;
        for (int existing = 0; existing < networkCount; existing++) {
            if (networks[existing].ssid == ssid) {
                duplicate = true;
                if (WiFi.RSSI(i) > networks[existing].rssi) {
                    networks[existing].rssi = WiFi.RSSI(i);
                }
                break;
            }
        }

        if (!duplicate) {
            networks[networkCount].ssid = ssid;
            networks[networkCount].rssi = WiFi.RSSI(i);
            networkCount++;
        }
    }

    WiFi.scanDelete();

    for (int i = 0; i < networkCount - 1; i++) {
        for (int j = i + 1; j < networkCount; j++) {
            if (networks[j].rssi > networks[i].rssi) {
                WifiNetwork temp = networks[i];
                networks[i] = networks[j];
                networks[j] = temp;
            }
        }
    }
}

void SetupPortalClass::handleRoot()
{
    const AppConfig& config = ConfigManager.config();

    String html;
    html.reserve(4200);
    html += "<!doctype html><html><head><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">";
    html += "<title>OmadaPanel Setup</title>";
    html += "<style>body{font-family:Arial,sans-serif;margin:24px;max-width:560px}label{display:block;margin:14px 0;font-weight:600}input,select{box-sizing:border-box;width:100%;padding:10px;margin-top:6px}button,.button{display:inline-block;padding:12px 16px;margin-top:12px;background:#111;color:#fff;text-decoration:none;border:0;border-radius:4px}p{line-height:1.4}</style>";
    html += "</head><body><h1>OmadaPanel Setup</h1><form method=\"post\" action=\"/save\">";

    html += "<label>Wi-Fi SSID";
    if (networkCount > 0) {
        html += "<select name=\"wifi_ssid\" required>";
        for (int i = 0; i < networkCount; i++) {
            html += "<option value=\"";
            html += htmlEscape(networks[i].ssid);
            html += "\"";
            if (networks[i].ssid == config.wifiSsid) html += " selected";
            html += ">";
            html += htmlEscape(networks[i].ssid);
            html += " (";
            html += networks[i].rssi;
            html += " dBm)</option>";
        }
        html += "</select>";
    } else {
        html += "<p>No Wi-Fi networks found. Try refresh.</p>";
    }
    html += "</label>";

    html += htmlInput("Wi-Fi Password", "wifi_password", config.wifiPassword, "password");
    html += htmlInput("Controller IP", "omada_controller_ip", config.omadaControllerIp, "text", "controller.local");
    html += htmlInput("Omada ID", "omada_id", config.omadaId);
    html += htmlInput("Omada Client ID", "omada_client_id", config.omadaClientId);
    html += htmlInput("Omada Client Secret", "omada_client_secret", config.omadaClientSecret, "password");
    html += "<a class=\"button\" href=\"/refresh\">Refresh networks</a> ";
    html += "<button type=\"submit\">Save and reboot</button></form></body></html>";

    server.send(200, "text/html", html);
}

void SetupPortalClass::handleRefresh()
{
    scanNetworks();
    server.sendHeader("Location", "/");
    server.send(303);
}

void SetupPortalClass::handleSave()
{
    AppConfig nextConfig;
    nextConfig.wifiSsid = server.arg("wifi_ssid");
    nextConfig.wifiPassword = server.arg("wifi_password");
    nextConfig.omadaControllerIp = server.arg("omada_controller_ip");
    nextConfig.omadaControllerIp.trim();
    nextConfig.omadaId = server.arg("omada_id");
    nextConfig.omadaClientId = server.arg("omada_client_id");
    nextConfig.omadaClientSecret = server.arg("omada_client_secret");

    if (invalidControllerHost(nextConfig.omadaControllerIp)) {
        server.send(400, "text/plain", "Controller IP must be a host or IP only. Do not include http://, https://, /openapi, or paths.");
        return;
    }

    if (!ConfigManager.save(nextConfig)) {
        server.send(400, "text/plain", "Missing required fields.");
        return;
    }

    server.send(200, "text/html", "<!doctype html><html><body><h1>Saved</h1><p>OmadaPanel is rebooting.</p></body></html>");
    delay(500);
    ESP.restart();
}
