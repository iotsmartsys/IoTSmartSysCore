#pragma once
#include <atomic>
#include <vector>
#include <functional>
#include "DeviceConfig.h"
#include "IProvisioningChannel.h"
#include "Contracts/Logging/ILogger.h"

namespace iotsmartsys::core::provisioning
{

    /// @brief Orquestra o processo de provisionamento usando um ou mais canais.
    class ProvisioningManager
    {
    public:
        using ProvisioningCompletedCallback = std::function<bool(const DeviceConfig &)>;
        using ChannelStatusCallback = std::function<void(const IProvisioningChannel &, ProvisioningStatus, const char *message)>;

        /// @brief Registra um canal de provisionamento disponível.
        void registerChannel(IProvisioningChannel &channel);

        /// @brief Inicia o processo de provisionamento.
        void begin(ILogger &logger, uint32_t timeoutMs);

        /// @brief Executa o ciclo de processamento de todos os canais ativos.
        void handle();

        /// @brief Interrompe todos os canais de provisionamento.
        void stop();

        /// @brief Indica se o dispositivo já foi provisionado nesta sessão.
        bool isProvisioned() const { return _state.load() == State::Completed; }

        /// @brief Define callback a ser chamado quando o provisionamento for concluído com sucesso.
        void onProvisioningCompleted(ProvisioningCompletedCallback cb) { _completedCb = cb; }

        /// @brief Define callback para notificação de mudanças de status dos canais.
        void onChannelStatus(ChannelStatusCallback cb) { _statusCb = cb; }

        /// @brief Agenda um restart do dispositivo após um delay (ms).
        void scheduleRestart(uint32_t delayMs);

    private:
        std::vector<IProvisioningChannel *> _channels;
        enum class State { Waiting, Saving, Completed, Expired };
        std::atomic<State> _state{State::Waiting};
        uint32_t _startedAtMs = 0;
        uint32_t _timeoutMs = 0;
        bool _restartPending = false;
        uint32_t _restartAtMs = 0;
        ProvisioningCompletedCallback _completedCb = nullptr;
        ChannelStatusCallback _statusCb = nullptr;
        ILogger *_logger = nullptr;

        bool handleNewConfig(const DeviceConfig &cfg);
        bool deadlineReached() const;
        void handleChannelStatusInternal(IProvisioningChannel *channel, ProvisioningStatus status, const char *message);
        void startHighestPriorityChannels();
        void stopAllChannels();
    };

} // namespace iotsmartsys::core::provisioning
