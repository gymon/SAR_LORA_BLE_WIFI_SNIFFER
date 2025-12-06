#include <Arduino.h>
#include <WiFi.h>
#include <NimBLEDevice.h>
#include <TinyGPSPlus.h>

#ifndef WIFI_SCAN_INTERVAL_MS
#define WIFI_SCAN_INTERVAL_MS 15000UL
#endif

#ifndef BLE_SCAN_DURATION_S
#define BLE_SCAN_DURATION_S 5
#endif

#ifndef GPS_RX_PIN
#define GPS_RX_PIN 34
#endif

#ifndef GPS_TX_PIN
#define GPS_TX_PIN 12
#endif

HardwareSerial GPSSerial(1);
TinyGPSPlus gps;

NimBLEScan *bleScan = nullptr;
unsigned long lastScanMs = 0;

void printGpsData()
{
  if (gps.location.isValid())
  {
    Serial.printf("GPS: lat %.6f, lon %.6f", gps.location.lat(), gps.location.lng());
    if (gps.altitude.isValid())
    {
      Serial.printf(", alt %.1f m", gps.altitude.meters());
    }
    if (gps.hdop.isValid())
    {
      Serial.printf(", HDOP %.2f", gps.hdop.hdop());
    }
    if (gps.satellites.isValid())
    {
      Serial.printf(", sats %u", gps.satellites.value());
    }
    Serial.println();
  }
  else
  {
    Serial.println("GPS: waiting for valid fix...");
  }
}

void pollGps()
{
  while (GPSSerial.available())
  {
    gps.encode(GPSSerial.read());
  }
}

void scanWifi()
{
  Serial.println("\n--- Wi-Fi scan start ---");
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(100);

  int n = WiFi.scanNetworks(/*async=*/false, /*hidden=*/true);
  if (n <= 0)
  {
    Serial.println("No networks found");
    return;
  }

  Serial.printf("Found %d networks\n", n);
  for (int i = 0; i < n; ++i)
  {
    Serial.printf("%2d) SSID:%s RSSI:%d dBm Ch:%d BSSID:%s Encrypt:%d\n",
                  i + 1,
                  WiFi.SSID(i).c_str(),
                  WiFi.RSSI(i),
                  WiFi.channel(i),
                  WiFi.BSSIDstr(i).c_str(),
                  WiFi.encryptionType(i));
  }
  WiFi.scanDelete();
  Serial.println("--- Wi-Fi scan end ---");
}

void scanBle()
{
  Serial.println("\n--- BLE scan start ---");
  if (!bleScan)
  {
    bleScan = NimBLEDevice::getScan();
    bleScan->setActiveScan(true);
    bleScan->setInterval(45);
    bleScan->setWindow(15);
  }

  NimBLEScanResults results = bleScan->start(BLE_SCAN_DURATION_S, false);
  int count = results.getCount();
  if (count == 0)
  {
    Serial.println("No BLE devices found");
  }
  else
  {
    Serial.printf("Found %d BLE devices\n", count);
    for (int i = 0; i < count; ++i)
    {
      NimBLEAdvertisedDevice device = results.getDevice(i);
      std::string name = device.getName();
      Serial.printf("%2d) %s | RSSI:%d dBm | Addr:%s | AdvType:%d\n",
                    i + 1,
                    name.empty() ? "<no name>" : name.c_str(),
                    device.getRSSI(),
                    device.getAddress().toString().c_str(),
                    device.getAdvType());
    }
  }
  bleScan->clearResults();
  Serial.println("--- BLE scan end ---");
}

void setup()
{
  Serial.begin(115200);
  while (!Serial)
  {
    delay(10);
  }

  Serial.println("SAR WiFi+BLE+GPS scanner starting...");
  Serial.printf("GPS RX pin: %d, TX pin: %d\n", GPS_RX_PIN, GPS_TX_PIN);

  GPSSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);

  NimBLEDevice::init("");
  WiFi.mode(WIFI_OFF);
}

void loop()
{
  pollGps();

  unsigned long now = millis();
  if (now - lastScanMs >= WIFI_SCAN_INTERVAL_MS)
  {
    printGpsData();
    scanWifi();
    scanBle();
    lastScanMs = now;
    Serial.println("====================\n");
  }
}
