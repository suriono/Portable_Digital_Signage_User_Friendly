#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Adafruit_NeoMatrix.h>
#include <Adafruit_GFX.h>
#include <EEPROM.h>

// --------- Neomatrix ------
#define NEOPIXEL_PIN    5  // 0=D3 5=D1 12=D6 for NodeMCU
#define NCOLUMNS        32  // number of pixel columns
#define CHAR_WIDTH      6   // font width
Adafruit_NeoMatrix matrix = Adafruit_NeoMatrix(NCOLUMNS, 8, NEOPIXEL_PIN,
      NEO_MATRIX_TOP  + NEO_MATRIX_LEFT + NEO_MATRIX_COLUMNS + 
      NEO_MATRIX_ZIGZAG, NEO_GRB + NEO_KHZ800);
String scroll_message;      //  = "Welcome to River Hills";

ESP8266WebServer server(80);

// EEPROM -----
#define EEPROM_SIZE      512   // size of EEPROM allocated
#define MSG_SIZE         62    // message size
#define MSG_STRUCT_SIZE  64    // number of bytes each message struct
#define DEFAULT_MSG      "Welcome to River Hills"
struct Message {         // total size = 2 + 62 = 64 bytes
  uint16_t  count;       // 16-bit = 2 bytes for ESP8266
  char msg[MSG_SIZE];    // 1 byte each character
};
Message Last_Msg;        // last message from the EEPROM

// ==============================================

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP8266 Input Form</title>
</head>
<body>
  <h1>Enter Text</h1>
  <form action="/submit" method="GET">
    <input type="text" style="font-size: 36px;" name="msg" placeholder="Enter text">
    <input type="submit" value="SEND" style="font-size: 36px;">
  </form>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

// ================ SUBMIT button================================

void handleSubmit() {
  scroll_message = server.arg("msg");
  EEPROM_write(Last_Msg.count+1, scroll_message);   // write to EEPROM to store the last message

  Serial.print("Received: ");
  Serial.println(scroll_message);

  server.send(200, "text/html",
              "<h1>Message received: " + scroll_message + " </h1><a href='/'><h1>Back</h1></a>");
}

// ===================== SETUP ==========================

void setup() {
  Serial.begin(57600);
  EEPROM.begin(EEPROM_SIZE);

  //ESP.eraseConfig(); delay(1000);
  WiFi.setOutputPower(0.0);
  WiFi.enableAP(true);
  WiFi.mode(WIFI_AP_STA);
  if (WiFi.softAP("Church Meeting 1","Meeting01")) {
    Serial.println("Access Point is ready");
    Serial.print("SSID: "); Serial.println(WiFi.SSID());
  }
  delay(1000);

  Last_Msg = EEPROM_Last_Message();           // used the last stored msg in the EEPROM
  scroll_message = String(Last_Msg.msg);      // used the last stored msg in the EEPROM

//  WiFi.begin(ssid, password);
//  Serial.print("Connecting");

 // while (WiFi.status() != WL_CONNECTED) {
 //   delay(500);
 //   Serial.print(".");
 // }

  Serial.println();
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());
  
  Serial.print("Connected. IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/submit", handleSubmit);

  server.begin();
  Serial.println("HTTP server started");

  Neopixel_Initial();
}

// =======================================

void loop() {
//  server.handleClient();
  Send_Text(scroll_message, 30);
}
