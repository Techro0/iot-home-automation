#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <math.h>

#ifndef WIFI_SSID
  #define WIFI_SSID "Wokwi-GUEST"
#endif
#ifndef WIFI_PASSWORD
  #define WIFI_PASSWORD ""
#endif
#ifndef MQTT_HOST
  #define MQTT_HOST "broker.hivemq.com"
#endif
#ifndef MQTT_PORT
  #define MQTT_PORT 1883
#endif
#ifndef MQTT_USER
  #define MQTT_USER ""
#endif
#ifndef MQTT_PASS
  #define MQTT_PASS ""
#endif

#define DEVICE_ID "dev01"
#define LIGHT_TOPIC_SET   "home/light1/set"
#define LIGHT_TOPIC_STATE "home/light1/state"
#define PLUG_TOPIC_SET    "home/plug1/set"
#define PLUG_TOPIC_STATE  "home/plug1/state"
#define ENV_TOPIC_TELEM   "home/env1/telemetry"
#define TELEMETRY_PERIOD_MS 5000UL

struct LightState { bool on=false; uint8_t brightness=0; } light;
struct PlugState { bool on=false; } plug;

WiFiClient espClient; PubSubClient mqtt(espClient);
unsigned long lastTelemetry=0;

void publishLightState(){ StaticJsonDocument<128> d; d["state"]=light.on?"ON":"OFF"; d["brightness"]=light.brightness; char b[128]; size_t n=serializeJson(d,b,sizeof(b)); mqtt.publish(LIGHT_TOPIC_STATE,b,n); }
void publishPlugState(){ StaticJsonDocument<96> d; d["state"]=plug.on?"ON":"OFF"; char b[96]; size_t n=serializeJson(d,b,sizeof(b)); mqtt.publish(PLUG_TOPIC_STATE,b,n); }
void sendTelemetry(){ float t=millis()/1000.0f; float temp=24.0f+3.5f*sinf(t/6.5f); float hum=50.0f+12.0f*sinf(t/9.0f+1); StaticJsonDocument<128> d; d["temp"]=temp; d["hum"]=hum; char b[128]; size_t n=serializeJson(d,b,sizeof(b)); mqtt.publish(ENV_TOPIC_TELEM,b,n); }

void onMsg(char* topic, byte* payload, unsigned int len){ StaticJsonDocument<256> d; if(deserializeJson(d,payload,len)) return; String t=topic;
  if(t==LIGHT_TOPIC_SET){ const char* st=d["state"]|"OFF"; light.on=(String(st)=="ON"); if(d.containsKey("brightness")){ int b=d["brightness"].as<int>(); light.brightness=(uint8_t)constrain(b,0,255);} else { light.brightness=light.on?255:0;} publishLightState(); }
  else if(t==PLUG_TOPIC_SET){ const char* st=d["state"]|"OFF"; plug.on=(String(st)=="ON"); publishPlugState(); }
}
void ensureMqtt(){ while(!mqtt.connected()){ String cid=String("esp32-")+DEVICE_ID+"-"+String((uint32_t)esp_random(),HEX); bool ok = String(MQTT_USER).length()? mqtt.connect(cid.c_str(), MQTT_USER, MQTT_PASS) : mqtt.connect(cid.c_str()); if(ok){ mqtt.subscribe(LIGHT_TOPIC_SET); mqtt.subscribe(PLUG_TOPIC_SET); publishLightState(); publishPlugState(); } else { delay(1000);} } }
void setup(){ Serial.begin(115200); WiFi.mode(WIFI_STA); WiFi.begin(WIFI_SSID, WIFI_PASSWORD); int tries=0; while(WiFi.status()!=WL_CONNECTED && tries<80){ delay(250); tries++; } mqtt.setServer(MQTT_HOST, MQTT_PORT); mqtt.setCallback(onMsg); randomSeed(esp_random()); }
void loop(){ if(!mqtt.connected()) ensureMqtt(); mqtt.loop(); unsigned long now=millis(); if(now-lastTelemetry>=TELEMETRY_PERIOD_MS){ lastTelemetry=now; sendTelemetry(); } }
