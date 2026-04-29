#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <Servo.h>

// ---------------- WIFI ----------------
const char* ssid = "POCO M6 Plus 5G";
const char* password = "Amrutha@18";

// ---------------- TELEGRAM ----------------
#define BOT_TOKEN "8698824321:AAFUJw6iWzywHGuP-BTRA_67kbUdawuTTbU"
#define CHAT_ID "5164109805"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

// ---------------- WEB SERVER ----------------
ESP8266WebServer server(80);

// ---------------- SERVO ----------------
Servo servo;

// ---------------- OTP ----------------
String currentOTP = "";
unsigned long otpTime = 0;
const int otpValidity = 30000; // 30 seconds

// ---------------- HTML PAGE ----------------
String webpage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>Smart Door Lock</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
</head>
<body style="text-align:center; font-family:Arial;">
  <h2> Smart Door Lock</h2>
  <form action="/verify">
    <input type="text" name="otp" placeholder="Enter OTP" required>
    <br><br>
    <input type="submit" value="Unlock">
  </form>
</body>
</html>
)rawliteral";

// ---------------- ROOT PAGE ----------------
void handleRoot() {
  server.send(200, "text/html", webpage);
}

// ---------------- VERIFY OTP ----------------
void handleVerify() {
  String enteredOTP = server.arg("otp");

  if (enteredOTP == currentOTP && (millis() - otpTime <= otpValidity)) {

    servo.write(90); // Unlock
    bot.sendMessage(CHAT_ID, "Door Opened ", "");

    server.send(200, "text/html", "<h2 style='color:green;'>Access Granted </h2>");

    delay(5000);
    servo.write(0); // Lock again

  } else {
    bot.sendMessage(CHAT_ID, "Wrong or Expired OTP ", "");
    server.send(200, "text/html", "<h2 style='color:red;'>Access Denied </h2>");
  }
}

// ---------------- GENERATE OTP ----------------
String generateOTP() {
  String otp = "";
  for (int i = 0; i < 4; i++) {
    otp += String(random(0, 10));
  }
  return otp;
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  servo.attach(2); // D4
  servo.write(0);  // Locked

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  client.setInsecure();

  // Web server routes
  server.on("/", handleRoot);
  server.on("/verify", handleVerify);
  server.begin();

  bot.sendMessage(CHAT_ID, "🚪 Smart Door Lock Ready", "");
}

// ---------------- LOOP ----------------
void loop() {

  server.handleClient();

  int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

  while (numNewMessages) {
    for (int i = 0; i < numNewMessages; i++) {

      String chat_id = bot.messages[i].chat_id;
      String text = bot.messages[i].text;

      // 10.39.49.219Allow only owner
      if (chat_id != CHAT_ID) {
        bot.sendMessage(chat_id, "Access Denied ", "");
        continue;
      }

      // Generate OTP
      if (text == "GET OTP") {
        currentOTP = generateOTP();
        otpTime = millis();

        bot.sendMessage(CHAT_ID, " Your OTP: " + currentOTP, "");
        Serial.println("Generated OTP: " + currentOTP);
      }
    }

    numNewMessages = bot.getUpdates(bot.last_message_received + 1);
  }
}
