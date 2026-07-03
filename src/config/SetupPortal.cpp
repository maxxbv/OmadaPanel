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

    String htmlInput(const char* label, const char* name, const String& value, const char* type = "text")
    {
        String html = "<label>";
        html += label;
        html += "<input name=\"";
        html += name;
        html += "\" type=\"";
        html += type;
        html += "\" value=\"";
        html += htmlEscape(value);
        html += "\" required></label>";
        return html;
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

    WiFi.mode(WIFI_AP);
    WiFi.softAPConfig(SETUP_IP, SETUP_GATEWAY, SETUP_SUBNET);
    WiFi.softAP(SETUP_SSID, SETUP_PASSWORD);

    server.on("/", HTTP_GET, [this]() { handleRoot(); });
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

void SetupPortalClass::handleRoot()
{
    const AppConfig& config = ConfigManager.config();

    String html;
    html.reserve(2600);
    html += "<!doctype html><html><head><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">";
    html += "<title>OmadaPanel Setup</title>";
    html += "<style>body{font-family:Arial,sans-serif;margin:24px;max-width:560px}label{display:block;margin:14px 0;font-weight:600}input{box-sizing:border-box;width:100%;padding:10px;margin-top:6px}button{padding:12px 16px;margin-top:12px}</style>";
    html += "</head><body><h1>OmadaPanel Setup</h1><form method=\"post\" action=\"/save\">";
    html += htmlInput("Wi-Fi SSID", "wifi_ssid", config.wifiSsid);
    html += htmlInput("Wi-Fi Password", "wifi_password", config.wifiPassword, "password");
    html += htmlInput("Omada Base URL", "omada_base_url", config.omadaBaseUrl);
    html += htmlInput("Omada ID", "omada_id", config.omadaId);
    html += htmlInput("Omada Client ID", "omada_client_id", config.omadaClientId);
    html += htmlInput("Omada Client Secret", "omada_client_secret", config.omadaClientSecret, "password");
    html += "<button type=\"submit\">Save and reboot</button></form></body></html>";

    server.send(200, "text/html", html);
}

void SetupPortalClass::handleSave()
{
    AppConfig nextConfig;
    nextConfig.wifiSsid = server.arg("wifi_ssid");
    nextConfig.wifiPassword = server.arg("wifi_password");
    nextConfig.omadaBaseUrl = server.arg("omada_base_url");
    nextConfig.omadaId = server.arg("omada_id");
    nextConfig.omadaClientId = server.arg("omada_client_id");
    nextConfig.omadaClientSecret = server.arg("omada_client_secret");

    if (!ConfigManager.save(nextConfig)) {
        server.send(400, "text/plain", "Missing required fields.");
        return;
    }

    server.send(200, "text/html", "<!doctype html><html><body><h1>Saved</h1><p>OmadaPanel is rebooting.</p></body></html>");
    delay(500);
    ESP.restart();
}
