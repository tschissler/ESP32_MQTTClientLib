#ifndef MQTTCLIENTLIB_H
#define MQTTCLIENTLIB_H

#include <WiFi.h>
#include <MQTT.h>
#include <vector>

// Define the maximum packet size for the MQTT client
#define MQTT_MAX_PACKET_SIZE 8192


class MQTTClientLib {
public:
    MQTTClientLib(const String& mqtt_broker, int mqtt_port, const String& clientId, WiFiClient& wifiClient, MQTTClientCallbackSimple callback);
    void connect(bool cleanSession);
    bool loop();
    bool publish(const String &topic, const String &payload, bool retained, int qos, bool printLogMessages = true);
    bool subscribe(const String& topic);
    bool subscribe(const std::vector<String>& topics);
    bool unsubscribe(const String &topic);
    int lastError();

private:
    MQTTClient mqttClient;
    String clientId;
    String mqtt_broker;
};

#endif // MQTTCLIENTLIB_H