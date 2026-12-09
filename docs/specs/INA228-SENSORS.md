# Especificação — Sensores de tensão e corrente INA228

**ID:** `IOTSSC-INA228-SENSORS`

**Classe da fonte:** Normativa

**Versão:** 0.1

**Estado normativo:** Rascunho [`Draft`]

**Estado da implementação:** Implementada [`Implemented`]

**Revisão de implementabilidade:** Pronta [`Ready`], conforme [relatório 0.1](../reports/2026-12-09T001800Z-0.1-f8482e44-64cc-4868-9084-07621fa69b30-implementability-analysis.md)

**Registro da implementação:** [relatório da versão 0.1](../reports/2026-12-09T003642Z-0.1-71e4ed89-269f-4426-9902-eded29567580-implementation-report.md)

**Relação normativa:** Nova [`New`]

**Branch:** `spec/ina228-sensors`

## 1. Objetivo e autoridades

Adicionar medição de tensão de barramento e corrente contínua bidirecional
com o INA228 de um canal no runtime Arduino sobre ESP32. A aplicação pode
registrar tensão, corrente ou ambas para o mesmo dispositivo físico.

A extensão usa os contratos de
[tensão](VOLTAGE-SENSING-CAPABILITY.md),
[corrente](CURRENT-SENSING-CAPABILITY.md),
[API pública](PUBLIC-API-COMPATIBILITY.md),
[lifecycle](CORE-RUNTIME-LIFECYCLE.md) e
[capacidade](RUNTIME-CAPABILITY-CAPACITY.md) vigentes. O
[INA3221](INA3221-SENSORS.md) é o precedente de ownership e registro.
A extensão preserva seu comportamento e as APIs, estados, formatos MQTT,
cadências de avaliação e regras de mudança das capabilities existentes.
O exemplo segue a especificação de [exemplos executáveis](EXECUTABLE-HARDWARE-EXAMPLES.md).

O recorte abrange dispositivo, adapters, configuração pública, dependência
PlatformIO e exemplo combinado. Potência e energia nativas, carga acumulada,
temperatura, alertas, descoberta, reconexão automática, arbitragem geral de
I²C e suporte nativo a ESP-IDF ficam fora do escopo.

## 2. Requisitos

### Dispositivo, API e execução

- **INA228-001:** `INA228Device` representa um dispositivo por par barramento e
  endereço e recebe `TwoWire&` emprestado. A aplicação mantém o dispositivo e
  os adapters vivos durante todo o uso pelas capabilities. Destruir o
  dispositivo preserva o barramento da aplicação.
- **INA228-002:** `INA228VoltageSensor` implementa `IVoltageSensor` e
  `INA228CurrentSensor` implementa `ICurrentSensor`. Os tipos ficam acessíveis
  pelo aggregate público de `SmartSysApp`. O registro usa os overloads
  existentes para sensores externos antes de `setup()`. Cada registro usa
  uma capability e segue o limite vigente do perfil de build. O INA228 tem
  um canal fixo e sua API dispensa seletor de canal.
- **INA228-003:** `setup()` do dispositivo é idempotente. Quando os adapters
  compartilham um dispositivo, a inicialização e a configuração global
  ocorrem uma vez, independentemente da ordem. O dispositivo fica
  indisponível se a inicialização ou configuração falhar. A falha deve ser
  observável em diagnóstico pelo logger do projeto.
- **INA228-004:** endereço padrão `0x40`, com endereços de sete bits de
  `0x40` a `0x4F` conforme a montagem e o barramento. A conversão é contínua
  para barramento e shunt. Defaults globais: média de 16 amostras, tempo de
  conversão de 1052 µs para cada grandeza e faixa de shunt de ±163,84 mV.
  Média e tempos são configuráveis entre os valores suportados pelo INA228.
  A faixa de ±40,96 mV também é selecionável. Configuração inválida é
  diagnosticada e impede a medição afetada.
- **INA228-005:** cada adapter começa com snapshot `NOT_READY` sem valor e
  timestamp zero. A primeira leitura publicável requer conversão concluída.
  O `handle()` faz no máximo uma tentativa de aquisição própria por
  oportunidade, respeita intervalo positivo com default de 500 ms e tolera
  rollover do relógio. O ciclo dispensa espera ativa ou `delay()`. Consultar
  o snapshot dispensa I²C. Falha de aquisição detectada ou resultado não
  finito limpa o valor, registra diagnóstico e mantém o timestamp anterior.
  Uma aquisição concluída com valor finito atualiza o timestamp, mesmo
  quando a qualificação da faixa resulta em estado sem valor.

### Medição

- **INA228-006:** a tensão vem da medição de barramento do chip, em volts.
  O mínimo é finito, não negativo e tem default de 0 V. O máximo é explícito,
  finito, superior ao mínimo e de até 85 V, sujeito aos limites da montagem.
  Abaixo do mínimo, o estado é `BELOW_MINIMUM` com o sentinel vigente
  `-1000.0f`. Entre o mínimo inclusivo e o máximo exclusivo, o resultado é
  `VALID` com o valor medido. A partir do máximo, o estado é
  `ADC_SATURATION` sem valor.
- **INA228-007:** o adapter de corrente calcula amperes dividindo a tensão
  diferencial do shunt em volts pela resistência em ohms e aplicando
  polaridade `+1` (default) ou `-1`. A resistência e a corrente absoluta
  máxima são explícitas, finitas e positivas. O máximo configurado deve
  caber na faixa de conversão selecionada para o shunt e respeitar os
  limites da montagem. Deadband e mínimo reportável têm default de zero e
  satisfazem `0 <= deadband <= mínimo reportável <= máximo`.
