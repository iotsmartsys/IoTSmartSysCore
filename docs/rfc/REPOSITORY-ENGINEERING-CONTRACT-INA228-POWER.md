# Adendo ao Repository Engineering Contract — Potência INA228

**Classe da fonte:** Normativa

**Estado:** Aprovado [`Approved`]

**Versão:** 0.1

**Repositório:** `iotsmartsys/IoTSmartSysCore`

**Escopo:** `INA228-POWER`, delta de `IOTSSC-INA228-SENSORS@0.2`

**Responsável técnico:** Marcelo Miranda, Arquiteto do IoTSmartSysCore

**Aprovação:** Versão 0.1 aprovada em 09/12/2026 (America/Bahia).

**Decisão humana:** `INA228-PWR-ENG-DEC-001`, Marcelo Miranda, Arquiteto,
aprovou nesta sessão o adendo do commit `f3e8b40` para `INA228-POWER`,
incluindo precedentes e itens não aplicáveis.

**Baseline técnica:** `0b6320f3f34364fec652976e98dda30555354474`

## 1. Composição e alcance

Aplicar o [contrato INA228 0.1](REPOSITORY-ENGINEERING-CONTRACT-INA228.md)
ao delta de potência com as extensões abaixo. As regras do contrato base
sobre convenções, dependências, falhas, plataformas, evolução e informações
sensíveis continuam aplicáveis. Em caso de diferença de alcance, este adendo
rege o delta de potência, e a
[especificação INA228 0.2](../specs/INA228-SENSORS.md) rege o comportamento.

## 2. Extensões ao contrato base

| Seções do contrato base | Regra para o delta de potência |
|---|---|
| §§1–3, arquitetura e organização | Manter a organização refatorada em `src/Platform/Arduino/Sensors/INA228/`. Expor `INA228PowerSensor` pelo aggregate público em `src/SmartSysApp.h` sob a guarda de sensores existente. O dispositivo continua responsável pelo I²C e pelas conversões. |
| §6, implementação | Usar o `IPowerSensor` e o overload existente `addPowerEnergyCapability(config, IPowerSensor&)`. Concentrar a qualificação e o cálculo de potência no adapter Arduino. Preservar as interfaces do Core, o registro e o lifecycle existentes. |
| §7, dados | Aplicar o ownership emprestado e os snapshots em memória também ao adapter de potência. Persistência, migração, banco e mudanças de serialização são não aplicáveis. A capability usa seu contrato vigente de integração de energia. |
| §10, verificação | Aplicar os critérios e permissões da versão 0.2. Compilar `esp32_dev` e `example_ina228_voltage_current_mcb_r1`. O exemplo mantém os dois registros de tensão e corrente. A versão 0.2 não exige novos artefatos automatizados de teste. |
| §11, precedentes | Adotar `src/Platform/Arduino/Sensors/INA3221/INA3221PowerSensor.cpp` para a integração `IPowerSensor` e a qualificação da potência calculada. Usar `INA228Device.cpp` e `INA228CurrentSensor.cpp` do diretório INA228 para semântica de aquisição com status e escala do shunt. Usar `SmartSysApp::addPowerEnergyCapability(config, IPowerSensor&)` para registro. Canal, limites e semântica de falhas seguem INA228 0.2. |

## 3. Aprovação e habilitação

Vincular a avaliação do escopo a esta revisão aprovada. Registrar a decisão
de habilitação do Arquiteto no estado operacional.
