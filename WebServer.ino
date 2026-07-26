#include <WiFi.h>

WiFiServer server;

void setup() {

  Serial.begin(115200);

  const String ssid = "SLT-FIBRE-846";
  const String password = "150641512";

  WiFi.begin(ssid.c_str(), password.c_str());

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println("\nConnected");
  Serial.println(WiFi.localIP());

  server = WiFiServer(80);
  server.begin();
}

void loop() {

  WiFiClient client = server.available();

  if (client) {

    // HTTP Header
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type:text/html");
    client.println();

    // HTML Starts
    client.println("<!DOCTYPE html>");
    client.println("<html>");

    // Head Section
    client.println("<head>");
    client.println("<title>ESP32 Web Server</title>");

    // CSS
    client.println("<style>");
    client.println("body {");
    client.println("  margin: 0;");
    client.println("  padding: 0;");
    client.println("  font-family: Arial, sans-serif;");
    client.println("  background: linear-gradient(to right, #4facfe, #00f2fe);");
    client.println("  display: flex;");
    client.println("  justify-content: center;");
    client.println("  align-items: center;");
    client.println("  height: 100vh;");
    client.println("}");

    client.println(".container {");
    client.println("  background: white;");
    client.println("  padding: 30px;");
    client.println("  border-radius: 15px;");
    client.println("  box-shadow: 0 0 20px rgba(0,0,0,0.2);");
    client.println("  text-align: center;");
    client.println("}");

    client.println("h1 {");
    client.println("  color: #333;");
    client.println("}");

    client.println("p {");
    client.println("  color: #666;");
    client.println("}");

    client.println(".btn {");
    client.println("  background-color: #4CAF50;");
    client.println("  color: white;");
    client.println("  border: none;");
    client.println("  padding: 12px 25px;");
    client.println("  border-radius: 8px;");
    client.println("  cursor: pointer;");
    client.println("  font-size: 16px;");
    client.println("}");

    client.println(".btn:hover {");
    client.println("  background-color: #45a049;");
    client.println("}");

    client.println("</style>");
    client.println("</head>");

    // Body Section
    client.println("<body>");
    client.println("<div class='container'>");
    client.println("<h1>Hello ! I'm ESP32</h1>");
    client.println("<p>Welcome to my web server.</p>");
    client.println("<button class='btn'>ESP32 Connected</button>");
    client.println("</div>");
    client.println("</body>");

    client.println("</html>");

    delay(1);
    client.stop();
  }
}