#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "FS.h"
#include "SD.h"
#include "SPI.h"
#include <WiFi.h>
#include <WebServer.h>
#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
#define OLED_RESET     -1 
#define SCREEN_ADDRESS 0x3C
const int CS_PIN = 5;
const char *ssid = "placeholder";
const char *password = "placeholder";
WebServer server(80);
void handleRoot();
void handleWebFile();
String getContentType(String filename);

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("\n--- Testare Modul SD Card ---");

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("Eroare: Ecranul OLED nu a fost gasit"));
    for(;;); 
  }

  display.clearDisplay();
  display.setTextSize(1);      
  display.setTextColor(SSD1306_WHITE); 
  display.setCursor(0, 0);     

  display.println(F("Init SD Card..."));
  display.display(); 

  // Initializare SD
  if(!SD.begin(CS_PIN)){
    display.println(F("EROARE: SD Mount Fail!"));
    display.display();
    return;
  }

  uint8_t cardType = SD.cardType();

  if(cardType == CARD_NONE){
    display.println(F("EROARE: Lipsa Card!")); 
    display.display();
    return;
  }

  display.print(F("Tip: "));
  if(cardType == CARD_MMC){
    display.println(F("MMC"));
  } else if(cardType == CARD_SD){
    display.println(F("SDSC")); 
  } else if(cardType == CARD_SDHC){
    display.println(F("SDHC"));
  } else {
    display.println(F("NECUNOSCUT"));
  }

  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  display.print(F("Size: "));
  display.print(cardSize);
  display.println(F(" MB"));
  
  display.println(F("--- SUCCESS ---"));
  display.display();
  delay(2000);
  display.clearDisplay();
  display.setTextSize(1);      
  display.setTextColor(SSD1306_WHITE); 
  display.setCursor(0, 0);
  display.println(F("Configurare WiFi..."));
  display.display();
  delay(2000);
  display.clearDisplay();
  display.setTextSize(1);      
  display.setTextColor(SSD1306_WHITE); 
  display.setCursor(0, 0);
  if(!WiFi.softAP(ssid,password)){
    display.println("Soft AP creation failed.");
    display.display();
    while(1);
  };
  IPAddress IP = WiFi.softAPIP();
  display.println(F("--- MOD WIFI AP ---"));
  display.print(F("SSID: "));
  display.println(ssid);
  display.print(F("Pass: "));
  display.println(password);
  display.println(F("-----------------"));
  display.print(F("IP:   "));
  display.println(IP); 
  display.display();
  server.on("/", handleRoot);
  server.onNotFound(handleWebFile);
  server.begin();
  Serial.println("HTTP server started");

}

void loop() {
 server.handleClient();
}
void handleRoot(){
  String path = "/";
  if(server.hasArg("dir")) {
    path = server.arg("dir"); // Daca URL-ul e /?dir=/DCIM, atunci path devine /DCIM
  }

  File root = SD.open(path);
  if(!root || !root.isDirectory()){
    server.send(500, "text/plain", "Eroare: Folder invalid");
    return;
  }

  
  String html = "<!DOCTYPE html><html>";
  html += "<head><meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>Explorer</title>";
  html += "<style>";
  html += "body{font-family:'Helvetica', sans-serif; background-color:#222; color:#fff; padding:10px;}";
  html += "h3{border-bottom: 1px solid #555; padding-bottom:5px; margin-top:0;}";
  html += "a{display:block; padding:12px; background:#444; margin:8px 0; text-decoration:none; color:#fff; border-radius:5px; font-size:16px; border:1px solid #555;}";
  html += "a.dir{background:#333; border-color:#888; font-weight:bold;}"; 
  html += "a:hover{background:#007bff; border-color:#007bff;}";
  html += ".info{font-size:12px; color:#aaa; display:block; margin-top:3px;}";
  html += "</style></head><body>";

  
  html += "<h3>Folder: " + path + "</h3>";

  
  if(path != "/") {
      
      int lastSlash = path.lastIndexOf('/');
      String parent = path.substring(0, lastSlash);
      if(parent == "") parent = "/"; 
      
      html += "<a href='/?dir=" + parent + "' class='dir'>⬅INAPOI ...</a>";
  }

  File file = root.openNextFile();
  while (file) {
      String fileName = file.name();
      // Ignoram fisierele de sistem
      if(!fileName.startsWith("/System Volume Information")){
          
          if(file.isDirectory()) {
             String fullPath = path;
             if(fullPath != "/") fullPath += "/";
             if(String(file.name()).startsWith("/")) fullPath = file.name();
             else fullPath += file.name();

             html += "<a href='/?dir=" + fullPath + "' class='dir'>" + fileName + "</a>";
          
          } else {
             String fullPath = path;
             if(fullPath != "/") fullPath += "/";
             if(String(file.name()).startsWith("/")) fullPath = "";
             fullPath += file.name();

             html += "<a href='" + fullPath + "'>" + fileName;
             html += "<span class='info'>" + String(file.size() / 1024.0, 1) + " KB</span></a>";
          }
      }
      file = root.openNextFile();
  }

  html += "</body></html>";
  server.send(200, "text/html", html);
}
void handleWebFile() {
  String path = server.uri();
  if (SD.exists(path)) {
    File file = SD.open(path, "r");
    String contentType = getContentType(path);
    server.streamFile(file, contentType);
    file.close();
  } else {
    server.send(404, "text/plain", "404: Fisier negasit");
  }
}
String getContentType(String filename) {
  if (filename.endsWith(".jpg") || filename.endsWith(".JPG")) return "image/jpeg";
  else if (filename.endsWith(".jpeg") || filename.endsWith(".JPEG")) return "image/jpeg";
  else if (filename.endsWith(".png") || filename.endsWith(".PNG")) return "image/png";
  else if (filename.endsWith(".gif")) return "image/gif";
  return "text/plain"; 
}
