#ifdef ESP32
#include "EspIdfMqttClient.h"
#include "Infra/Certs/EmqxslCa.h"
#include "Infra/Certs/LetsEncryptISRGRootX1.h"
#include "esp_log.h"
#include <cstring>
#include <string>
extern "C"
{
#include "esp_crt_bundle.h"
}

namespace iotsmartsys::platform::espressif
{
    namespace
    {
        const char *safeCstr(const char *value)
        {
            return value ? value : "";
        }

        bool isSecureUri(const char *uri)
        {
            if (!uri)
            {
                return false;
            }
            return (std::strncmp(uri, "mqtts://", 8) == 0) || (std::strncmp(uri, "wss://", 6) == 0);
        }

        std::string extractHostFromUri(const char *uri)
        {
            if (!uri)
            {
                return std::string();
            }

            const char *schemeEnd = std::strstr(uri, "://");
            const char *hostStart = schemeEnd ? (schemeEnd + 3) : uri;
            if (!hostStart || *hostStart == '\0')
            {
                return std::string();
            }

            const char *hostEnd = hostStart;
            while (*hostEnd && *hostEnd != ':' && *hostEnd != '/')
            {
                ++hostEnd;
            }
            return std::string(hostStart, (std::size_t)(hostEnd - hostStart));
        }

        bool endsWith(const std::string &value, const char *suffix)
        {
            if (!suffix)
            {
                return false;
            }
            const std::size_t suffixLen = std::strlen(suffix);
            if (value.size() < suffixLen)
            {
                return false;
            }
            return std::memcmp(value.data() + (value.size() - suffixLen), suffix, suffixLen) == 0;
        }

        const char *selectServerCaForUri(const char *uri)
        {
            if (!isSecureUri(uri))
            {
                return nullptr;
            }

            const std::string host = extractHostFromUri(uri);
            if (host == "emqxsl.com" || endsWith(host, ".emqxsl.com"))
            {
                return EMQXSL_CA_PEM;
            }

            // Default CA used by existing HiveMQ/Let's Encrypt endpoints.
            return ISRG_ROOT_X1_PEM;
        }
    } // namespace

    EspIdfMqttClient::EspIdfMqttClient(iotsmartsys::core::ILogger &log)
        : _logger(log)
    {
    }

    EspIdfMqttClient::~EspIdfMqttClient()
    {
        destroyClient();
    }

    void EspIdfMqttClient::destroyClient()
    {
        if (!_client)
        {
            return;
        }
        esp_mqtt_client_stop(_client);
        esp_mqtt_client_destroy(_client);
        _client = nullptr;
        _connected = false;
    }

    bool EspIdfMqttClient::hasConfigChanged(const iotsmartsys::core::TransportConfig &cfg) const
    {
        return _cfgUri != safeCstr(cfg.uri) ||
               _cfgClientId != safeCstr(cfg.clientId) ||
               _cfgUsername != safeCstr(cfg.username) ||
               _cfgPassword != safeCstr(cfg.password) ||
               _cfgKeepAliveSec != cfg.keepAliveSec ||
               _cfgCleanSession != cfg.cleanSession;
    }

