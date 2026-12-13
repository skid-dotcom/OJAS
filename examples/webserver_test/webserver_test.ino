/*
 * OJAS - Web Server Test
 * Platform: ESP32
 * License: MIT
 * Status: Pending hardware validation
 *
 * Standalone Wi-Fi access point and HTTP server.
 */

#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "OJAS-Test";

// Public demonstration password.
// Replace locally before regular use.
const char* password = "ojas-demo123";

WebServer server(80);

const char INDEX_HTML[] = R"HTML(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport"
        content="width=device-width, initial-scale=1.0">
  <title>OJAS</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background: #101510;
      color: white;
      text-align: center;
      padding: 30px;
    }
    h1 {
      font-size: 48px;
      color: #a3e635;
    }
    .card {
      background: #202820;
      padding: 20px;
      border-radius: 16px;
      margin: 20px auto;
      max-width: 400px;
    }
    .online {
      color: #a3e635;
    }
  </style>
</head>
<body>
  <h1>OJAS</h1>
  <p>Smart Fitness &amp; Yoga Assistant</p>

  <div class="card">
    <h2>Device Status</h2>
    <p id="status">Connecting...</p>
    <p>Web Server Test</p>
  </div>

  <script>
    async function updateStatus() {
      const status = document.getElementById("status");

      try {
        const response = await fetch("/status");

        if (!response.ok) {
          throw new Error("Request failed");
        }

        status.textContent = await response.text();
        status.className = "online";

      } catch (error) {
        status.textContent = "Connection lost";
        status.className = "";
      }
    }

    updateStatus();
    setInterval(updateStatus, 2000);
  </script>
</body>
</html>
)HTML";

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_AP);

  if (!WiFi.softAP(ssid, password)) {
    Serial.println("Access point failed.");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("OJAS - Web Server Test");

  Serial.print("Wi-Fi network: ");
  Serial.println(ssid);

  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", INDEX_HTML);
  });

  server.on("/status", HTTP_GET, []() {
    server.send(200, "text/plain", "ESP32 Online");
  });

  server.begin();

  Serial.println("Web server started.");
}

void loop() {
  server.handleClient();
}