- **INA228-008:** abaixo do deadband, a corrente é `0 A` em `ESTIMATED`.
  Do deadband até o mínimo reportável exclusivo, o valor mantém o sinal
  em `ESTIMATED`. Do mínimo até o máximo inclusivo, o valor mantém o
  sinal em `VALID`. Excesso da faixa configurada ou saturação detectada
  do shunt produz `OVERCURRENT_OR_SATURATION` sem valor. A alimentação
  fica `NOT_MONITORED`. Calibração ADC de zero não se aplica: a consulta
  retorna ausência e a solicitação gera diagnóstico sem alterar a medição.

### Dependência e exemplo

- **INA228-009:** o manifesto público e o environment do exemplo devem
  resolver `adafruit/Adafruit INA228 Library@^3.0.0` pelo PlatformIO. Os
  tipos do driver permanecem na integração Arduino. A dependência não muda
  os filtros que excluem sensores dos targets mínimos.
- **INA228-010:** o catálogo deve incluir `ina228_voltage_current` e o
  environment `example_ina228_voltage_current_mcb_r1`. O exemplo usa
  `Wire`, `ESP32_SDA` e `ESP32_SCL` na MCB R1, endereço `0x40`,
  um dispositivo e duas capabilities. O módulo de referência é o 5832
  STEMMA QT/Qwiic adquirido via AliExpress, com shunt de `0,015 Ω` e
  faixa ADC de ±40,96 mV. A montagem é no lado positivo. O exemplo publica
  os valores e estados pelos contratos vigentes e diagnostica falha de
  registro antes de usar as referências devolvidas.
- **INA228-011:** o README do exemplo documenta pinagem, ligação de VBUS,
  orientação do shunt, alimentação lógica, configuração, comandos e
  sequência de bancada. A fonte CC do ensaio inicial fica limitada a
  5 V e 0,5 A. O README distingue qualificação de software, escala ADC
  e limites elétricos e térmicos do módulo adquirido e da montagem.

## 3. Critérios de aceite

| Critério | Requisitos | Resultado observável e meio |
|---|---|---|
| AC-01 — Dispositivo e registro | INA228-001 a INA228-004 | Inspeção e execução instrumentada demonstram uso individual e combinado, uma inicialização em ambas as ordens de setup e indisponibilidade diagnosticada após configuração inválida ou falha de setup. |
| AC-02 — Aquisição cooperativa | INA228-005 | Execução instrumentada distingue inicialização, primeira conversão, tentativa cadenciada, falha detectada e recuperação da leitura em tentativa posterior ao erro de aquisição. A consulta ao snapshot não acessa I²C e o rollover não paralisa as tentativas. |
| AC-03 — Tensão | INA228-006 | Execução instrumentada distingue leituras abaixo, dentro e no limite superior da faixa. Zero é válido com mínimo zero. |
| AC-04 — Corrente | INA228-007 e INA228-008 | Execução instrumentada distingue ambas as polaridades, os limiares de deadband e estimativa e os estados válido e de excesso ou saturação. Solicitar calibração deixa snapshot e timestamp intactos. |
| AC-05 — Construção e exemplo | INA228-009 a INA228-011 | Inspeção e builds de `esp32_dev` e `example_ina228_voltage_current_mcb_r1` confirmam resolução da dependência, API pública e exemplo selecionável com dois registros e README coerente. |
| AC-06 — Bancada | INA228-010 e INA228-011 | Em ensaio autorizado, comparar tensão e corrente aos instrumentos independentes dentro da faixa inicial, verificar os dois sentidos da corrente e registrar configuração, valores e desvios observados. |

Nenhum artefato automatizado de teste integra esta versão. A execução
instrumentada e operações em hardware exigem ordem própria. Evidência
ausente permanece `Not Executed`. O build canônico integra a futura ordem
de implementação.

## 4. Fontes, decisões e pendências

- [Texas Instruments, INA228, SLYS021A](https://www.ti.com/lit/ds/symlink/ina228.pdf).
  Com 15 mΩ, as duas escalas nominais do shunt correspondem a cerca de
  ±2,73 A e ±10,92 A. A documentação do chip e a resistência informada
  não qualificam a corrente contínua da placa adquirida.
- [Adafruit 5832](https://www.adafruit.com/product/5832) é a referência
  comercial de pinagem e do shunt. O exemplar adquirido deve ser confrontado
  com sua documentação antes do ensaio.
- [Biblioteca publicada no PlatformIO](https://registry.platformio.org/libraries/adafruit/Adafruit%20INA228%20Library).
  A análise de implementabilidade deve confrontar conversão inicial,
  configuração verificada e semântica de erros e saturação com a biblioteca.
- O Arquiteto confirmou o exemplo MCB R1, o módulo de referência e o perfil
  inicial de bancada, e autorizou registrar esta versão.
- O [contrato de engenharia INA228 0.1](../rfc/REPOSITORY-ENGINEERING-CONTRACT-INA228.md)
  foi aprovado em `INA228-ENG-DEC-001`. O
  [Repository Readiness](../rfc/REPOSITORY-READINESS.md) registra o recorte
  `Ready` e a habilitação em `INA228-ENG-DEC-002`.