    bool EspIdfMqttClient::begin(const iotsmartsys::core::TransportConfig &cfg)
    {
        if (_client && hasConfigChanged(cfg))
        {
            _logger.info("MQTT", "Reinitializing MQTT client due to config/profile change.");
            destroyClient();
        }

        if (_client)
        {
            return true;
        }

        // Enable verbose TLS and transport logs to help debug handshake issues.
        // These will print to serial (monitor) and can be removed after diagnosis.
        esp_log_level_set("esp_tls", ESP_LOG_DEBUG);
        esp_log_level_set("esp-tls-mbedtls", ESP_LOG_DEBUG);
        esp_log_level_set("esp-tls", ESP_LOG_DEBUG);
        esp_log_level_set("TRANSPORT_WS", ESP_LOG_DEBUG);
        esp_log_level_set("TRANSPORT_BASE", ESP_LOG_DEBUG);
        esp_log_level_set("MQTT_CLIENT", ESP_LOG_DEBUG);
        esp_log_level_set("esp_crt_bundle", ESP_LOG_DEBUG);

        const char *serverCa = selectServerCaForUri(cfg.uri);
        const std::string host = extractHostFromUri(cfg.uri);
        if (serverCa)
        {
            _logger.info("MQTT", "TLS CA selected: %s (host=%s)",
                         (serverCa == EMQXSL_CA_PEM) ? "EMQXSL" : "ISRG_ROOT_X1",
                         host.c_str());
        }

        esp_mqtt_client_config_t c{};
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
        c.broker.address.uri = cfg.uri;
        c.credentials.client_id = cfg.clientId;
        c.credentials.username = cfg.username;
        c.credentials.authentication.password = cfg.password;
        c.session.keepalive = cfg.keepAliveSec;
        c.session.disable_clean_session = cfg.cleanSession ? 0 : 1;
        if (serverCa)
        {
            c.broker.verification.certificate = serverCa;
            c.broker.verification.skip_cert_common_name_check = false;
        }
#else
        c.uri = cfg.uri;
        c.client_id = cfg.clientId;
        c.username = cfg.username;
        c.password = cfg.password;
        c.keepalive = cfg.keepAliveSec;
        c.disable_clean_session = cfg.cleanSession ? 0 : 1;
        if (serverCa)
        {
            c.cert_pem = serverCa;
            c.skip_cert_common_name_check = false;
        }
#endif

        _client = esp_mqtt_client_init(&c);
        if (!_client)
        {
            return false;
        }

        esp_err_t r = esp_mqtt_client_register_event(_client, MQTT_EVENT_ANY,
                                                     (esp_event_handler_t)&EspIdfMqttClient::eventHandlerBridge,
                                                     this);
        if (r != ESP_OK)
        {
           _logger.error("[MQTT DBG] register_event failed: %d\n", (int)r);
        }

        _clientIdStr = cfg.clientId ? cfg.clientId : "";
        _brokerStr = cfg.uri ? cfg.uri : "";
        _keepAliveSec = cfg.keepAliveSec;
        _cfgUri = safeCstr(cfg.uri);
        _cfgClientId = safeCstr(cfg.clientId);
        _cfgUsername = safeCstr(cfg.username);
        _cfgPassword = safeCstr(cfg.password);
        _cfgKeepAliveSec = cfg.keepAliveSec;
        _cfgCleanSession = cfg.cleanSession;

        return true;
    }

    void EspIdfMqttClient::start()
    {
        if (_client)
            esp_mqtt_client_start(_client);
    }

    void EspIdfMqttClient::stop()
    {
        if (_client)
            esp_mqtt_client_stop(_client);
        _connected = false;
    }

    bool EspIdfMqttClient::isConnected() const
    {
        return _connected;
    }

    bool EspIdfMqttClient::publish(const char *topic, const void *payload, std::size_t len, bool retain)
    {
        if (!_client)
            return false;
        // qos=0
        int msg_id = esp_mqtt_client_publish(_client, topic, (const char *)payload, (int)len, 0, retain ? 1 : 0);
        return msg_id >= 0;
    }

    int EspIdfMqttClient::enqueueWithBrokerAck(const char *topic, const std::string &payload)
    {
        if (!_client)
        {
            return -1;
        }
        _lastPublishedId.store(-1);
        return esp_mqtt_client_enqueue(_client, topic, payload.data(),
                                       static_cast<int>(payload.size()), 1, 0, true);
    }

    bool EspIdfMqttClient::brokerAcknowledged(int packetId) const
    {
        return packetId > 0 && _lastPublishedId.load() == packetId;
    }

    bool EspIdfMqttClient::republish(const iotsmartsys::core::TransportMessageView &msg)
    {
        if (!_client)
            return false;
        // qos=0
        int msg_id = esp_mqtt_client_publish(_client, msg.topic, (const char *)msg.payload, (int)msg.payloadLen, 0, msg.retain ? 1 : 0);
        return msg_id >= 0;
    }

