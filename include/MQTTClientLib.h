#ifndef MQTTCLIENTLIB_H
#define MQTTCLIENTLIB_H

#include <WiFi.h>
#include <MQTT.h>
#include <vector>

// Define the maximum packet size for the MQTT client
#define MQTT_MAX_PACKET_SIZE 8192

// How long to wait before retrying a subscription the broker did not acknowledge
#define MQTT_SUBSCRIBE_RETRY_INTERVAL_MS 5000


class MQTTClientLib {
public:
    MQTTClientLib(const String& mqtt_broker, int mqtt_port, const String& clientId, WiFiClient& wifiClient, MQTTClientCallbackSimple callback);
    void connect(bool cleanSession);
    bool connected();
    bool loop();
    bool publish(const String &topic, const String &payload, bool retained, int qos, bool printLogMessages = true);
    bool subscribe(const String& topic);
    bool subscribe(const std::vector<String>& topics);
    bool unsubscribe(const String &topic);
    int lastError();

private:
    // Every topic that was subscribed to at least once, together with the information
    // whether the broker has acknowledged it on the current connection. The client
    // restores these itself after a reconnect instead of relying on a broker side
    // session, which is silently lost whenever the broker restarts.
    struct Subscription {
        String topic;
        bool acknowledged;
    };

    bool sendSubscribe(const String& topic);
    void rememberSubscription(const String& topic, bool acknowledged);
    void resubscribeAll();
    void retryPendingSubscriptions();

    MQTTClient mqttClient;
    String clientId;
    String mqtt_broker;
    std::vector<Subscription> subscriptions;
    uint32_t nextSubscribeRetryMs = 0;
};

#endif // MQTTCLIENTLIB_H
