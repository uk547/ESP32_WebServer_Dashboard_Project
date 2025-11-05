ESP32_Web_Dashboard_Project

1.  Uses WiFi.h, WebServer.h, ArduinoJson.h, and DHT.h libraries.
2.  Controls an LED on GPIO 2 and reads a DHT11 sensor on GPIO 4.
3.  Creates a web server on port 80 using WebServer.
4.  Stores LED state, WiFi credentials, temperature, and humidity
    globally.
5.  Hosts a complete HTML dashboard stored in program memory.
6.  Dashboard displays WiFi mode, SSID, IP, RSSI, LED state,
    temperature, and humidity.
7.  JavaScript on the webpage calls /api/status every 2 seconds for live
    updates.
8.  Buttons on the webpage send POST requests to /api/led to control the
    LED.
9.  Users can enter SSID and password to connect ESP32 to WiFi via
    /api/connect.
10. handleRoot() sends the webpage to the client.
11. handleStatus() sends a JSON response with all real-time system data.
12. handleLED() receives ‘on’ or ‘off’ and controls the LED.
13. handleConnect() receives WiFi credentials and attempts to connect
    for 10 seconds.
14. setup() initializes serial, pins, the DHT sensor, creates an Access
    Point, and starts the server.
15. The ESP32 Access Point name includes part of the MAC address for
    uniqueness.
16. loop() constantly processes web requests using
    server.handleClient().
17. Temperature and humidity are refreshed every 2 seconds using
    millis().
18. The system allows real-time monitoring and control directly from a
    browser.
19. The design is ideal for IoT dashboards and home automation projects.
20. Combines AP mode, STA mode, JSON APIs, and web UI for a complete IoT
    solution.