    bool EspIdfMqttClient::subscribe(const char *topic)
    {
        if (!_client)
            return false;
        int msg_id = esp_mqtt_client_subscribe(_client, topic, 0);
        return msg_id >= 0;
    }

    void EspIdfMqttClient::setOnMessage(iotsmartsys::core::TransportOnMessageFn cb, void *user)
    {
        _onMsg = cb;
        _onMsgUser = user;
    }
    void EspIdfMqttClient::setOnConnected(iotsmartsys::core::TransportOnConnectedFn cb, void *user)
    {
        _onConnected = cb;
        _onConnectedUser = user;
    }

    void EspIdfMqttClient::setOnDisconnected(iotsmartsys::core::TransportOnDisconnectedFn cb, void *user)
    {
        _onDisconnected = cb;
        _onDisconnectedUser = user;
    }

    esp_err_t EspIdfMqttClient::eventHandlerThunk(esp_mqtt_event_handle_t event)
    {
#if ESP_IDF_VERSION < ESP_IDF_VERSION_VAL(5, 0, 0)
        auto *self = static_cast<EspIdfMqttClient *>(event->user_context);
        return self ? self->onEvent(event) : ESP_OK;
#else
        (void)event;
        return ESP_OK;
#endif
    }

    esp_err_t EspIdfMqttClient::eventHandlerBridge(void *handler_arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
    {
        esp_mqtt_event_handle_t event = (esp_mqtt_event_handle_t)event_data;
        if (!event)
            return ESP_OK;

        auto *self = static_cast<EspIdfMqttClient *>(handler_arg);
#if ESP_IDF_VERSION < ESP_IDF_VERSION_VAL(5, 0, 0)
        event->user_context = handler_arg;
        return EspIdfMqttClient::eventHandlerThunk(event);
#else
        return self ? self->onEvent(event) : ESP_OK;
#endif
    }

    esp_err_t EspIdfMqttClient::onEvent(esp_mqtt_event_handle_t event)
    {
        switch (event->event_id)
        {
        case MQTT_EVENT_CONNECTED:
            _connected = true;
            if (_onConnected)
            {
                iotsmartsys::core::TransportConnectedView info{};
                info.clientId = _clientIdStr.empty() ? nullptr : _clientIdStr.c_str();
                info.broker = _brokerStr.empty() ? nullptr : _brokerStr.c_str();
                info.keepAliveSec = _keepAliveSec;
                _onConnected(_onConnectedUser, info);
            }
            break;
        case MQTT_EVENT_DISCONNECTED:
            _connected = false;
            if (_onDisconnected)
                _onDisconnected(_onDisconnectedUser);
            break;
        case MQTT_EVENT_ERROR:
            if (event->error_handle)
            {
                const auto *err = event->error_handle;
                _logger.error(
                    "MQTT",
                    "MQTT_EVENT_ERROR: type=%d tls_esp=0x%x tls_stack=0x%x sock_errno=%d conn_rc=%d",
                    (int)err->error_type,
                    (unsigned int)err->esp_tls_last_esp_err,
                    (unsigned int)err->esp_tls_stack_err,
                    (int)err->esp_transport_sock_errno,
                    (int)err->connect_return_code);
            }
            else
            {
                _logger.error("MQTT", "MQTT_EVENT_ERROR without error_handle");
            }
            break;
        case MQTT_EVENT_PUBLISHED:
            _lastPublishedId.store(event->msg_id);
            break;
        case MQTT_EVENT_DATA:
        {
            if (_onMsg)
            {
                iotsmartsys::core::TransportMessageView mv{};
                mv.topic = event->topic;
                mv.payload = event->data;
                mv.payloadLen = (std::size_t)event->data_len;
                mv.retain = event->retain;
                mv.mqttDelivery = true;
                mv.origin = getName();
                _onMsg(_onMsgUser, mv);
            }
            break;
        }
        default:
            break;
        }
        return ESP_OK;
    }

} // namespace iotsmartsys::platform::esp32
#endif
