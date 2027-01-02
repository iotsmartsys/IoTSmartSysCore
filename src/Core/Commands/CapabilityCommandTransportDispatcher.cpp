#include "CapabilityCommandTransportDispatcher.h"
#include "Contracts/Commands/CommandTypes.h"
#include "Contracts/Commands/SystemCommands.h"

namespace iotsmartsys::core
{

    CapabilityCommandTransportDispatcher::CapabilityCommandTransportDispatcher(CommandProcessorFactory &factory,
                                                                               ICommandParser &commandParser,
                                                                               ILogger &logger)
        : _commandParser(commandParser), _logger(logger), _commandProcessorFactory(factory)
    {
    }

    CapabilityCommandTransportDispatcher::~CapabilityCommandTransportDispatcher()
    {
    }

    bool CapabilityCommandTransportDispatcher::dispatchMessage(const TransportMessageView &msg)
    {

        iotsmartsys::core::DeviceCommand *cmd = _commandParser.parseCommand(msg.payload, msg.payloadLen);
        if (!cmd)
        {
            _logger.error("CMD", "Failed to parse MQTT payload.");
            return false;
        }

        iotsmartsys::core::DeviceCommand command = *cmd;
        delete cmd;

        auto cmdType = command.getCommandType();
        const auto systemCmd = command.getSystemCommand();

        if (systemCmd == SystemCommands::START_PROVISIONING)
        {
            if (!msg.mqttDelivery)
            {
                _logger.warn("Provisioning", "START_PROVISIONING rejected: origin is not MQTT.");
                return true;
            }
            if (msg.retain)
            {
                _logger.warn("Provisioning", "START_PROVISIONING rejected: retained MQTT delivery.");
                return true;
            }
        }

        if ((cmdType == CommandTypes::UNKNOWN || cmdType == CommandTypes::CAPABILITY) &&
            systemCmd != SystemCommands::UNKNOWN)
        {
            // Be resilient to malformed "type" when value is a known system command.
            command.type = CommandTypeStrings::SYSTEM_STR;
            cmdType = CommandTypes::SYSTEM;
            _logger.warn("CMD", "Promoted command to SYSTEM (value='%s').", command.value.c_str());
        }

        _logger.info("CMD", "Dispatching command type='%s'.", CommandTypeUtils::toString(cmdType));

        ICommandProcessor *processor = _commandProcessorFactory.createProcessor(cmdType);
        if (processor)
        {
            return processor->process(command);
        }
        else
        {
            _logger.error("CMD", "No processor for command type='%s'.", CommandTypeUtils::toString(cmdType));
            return false;
        }
    }

} // namespace iotsmartsys::core
