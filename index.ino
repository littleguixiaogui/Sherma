#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "WiFiinfo.h"

#include "index.h"//where all the webpage design
#include "DHT.h"
//sd card
#include <SD.h>
#include <SPI.h>

//time stamp
#include <NTPClient.h>
#include <WiFiUdp.h>

//#define PIN_A0 A0

/*
Pin Define:
lightness       A0
humi and Temp   D1  5

SD card module:
VCC   VCC
GND   GND
CS    D4    2
CLK   D5    14
MISO  

*/

DHT dht2(5,DHT11);//humi and temp:D1=5

File SensorData;

const long utcOffsetInSeconds=28800;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP,"pool.ntp.org",utcOffsetInSeconds);

ESP8266WebServer server(80);

float getLightness(){
  int sensorValue = analogRead(A0);// AO - A0 on board
  float voltage=sensorValue*(5.0/1024.0);
  return voltage;
}

float getTemp(){
  return dht2.readTemperature();
}

float getHumi(){
  return dht2.readHumidity();
}

float getMois(){
  //float mois=(1024-analogRead(PIN_A0))/((1024-464)/100);
  float mois=55.55;
  return mois;
}

String getTimeStamp(){
  timeClient.update();
  time_t now=timeClient.getEpochTime();
  struct tm *ptm=localtime(&now);
  int y=ptm->tm_year+1900;
  int m=ptm->tm_mon+1;
  int d=ptm->tm_mday;
  int hh=ptm->tm_hour;
  int mm=ptm->tm_min;
  int ss=ptm->tm_sec;
  return String(y)+"-"+String(m)+"-"+String(d)+"_"+String(hh)+":"+String(mm)+":"+String(ss);
}

void setup(){
  Serial.begin(115200);
  //web part
  WiFi.begin(SSID,PASSWORD);//connect to wifi
  while (WiFi.status() != WL_CONNECTED){
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi ^^");

  Serial.print("ESP8266 Web Server's IP address: ");//print ip address
  Serial.print(WiFi.localIP());

  server.on("/",HTTP_GET,[](){//define a route to serve the HTML page
    Serial.println("main page request");//for debugging
    Serial.println("GET /");//for debugging
    server.send(200,"text/html",webpage);
  });

  server.on("/deviceCheck.html",HTTP_GET,[](){//define a route to serve the HTML page
    Serial.println("GET /deviceCheck.html");
    server.send(200,"text/html",deviceCheck);
  });

  server.on("/observe.html",HTTP_GET,[](){//define a route to serve the HTML page
    Serial.println("GET /observe.html");
    server.send(200,"text/html",observe);
  });

  server.on("/storage.html",HTTP_GET,[](){
    Serial.println("GET /storage.html");
    server.send(200,"text/html",storage);
  });

  server.on("/allSensorRequest",HTTP_GET,[](){
    Serial.println("all sensor request");
    float lightness=getLightness();
    float temperature=getTemp();
    float humidity=getHumi();
    float moisture=getMois();

    String timeNow=getTimeStamp();
    String json=timeNow+","+String(lightness,2)+","+String(temperature,2)+","+String(humidity,2)+","+String(moisture,2);

    Serial.println("Initial SD card...");
    if(!SD.begin(2)){
      Serial.println("SD initial failed");
    }else{
      Serial.println("SD initial success");
    }
    
    SensorData=SD.open("SensorData.txt",FILE_WRITE);
    if(SensorData){
      SensorData.println(String(json));
      SensorData.close();
      Serial.println("log success");
    }else{
      Serial.println("error: write file");
    }
    Serial.println("all sensor json: "+json);
    server.send(200,"text/plain",json);
  });

  server.on("/readStoredData",HTTP_GET,[](){
    //String fileData="";
    Serial.println("GET stored data");

    SensorData=SD.open("SensorData.txt");
    if(SensorData){
      Serial.println("open file success.");
      
      while(SensorData.available()){
        Serial.write(SensorData.read());
        //fileData+=char(SensorData.read());
      }
      SensorData.close();
      Serial.println("file read success");
    }else{
      Serial.println("error to open file.");
    }
    Serial.println(fileData);
    server.send(200,"text/plain",fileData);
  });

  server.begin();

  dht2.begin();
  timeClient.begin();
  SD.begin(2);
}

void loop(){
  server.handleClient();

}