# Histórico de mudanças EKOM — IoTSmartSysCore

Este arquivo registra transações iniciadas sob EKOM 4.6. O histórico anterior
permanece preservado em `docs/rfc/EKM-CHANGELOG.md`.

## EKOM-CHG-0031 — Eliminação de Basic e do autorregistro HTTP

**Estado:** Em andamento [`In Progress`]

O Arquiteto aprovou a [especificação 0.2](../specs/BASIC-AUTH-AND-DEVICE-REGISTRATION.md) para
publicação documental. A [análise de impacto](../reports/BASIC-AUTH-AND-DEVICE-REGISTRATION/2026-12-28T023354Z-0.2-impacto.md)
registra as dependências e a [análise formal](../reports/BASIC-AUTH-AND-DEVICE-REGISTRATION/2026-12-28T023354Z-0.2-0959eef5-eecd-41d8-8e7b-09f80fe3b4dc-implementability-analysis.md)
classifica o recorte como `Ready`. A aceitação do GET com API Key sem
Authorization permanece pendente de evidência na rota efetiva. A implementação
foi autorizada pelo Arquiteto sobre `fbf4481`. O [relatório de
implementação](../reports/BASIC-AUTH-AND-DEVICE-REGISTRATION/2026-12-28T024100Z-0.2-8af63ebb-7085-4967-ab55-9ea29e0b09d7-implementation-report.md)
registra builds, redução de tamanho e verificações automatizadas.
A [revisão independente](../reports/BASIC-AUTH-AND-DEVICE-REGISTRATION/2026-12-28T024057Z-0.2-43d5b7df-7f87-4ca5-96eb-00550a4fb82f-review-report.md)
registra a correção do achado BA-03 e o parecer sobre o delta. A transação
segue aberta para homologação pelo Arquiteto.

## EKOM-CHG-0030 — Capacidade de armazenamento das credenciais MQTT

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-MQTT-CREDENTIAL-STORAGE-CAPACITY@0.1`

O Arquiteto aprovou a [especificação](../specs/MQTT-CREDENTIAL-STORAGE-CAPACITY.md),
aceitou a limitação de rollback após a primeira gravação v8 e autorizou
a implementação. O provider preserva a leitura v3 a v7 e migra os
settings em gravações completas e somente Wi-Fi. O [relatório de
implementação](../reports/MQTT-CREDENTIAL-STORAGE-CAPACITY/2026-12-27T211829Z-0.1-22a4f02a-522d-43c7-818c-1cf3ce2dd481-implementation-report.md) registra builds, limites das verificações
e os critérios de homologação física e integração a cargo do Arquiteto.
A [revisão independente](../reports/MQTT-CREDENTIAL-STORAGE-CAPACITY/2026-12-27T211943Z-0.1-76bfe648-b461-4f7e-9029-60dc44700342-review-report.md) não identificou defeito material no recorte verificado.

O Arquiteto homologou o commit `a9249cc` em ESP32-S3 e ESP32-WROOM,
aceitou as limitações dos builds C3 e C6 e dispensou as verificações
remanescentes de AC-04 e AC-05. A [decisão de encerramento e as
evidências físicas](../reports/MQTT-CREDENTIAL-STORAGE-CAPACITY/2026-12-27T214215Z-0.1-finalization-report.md)
registram o alcance verificado. DT-16 a DT-21 permanecem fora do recorte.
A publicação de 1.0.64 permanece pendente pelos impedimentos registrados
no relatório de encerramento.

## EKOM-CHG-0029 — Autoria do adapter de potência INA228

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-INA228-SENSORS@0.2`

**Estado da implementação:** Implementada [`Implemented`] para o delta 0.2

O Arquiteto confirmou o registro da versão 0.2 e o cálculo de potência
`abs(V × I)`. A [especificação](../specs/INA228-SENSORS.md) acrescenta
o adapter `IPowerSensor` para o INA228 de um canal, com o registro e a
integração de energia da capability existente. A refatoração da baseline
`0b6320f` é preservada. A análise funcional e a avaliação de cobertura
do novo recorte permanecem pendentes.

A [análise funcional 0.2](../reports/2026-12-09T172606Z-0.2-480107d8-2ca4-4c17-9135-df1e746125b2-implementability-analysis.md)
classificou a versão como `Ready`. A
[avaliação de Repository Readiness](../reports/repository-readiness/2026-12-09T172606Z-0.2-057820fb-c70b-4a77-8ee9-6ffd6767540f-repository-readiness.md)
registrou `Not Ready` para o delta de potência, que aguarda aprovação
do [adendo ao contrato](REPOSITORY-ENGINEERING-CONTRACT-INA228-POWER.md).

O Arquiteto aprovou o adendo 0.1, seus precedentes e itens não aplicáveis
em `INA228-PWR-ENG-DEC-001`. A
[avaliação do adendo aprovado](../reports/repository-readiness/2026-12-09T172805Z-0.2-52f9812b-0f67-4f11-b316-8da1e347e88c-repository-readiness.md)
classificou `INA228-POWER` como `Ready`. O Arquiteto habilitou o recorte em
`INA228-PWR-ENG-DEC-002` e ordenou implementar a versão 0.2.

A [implementação 0.2](../reports/2026-12-09T173339Z-0.2-63895a67-e4fa-4a18-9f99-dc822dae0182-implementation-report.md)
completou o adapter de potência na estrutura refatorada, com os dois
builds canônicos aprovados. A entrega segue para Revisão. Execução
instrumentada e bancada permanecem `Not Executed`.

A [revisão de integração](../reports/2026-12-09T191019Z-0.2-bbdc324b-cf22-427f-8c20-c1f33912dc72-review-report.md) apontou defeitos no factory
e em consumidores da refatoração. O Arquiteto autorizou as correções
e ordenou encerrar e promover a branch à `main`. Os builds e a inspeção
estão no [relatório de correção](../reports/2026-12-09T191729Z-0.2-303b2e0c-982a-4005-8b41-adf709530427-implementation-correction-report.md). O
[encerramento](../reports/2026-12-09T191729Z-0.2-95c1ec6f-1bde-4ad4-9d28-f0dde2a05206-finalization-report.md) registra a decisão e as evidências
disponíveis. Bancada e execução instrumentada permanecem `Not Executed`.

## EKOM-CHG-0028 — Autoria do suporte INA228

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-INA228-SENSORS@0.1`

**Estado da implementação:** Implementada [`Implemented`]

O Arquiteto autorizou registrar [INA228-SENSORS.md](../specs/INA228-SENSORS.md)
em `Draft`, com adapters de tensão e corrente para o INA228 de um canal.
O exemplo combinado usa a MCB R1 e o módulo 5832 com shunt de 15 mΩ.
A [análise de implementabilidade 0.1](../reports/2026-12-09T001800Z-0.1-f8482e44-64cc-4868-9084-07621fa69b30-implementability-analysis.md) classificou a versão como `Ready`. A
[avaliação de Repository Readiness](../reports/repository-readiness/2026-12-09T001800Z-0.1-658d00f0-7c9c-4d15-b344-dbea233d1ba5-repository-readiness.md) classificou o recorte como `Not Ready` por falta de contrato de
engenharia aprovado aplicável e de habilitação.

A [proposta de contrato de engenharia 0.1](REPOSITORY-ENGINEERING-CONTRACT-INA228.md)
e sua [avaliação](../reports/repository-readiness/2026-12-09T002743Z-0.1-ca759b2d-0d75-42e5-b994-ea9a752010e4-repository-readiness.md)
documentam a cobertura necessária ao recorte. A proposta aguarda aprovação
do Arquiteto.

Em `INA228-ENG-DEC-001`, o Arquiteto aprovou o contrato 0.1,
seus precedentes e itens não aplicáveis. A
[nova avaliação](../reports/repository-readiness/2026-12-09T002941Z-0.1-307caa09-0ec4-423a-b641-6d3a78728dee-repository-readiness.md)
classificou `INA228-SENSORS` como `Ready` para o contrato aprovado.
O Arquiteto habilitou o recorte em `INA228-ENG-DEC-002` e ordenou a
implementação de `IOTSSC-INA228-SENSORS@0.1`.

A [implementação 0.1](../reports/2026-12-09T003642Z-0.1-71e4ed89-269f-4426-9902-eded29567580-implementation-report.md) entrega
os adapters INA228, as dependências e o exemplo MCB R1. Os builds de
`esp32_dev` e `example_ina228_voltage_current_mcb_r1` passaram.
A entrega segue para Revisão. Execução instrumentada e bancada
permanecem `Not Executed`.

O recorte 0.1 integra o encerramento da versão 0.2 em `EKOM-CHG-0029`.

## EKOM-CHG-0027 — Qualificação de engenharia do recorte AVANT

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-AVANT-LS963231305-IR-COMMAND@0.1`

**Estado da implementação:** Validada [`Validated`]

O Arquiteto ordenou preparar contrato e avaliar o recorte necessário à
implementação AVANT. O
[contrato de engenharia 0.1](REPOSITORY-ENGINEERING-CONTRACT.md) delimita
interpreter, constantes, enum, interfaces preservadas, documentação e build
`esp32_dev`; cobre as onze áreas mínimas sem qualificar todo o repositório.

Marcelo Miranda, Arquiteto, aprovou integralmente a versão 0.1, seus precedentes
e itens não aplicáveis em `AVIR-ENG-DEC-001`. A
[avaliação separada](../reports/repository-readiness/2026-10-21T025824Z-0.1-1828a725-6b44-4573-8353-3df2fc27cf2f-repository-readiness.md)
resultou em `Ready` para `AVIR-INTERPRETER`, sem bloqueador técnico.
Em `AVIR-ENG-DEC-002`, o mesmo Arquiteto confirmou a habilitação somente desse
alcance. O estado vigente está em
[REPOSITORY-READINESS.md](REPOSITORY-READINESS.md).

A condição de qualificação pendente em `EKOM-CHG-0026` foi suprida, não
dispensada. Proposta e avaliação foram conduzidas pelo mesmo agente, sem
independência; aprovação e habilitação foram decisões humanas distintas.
Não houve implementação, build, testes ou hardware. A exposição preexistente
em outro environment permanece fora do alcance, sem declaração de correção,
conformidade ou aceitação de débito.

Integridade textual e guarda estrutural dos cinco documentos da entrega
aprovadas, com código de saída 0. O hash do contrato aprovado coincide com o
registrado na avaliação. Código, configuração, testes e especificação
funcional permanecem sem delta.

## EKOM-CHG-0026 — Autoria do interpreter AVANT-LS963231305

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-AVANT-LS963231305-IR-COMMAND@0.1`

**Estado da implementação:** Validada [`Validated`]

O Arquiteto ordenou registrar o rascunho consolidado em
[AVANT-LS963231305-IR-COMMAND.md](../specs/AVANT-LS963231305-IR-COMMAND.md).
A versão contrata oito retornos textuais, reconhecimento somente por código,
retorno `"unknown"`, constantes públicas e extensão aditiva do enum.
Preserva aplicação, sensor, processor e modelos anteriores; não inclui
temporizadores, atuação em dispositivos ou artefatos de teste.

Especificação em `Draft`, análise de implementabilidade `Pending Review`.
Esta entrega é somente de autoria; não produz relatório `Ready` nem autoriza
implementação. A condição de qualificação dos perfis centrais permanece
explicitada na especificação, sem migração de governança ou dispensa inferida.
Nenhum débito técnico novo foi aceito.

Validação documental: integridade textual e guarda estrutural dos três
documentos da entrega aprovadas, com código de saída 0. Não foram executados
build, testes ou operações em hardware.

### Análise da versão 0.1

Por ordem do Arquiteto, a análise formal confrontou os nove requisitos e
cinco critérios, sem bloqueador funcional, e classificou a versão como
**Pronta [`Ready`]**. Relatório separado:
[análise AVANT 0.1](../reports/2026-10-21T024132Z-0.1-b8cf1b81-897a-41ec-b295-249231fcb0b3-implementability-analysis.md).
Autoria e Análise foram conduzidas pelo mesmo agente, sem alegação de
independência.

A qualificação do repositório permanece pendente e distinta da prontidão
funcional. Não houve implementação, build, teste ou operação em hardware.
A especificação foi preservada; seus campos pendentes registram a autoria
anterior, e o resultado técnico desta execução está no relatório.

Integridade textual e guarda estrutural dos três documentos desta análise
aprovadas, com código de saída 0; relatório abaixo do limite de 800 palavras.

### Implementação da versão 0.1

Por ordem explícita de 21/10/2026, após conferir análise e qualificação,
foi entregue `AvantLS963231305ControlInterpreter`, suas oito constantes,
o membro aditivo `AVANT_LS963231305` e o
[guia de consumo](../IR-COMMAND-INTERPRETERS.md). Aplicação, modelos anteriores,
sensor, processor e configuração permanecem preservados.

Build `pio run -e esp32_dev`: `SUCCESS`, saída 0, com compilação explícita do
novo componente. Os cinco critérios foram confrontados pelos meios contratados;
integridade textual e guarda documental aprovadas. Testes e hardware não
executados. Implementação `Implemented`, encaminhada para Revisão, sem
declaração de conclusão ou integração.
[Relatório](../reports/2026-10-21T130151Z-0.1-avantimpl01-implementation-report.md).

### Validação e encerramento pelo Arquiteto

Em 21/10/2026, Marcelo Miranda declarou a implementação validada em hardware
e ordenou promover a branch corrente à `main` e encerrar a especificação.
Essa decisão estabelece `Active` / `Validated` / `Done` para a versão 0.1
e fecha as transações `EKOM-CHG-0026` e `EKOM-CHG-0027`.

A integração autorizada inclui o ajuste IR já versionado pelo Arquiteto:
dependência `IRremoteESP8266` no perfil base e habilitação do sensor no
environment `glp_meter_esp32c3`. Esse ajuste é distinto da implementação
original do interpreter e não amplia retrospectivamente a qualificação AVANT
para todos os environments. Não houve mudança nos oito mapeamentos.

Validação física é declaração humana; não foi executada pelo agente. Não há
novo build, teste ou revisão independente nesta atuação documental. Os
relatórios anteriores são preservados, sem converter evidências então
pendentes em execuções passadas. Registro:
[encerramento AVANT 0.1](../reports/2026-10-21T151555Z-0.1-avantclose01-finalization-report.md).

## EKOM-CHG-0025 — Correção da aquisição NTC em milivolts

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-ESP32-ADC1-SUPPORT@0.2`

**Estado da implementação:** Implementada [`Implemented`]

O Arquiteto ordenou usar `analogReadMilliVolts()` após comparar 1,62 V no
GPIO1 e 26 °C no termômetro com os 17–19 °C publicados. A correção contrata
16 leituras calibradas, média fracionária e conversão para volts, preservando
o divisor, Beta, APIs e presets. Referência passa a selecionar só atenuação.
A borda em contagem máxima é explicitamente substituída pelas verificações
em tensão; a API não fornece raw do mesmo lote para diagnosticar clipping.

Análise da versão 0.2 `Ready`:
`docs/reports/2026-09-10T020103Z-0.2-adc1mv02-implementability-analysis.md`.
A mesma ordem autoriza a correção descrita; aplica-se o EKOM 4.7 local
confirmado anteriormente. Nenhum teste ou hardware está incluído na execução.
A limitação independente do builder H2 permanece registrada.

### Entrega da correção

Aquisição calibrada implementada; os quatro builds completos do clássico e
os componentes C3 em Arduino 2/3 terminaram com código 0. Nenhum hardware ou
teste foi executado. A especificação global permanece `In Progress` pela
limitação independente H2. Relatório:
`docs/reports/2026-09-10T020848Z-0.2-adc1mv02-implementation-report.md`.

## EKOM-CHG-0024 — Autoria e análise de suporte ADC1 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-ESP32-ADC1-SUPPORT@0.1`

**Estado da implementação:** Implementada [`Implemented`]

**Objetivo:** reconhecer ADC1 por modelo de ESP32 em NTC, corrente e tensão,
e restringir os dois presets de configuração NTC a um enum de GPIOs do target.

### Decisões do Arquiteto

- proposta e adicional confirmados, com ordem de registro e análise;
- enum somente nos presets `NTC_100K_B3950` e `MF52_103_B3950`;
- campos inteiros e APIs de criação dos sensores preservados, com validação
  em runtime; chamadas antigas dos presets exigem migração explícita;
- suporte ADC1 por target, sem transferência automática de parâmetros ou
  qualificação física do ESP32 clássico.

### Resultado e evidências

Especificação registrada em `Draft`; análise funcional **Pronta [`Ready`]**
persistida em
`docs/reports/2026-09-10T005744Z-0.1-1932659e-implementability-analysis.md`.
Autoria e Análise pelo mesmo agente, sem alegação de revisão independente.
Nenhum bloqueador funcional ou novo débito técnico foi registrado.

O relatório distingue a prontidão da tarefa da qualificação de repositório
descrita pelos perfis centrais 5.0, não localizada na baseline local 4.7.
Esta transação não realiza migração de governança nem autoriza implementação.
Código, testes, hardware e configuração funcional permanecem sem alteração.

Validação documental: `git diff --check` e guarda estrutural restrita aos
quatro arquivos da entrega terminaram com código 0. A guarda global terminou
com código 1 e 76 apontamentos em arquivos preexistentes sem delta nesta
atuação; o validador central executado anuncia EKOM 5.0. Esses arquivos não
foram corrigidos nem seus relatórios históricos alterados.

### Entrada da implementação

O Arquiteto ordenou a implementação da versão 0.1 e confirmou expressamente
o EKOM 4.7 local, dispensando a qualificação adicional do 5.0 nesta atuação.
Análise `Ready` da mesma versão conferida; implementação em andamento.

### Entrega da implementação

Código e documentação de ADC1 e enum NTC entregues. Builds completos
`esp32_dev`, NTC, corrente e tensão passaram; tensão exigiu repetição isolada
após falha de empacotamento. A matriz final de componentes terminou com código
1: oito ambientes passaram integralmente e o H2 construiu cinco componentes,
mas seu builder falhou por tipos de Wi-Fi ausentes, também na baseline.

A implementação permanece `In Progress`, sem remediação de conectividade fora
do recorte, sem novo débito aceito e sem declaração de validação em hardware.
Relatório separado:
`docs/reports/2026-09-10T011737Z-0.1-2a514e78-implementation-report.md`.
Guia de consumo e reprodução: `docs/ESP32-ADC1.md`.
Integridade textual e guarda dos documentos da entrega passaram; a guarda
global preserva os 76 apontamentos preexistentes. Revisão e disposição da
limitação H2 permanecem pendentes do Arquiteto.

### Encerramento e integração da versão 0.2

Por ordem explícita do Arquiteto, a especificação foi encerrada e integrada
sem conflitos à `main`. A versão 0.2 está `Active` / `Implemented` / `Done`.
As transações 0024 e 0025 ficam fechadas; os relatos anteriores de execução
permanecem históricos. A limitação do builder H2 e a ausência de ensaio físico
pelo agente permanecem registradas, sem alegação de remediação ou novo débito.
Relatório: `docs/reports/2026-09-10T021325Z-0.2-adc1close-finalization-report.md`.

## EKOM-CHG-0023 — Autoria da abstração de potência 0.4

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-POWER-ENERGY-CAPABILITY@0.4`

**Estado da implementação:** Validada [`Validated`]

**Objetivo:** desacoplar `PowerEnergyCapability` da origem da potência por meio
de `IPowerSensor`, preservar o consumo anterior por composite e acrescentar um
adapter INA3221 de potência calculada em software.

### Decisões do Arquiteto

- `PowerEnergyCapability` passa a consumir e conduzir um `IPowerSensor`;
- `CompositePowerSensor` recebe sensores de tensão e corrente sem conduzir seu
  lifecycle e preserva cálculo e classificação da versão 0.3;
- `INA3221PowerSensor` lê tensão e corrente do dispositivo compartilhado e
  calcula `abs(V × I)`, pois chip e biblioteca não fornecem leitura direta de
  potência;
- o overload público anterior permanece compatível e cria o composite de forma
  atômica;
- testes automatizados dos novos contratos integram o recorte, sem autorização
  implícita para executá-los.

### Autoridade e escopo

A versão 0.4 altera `IOTSSC-POWER-ENERGY-CAPABILITY@0.3` e emenda de forma
aditiva `IOTSSC-INA3221-SENSORS@0.2`. Preserva contratos de tensão e corrente,
payload, energia, exemplos, aplicação MCB01, capacidade configurável e runtime
cooperativo. Nenhuma migração de consumidor existente integra esta versão.

### Lacunas e débitos

Nenhuma lacuna normativa ou débito técnico foi aceito. Rollback conjunto na
arena, seam de teste do dispositivo e custo de memória devem ser confrontados
na Análise de Implementabilidade.

### Evidências materiais da autoria

- investigação dirigida da especificação 0.3, do contrato INA3221 0.2, mapa,
  API pública, builders, adapters e biblioteca Adafruit instalada;
- `git diff --check`: aprovado;
- guarda estrutural EKOM: não aprovada somente pelos documentos legados e pelo
  mapa experimental preexistentes já conhecidos; nenhum arquivo desta
  transação apareceu nos achados.

### Estado operacional

O rascunho conversacional foi reconciliado e o Arquiteto ordenou explicitamente
sua escrita.

### Análise de Implementabilidade 0.4

A análise formal confrontou 49 requisitos, 7 critérios, zero débitos e as
autoridades aplicáveis. O bloqueador histórico da versão 0.2 foi descartado e
as análises 0.3 sem bloqueadores foram reconciliadas. A versão 0.4 foi
classificada Pronta [`Ready`], sem bloqueador normativo, arquitetural, material
ou de evidência prévia. O relatório imutável é
`docs/reports/analysis/2026-09-04T183508Z-0.4-a4c71e92-implementability-analysis.md`.

A especificação permanece `Draft`, sua implementação permanece `Not Started`
e a entrega `Not Ready`. A classificação conclui o estágio técnico e torna a
versão elegível à ordem explícita do Arquiteto; não inicia implementação,
build, criação ou execução de testes nem operação de hardware.

### Implementação 0.4

Com análise `Ready` aplicável à versão corrente, o Arquiteto ordenou
explicitamente sua implementação integral. O estado passa mecanicamente para
Em andamento [`In Progress`] antes da primeira alteração de código. Criação dos
testes contratados e builds proporcionais integram a atuação; execução de casos,
upload, monitor e hardware permanecem não autorizados.

Foram entregues `IPowerSensor`, `PowerMeasurement`, `CompositePowerSensor`,
`INA3221PowerSensor`, os dois overloads públicos e o rollback conjunto do
builder. A suíte dedicada contém 13 casos rastreáveis a lifecycle, coerência,
composição, INA3221, integração, rollover, ownership e rollback. Os builds
`esp32_dev`, `example_power_energy_mcb_r1` e `ESP32_MCB01` terminaram com
`SUCCESS`; compilação e execução dos testes, upload, monitor e hardware ficaram
`Not Executed`. O relatório material é
`docs/reports/2026-09-04T185533Z-0.4-f0b4b13-implementation-report.md`.

A implementação passa mecanicamente a Implementada [`Implemented`]. A
transação permanece aberta e a entrega `Not Ready` para revisão técnica,
validação, aprovação, conclusão e integração pelo Arquiteto.

### Revisão 0.4

A revisão confrontou os 49 requisitos, 7 critérios, implementação e evidências
do recorte e não encontrou defeito material. A classificação é Aderente com
limitação de evidência [`Conformant with Evidence Limitation`], porque o
Arquiteto informou que testes e validação foram executados, mas não anexou logs
granulares à transação. O conflito de independência é explícito: o mesmo agente
participou da autoria assistida, análise e implementação. O relatório é
`docs/reports/2026-09-04T211027Z-0.4-6891187e-review-report.md`.

### Validação final e decisão do Arquiteto

O Arquiteto declarou testes e validação executados, considerou as evidências
suficientes, determinou o encerramento da especificação e ordenou a promoção da
branch para `main`. A versão passa a Vigente [`Active`], a implementação a
Validada [`Validated`] e a entrega a Pronta para integração
[`Ready for Integration`]. O registro consultivo é
`docs/reports/2026-09-04T211027Z-0.4-fe0b265d-final-validation-report.md`.

A transação foi concluída após a integração e sincronização efetivas com
`main`.

### Integração e encerramento

O recorte validado foi integrado à `main` a partir da branch
`spec/power-energy-capability` por fast-forward, sem conflito. A entrega passa
de Pronta para integração [`Ready for Integration`] para Concluída [`Done`]. A
especificação permanece Vigente [`Active`], sua implementação permanece
Validada [`Validated`] e a transação é encerrada por objetivo cumprido. Após a
integração, os builds `esp32_dev`, `example_power_energy_mcb_r1` e
`ESP32_MCB01` terminaram novamente com `SUCCESS` e código 0.

## EKOM-CHG-0022 — Especificação da capacidade configurável do runtime 0.2

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-RUNTIME-CAPABILITY-CAPACITY@0.2`

**Estado da implementação:** Validada [`Validated`]

**Objetivo:** substituir o limite universal de oito por capacidade estática
configurável, permitir doze capabilities no perfil `ESP32_MCB01`, preservar o
default oito, ampliar com migração o snapshot NVS binário e tornar reproduzível
a composição de nove capabilities da aplicação MCB01.

### Decisão do Arquiteto

- capacidade configurável em build, com default oito e máximo suportado doze;
- perfil `ESP32_MCB01` configurado com doze;
- correção completa dos limites auxiliares, arena e persistência;
- migração segura do formato NVS versão 2 em vez de perda dos estados válidos;
- adapter de tensão PV único e compartilhado com `pv-power-1`;
- registro da direção transversal em ADR.

### Estado operacional

A especificação 0.1 e a ADR-0001 foram registradas. A implementação permanece
Não iniciada [`Not Started`] e a entrega Não pronta [`Not Ready`], pendente da
Análise de Implementabilidade formal solicitada pelo Arquiteto.

### Análise de Implementabilidade

A análise formal confrontou 31 requisitos, 9 critérios, as autoridades
emendadas e a baseline técnica. A versão foi classificada Pronta [`Ready`], sem
bloqueador normativo, material, arquitetural ou de evidência prévia. O registro
imutável é
`docs/reports/analysis/2026-09-04T022539Z-0.1-40e5b583-implementability-analysis.md`.

A classificação conclui o estágio técnico da versão 0.1 e não inicia nem
autoriza implementação, validação física, integração ou conclusão.

### Correção normativa 0.2

Após esclarecimento da falha da guarda EKOM, o Arquiteto confirmou que a
validação deve exigir ausência de novos achados no recorte e registrar
separadamente a falha preexistente. A versão 0.1 e seu relatório permanecem
históricos; sua classificação `Ready` não se aplica à versão corrigida.

A versão 0.2 acrescenta `CAP-032` e corrige `CAP-AC-009`, removendo a exigência
insatisfazível de código zero global sem ocultar, reinterpretar ou autorizar a
correção de documentos fora do recorte. Capacidade, persistência, aplicação e
permissões permanecem inalteradas. A versão corrigida segue para nova Análise
de Implementabilidade.

### Análise de Implementabilidade 0.2

A nova análise reconciliou expressamente a classificação inadequada da versão
0.1, confrontou 32 requisitos, 9 critérios e zero débitos relacionados e
classificou a versão 0.2 como Pronta [`Ready`], sem bloqueadores. O relatório
imutável é
`docs/reports/analysis/2026-09-04T023149Z-0.2-6e89018b-implementability-analysis.md`.

A guarda global foi novamente executada e permaneceu não aprovada por achados
preexistentes fora do recorte; nenhum novo documento desta transação apareceu
na saída. Esse fato é preservado e não impede a implementabilidade sob o
contrato corrigido.

### Implementação 0.2

Por ordem explícita do Arquiteto e com análise `Ready` aplicável à versão
corrente, a implementação integral foi concluída:

- `IOTSMARTSYS_MAX_CAPABILITIES` centraliza slots, destrutores, capacidade de
  adapters, bookkeeping e arena, com default 8, faixa 1–12 e perfil MCB01 12;
- o registro é fechado no início de `SmartSysApp::setup()` e tentativas tardias
  são rejeitadas sem alterar o builder;
- o snapshot NVS v3 possui 12 posições fixas; blobs v2 válidos são validados e
  migrados em memória sem escrita síncrona, erase global ou acesso a settings;
- `ESP32_MCB01` seleciona a aplicação versionada com nove capabilities, adapter
  PV compartilhado e um único dispositivo INA3221;
- testes vinculados a `CAP-AC-001` a `CAP-AC-006` foram criados ou ajustados,
  mas não executados, conforme a fronteira de autorização.

### Evidências da implementação 0.2

- relatório:
  `docs/reports/2026-09-04T024811Z-0.2-045b1ceb-implementation-report.md`;
- `pio run -e ESP32_MCB01`: `SUCCESS`, código 0, RAM 72.612/327.680 bytes e
  flash 1.200.785/2.031.616 bytes;
- `pio run -e esp32_dev`: `SUCCESS`, código 0, RAM 82.476/327.680 bytes e flash
  1.855.769/2.031.616 bytes;
- inspeção do ELF MCB01 encontrou `pv-power-1`,
  `battery-discharging-current`, o diagnóstico de registro e o anúncio
  condicionado dos nove registros;
- `git diff --check`: aprovado;
- guarda EKOM global: código 1 somente pelos mesmos documentos legados e mapa
  experimental preexistentes já reproduzidos na análise; nenhum arquivo do
  recorte aparece nos achados.

A implementação segue para Revisão. Testes, upload, monitor serial, hardware,
MQTT, conclusão normativa e integração permanecem não executados ou não
declarados pelo Implementador.

### Correção de versionamento do `main.cpp`

Após o commit inicial, o Arquiteto apontou corretamente que `src/main.cpp` é
local e deve permanecer coberto pelo padrão `*main.cpp` do `.gitignore`. O
arquivo foi retirado do índice Git e seu conteúdo local MCB foi restaurado.

Para preservar o build reproduzível de `esp32_dev` sem versionar o arquivo
local, a entrada genérica foi movida para `src/DefaultRuntimeApp.cpp`, compilada
somente quando `IOTSMARTSYS_DEFAULT_RUNTIME_APP` está ativo; o environment
também exclui `main.cpp` explicitamente. Os builds `ESP32_MCB01` e `esp32_dev`
foram repetidos e permaneceram `SUCCESS`. O registro imutável da correção é
`docs/reports/2026-09-04T025902Z-0.2-c81a0d13-implementation-correction-report.md`.

### Correção das evidências de teste

Na Revisão, a compilação sem upload encontrou uma inicialização incompatível
com construtor `explicit` no teste novo de lifecycle e a inclusão indevida do
`src/main.cpp` local nos environments ESP32-S3. A correção tornou explícita a
construção dos nove doubles, excluiu o arquivo local dos targets de teste e
declarou nesses targets a dependência INA3221 já exigida pelas fontes.

As duas compilações de teste terminaram `PASSED`, código 0, sem upload e sem
executar casos. O registro imutável é
`docs/reports/2026-09-04T034503Z-0.2-950b41ea-implementation-correction-report.md`.

### Revisão e decisão final

A revisão confrontou 32 requisitos e 9 critérios e classificou o recorte como
Aderente com limitações de evidência [`Conformant with Evidence Limitations`].
Não restou defeito material conhecido após as correções. A atuação não é
apresentada como independente. O relatório é
`docs/reports/2026-09-04T035051Z-0.2-a8f1d608-review-report.md`.

O Arquiteto determinou o encerramento da versão e sua promoção para `main`,
considerando suficiente a evidência de inspeção, builds e compilação dos testes
e aceitando expressamente o risco residual dos casos e da validação física não
executados. A versão passa a `Active`/`Validated`/`Ready for Integration`. O
registro consultivo é
`docs/reports/2026-09-04T035051Z-0.2-4e05236d-final-validation-report.md`.

### Estado operacional

A transação foi concluída após a integração e sincronização efetivas com
`main`.

### Integração e encerramento

O recorte validado foi integrado à `main` a partir da branch
`spec/runtime-capability-capacity` por fast-forward, sem conflito. A entrega
passa de Pronta para integração [`Ready for Integration`] para Concluída
[`Done`]. A especificação permanece Vigente [`Active`], sua implementação
permanece Validada [`Validated`] e a transação é encerrada por objetivo
cumprido.

## EKOM-CHG-0021 — Revisão, validação e integração INA3221 0.2

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-INA3221-SENSORS@0.2`

**Objetivo:** registrar a revisão do quarto estágio, incorporar a validação em
hardware declarada pelo Arquiteto, encerrar a especificação e promover o recorte
validado para `main`.

### Revisão

- os 60 requisitos e os 9 critérios de aceite foram confrontados;
- o resultado foi classificado como Aderente [`Conformant`], sem defeito
  material de implementação ou de especificação identificado;
- a revisão não é apresentada como independente, pois o mesmo agente participou
  das etapas anteriores;
- o relatório é
  `docs/reports/2026-09-03T144552Z-0.2-88d15fcf-review-report.md`.

### Evidência e decisão do Arquiteto

O Arquiteto declarou ter executado as validações em hardware, validou o código,
considerou a evidência suficiente para encerrar a especificação e ordenou a
promoção do código para `main`. Registros brutos e valores de bancada não foram
fornecidos nesta atuação e não são inferidos.

Por essa decisão, a versão passa a `Active`, a implementação a `Validated` e a
entrega a `Ready for Integration`. O relatório consultivo é
`docs/reports/2026-09-03T144552Z-0.2-18759811-final-validation-report.md`.

### Evidências técnicas reconciliadas

- `pio run -e example_ina3221_voltage_current_mcb_r1`: `SUCCESS`, código 0,
  usando `Adafruit INA3221 Library 1.0.1`, RAM 68.908/327.680 bytes e flash
  1.182.157/2.031.616 bytes;
- inspeção do ELF: exatamente um `setup()` e um `loop()`, componentes INA3221 e
  overloads públicos presentes;
- `pio run -e esp32_dev`: `FAILED`, código 1, em referências preexistentes de
  `src/main.cpp` a símbolos MCB R1 e `TemperatureSensorModel::DS18B20`; esse
  arquivo não integra o delta INA3221;
- nenhuma alteração existe em `test/`, coerente com a exclusão normativa.

### Estado operacional

A validação e o encerramento foram determinados pelo Arquiteto. A transação
foi concluída após a integração e a sincronização efetivas com `main`.

### Integração e encerramento

O recorte validado foi integrado à `main` a partir da branch
`spec/ina3221-sensors` por fast-forward, sem conflito. A entrega passa de Pronta
para integração [`Ready for Integration`] para Concluída [`Done`]. A
especificação permanece Vigente [`Active`], sua implementação permanece
Validada [`Validated`] e a transação é encerrada por objetivo cumprido.

## EKOM-CHG-0020 — Implementação da correção INA3221 0.2

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-INA3221-SENSORS@0.2`

**Objetivo:** aplicar aos manifestos a dependência PlatformIO `^1.0.1` decidida
pelo Arquiteto e repetir os builds normativos.

### Entrada

- análise formal `Ready` registrada em
  `docs/reports/analysis/2026-09-03T021853Z-0.2-2f1e37a3-implementability-analysis.md`;
- ordem explícita do Arquiteto para ajustar a dependência para `^1.0.1`;
- branch de especificação e árvore inicialmente limpas;
- nenhum teste ou operação de hardware integra a autorização.

### Estado operacional

A correção foi concluída e a implementação da versão 0.2 está Implementada
[`Implemented`], seguindo para Revisão. A entrega permanece Não pronta
[`Not Ready`].

### Resultado material

- `library.json` e o environment do exemplo passam a declarar
  `adafruit/Adafruit INA3221 Library@^1.0.1`;
- o registro PlatformIO resolveu e instalou `Adafruit INA3221 Library 1.0.1`;
- nenhuma API, implementação dos adapters, exemplo, teste ou configuração
  elétrica foi alterada.

### Evidências

- `pio run -e example_ina3221_voltage_current_mcb_r1`: `SUCCESS`, código 0,
  RAM 68.908/327.680 bytes e flash 1.182.157/2.031.616 bytes;
- `pio run -e esp32_dev`: `SUCCESS`, código 0, RAM 26.504/327.680 bytes e
  flash 375.773/2.031.616 bytes;
- `git diff --check` e validação sintática de `library.json`: aprovados;
- testes, upload, monitor serial e validação em hardware: `Not Executed`.

### Relatório

`docs/reports/2026-09-03T022216Z-0.2-7b98f201-implementation-correction-report.md`.

## EKOM-CHG-0019 — Correção da dependência INA3221 0.2

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-INA3221-SENSORS@0.2`

**Objetivo:** corrigir a versão 0.1, que confundiu a tag Git upstream `1.0.3`
com uma versão publicada do pacote no registro PlatformIO.

### Decisão do Arquiteto

- usar `adafruit/Adafruit INA3221 Library@^1.0.1`, a versão mais recente
  publicada no registro empregado pelo projeto;
- não trocar de biblioteca nem adotar URL Git como origem da dependência.

### Alteração normativa

- versão da especificação promovida de 0.1 para 0.2;
- INA-044 e INA-AC-006 passam a exigir resolução de `^1.0.1`;
- fonte técnica passa a distinguir o pacote PlatformIO da tag upstream;
- requisitos funcionais, API, ownership, exemplo e limites elétricos permanecem
  inalterados.

### Resultado

A versão 0.2 permanece `Draft`/`In Progress`, retorna mecanicamente a
`Pending Review` e segue para nova análise de implementabilidade. A
implementação da versão 0.1 permanece como baseline parcial.

## EKOM-CHG-0018 — Implementação dos sensores INA3221 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-INA3221-SENSORS@0.1`

**Objetivo:** implementar e validar por build o dispositivo compartilhado, os
adapters de tensão e corrente, os overloads públicos e o exemplo executável
combinado contratados pela versão 0.1.

### Entrada

- análise formal `Ready` registrada em
  `docs/reports/analysis/2026-09-03T015101Z-0.1-79dd19a7-implementability-analysis.md`;
- ordem explícita do Arquiteto para implementar a versão corrente;
- branch de especificação e árvore inicialmente limpas;
- nenhum artefato automatizado de teste integra a versão.

### Estado operacional

A implementação está Em andamento [`In Progress`]. Testes, upload, monitor
serial e validação física não estão autorizados nesta atuação.

### Resultado material

- implementados dispositivo compartilhado, adapters INA3221 de tensão e
  corrente e overloads públicos sob ownership externo;
- criado o exemplo combinado, com MCB R1, `Wire`, GPIOs 21/22, endereço `0x40`,
  canal 0, shunt R100, catálogo, environment e documentação elétrica;
- preservados os modelos e APIs existentes; nenhum teste foi criado ou alterado.

### Evidências e limitação

- o build diagnóstico do exemplo com a tag Git oficial `1.0.3` foi aprovado,
  com RAM 68.908/327.680 bytes e flash 1.182.157/2.031.616 bytes;
- o build canônico do exemplo falhou, código 1, porque o registro PlatformIO
  oferece somente a versão `1.0.1` e não resolve o requisito `^1.0.3`;
- `esp32_dev` compilou os novos objetos e falhou depois, código 1, por símbolos
  MCB R1 e enum de temperatura preexistentes em `src/main.cpp`;
- a escolha entre tag Git, versão publicada `1.0.1` ou espera por publicação é
  normativa e permanece pendente do Arquiteto;
- testes, execução instrumentada, upload, monitor e hardware permanecem
  `Not Executed`; a transação continua aberta e `In Progress`.

### Relatório

`docs/reports/2026-09-03T020435Z-0.1-0e936b93-implementation-report.md`.

### Encerramento

A pendência de resolução da dependência foi substituída e resolvida pela versão
0.2 na transação `EKOM-CHG-0020`. O resultado da implementação vigente é
registrado por essa transação posterior.

## EKOM-CHG-0017 — Autoria dos sensores INA3221 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-INA3221-SENSORS@0.1`

**Objetivo:** registrar o contrato dos adapters INA3221 de tensão e corrente,
do dispositivo I²C compartilhado, dos overloads públicos sob ownership externo
e do exemplo executável combinado.

### Decisões relacionadas

- `INA3221Device` possui uma única instância da biblioteca Adafruit e possui
  setup idempotente para compartilhamento pelos dois adapters;
- `INA3221VoltageSensor` implementa `IVoltageSensor` e
  `INA3221CurrentSensor` implementa `ICurrentSensor` sem alterar os modelos
  preexistentes;
- `SmartSysApp` recebe overloads aditivos que registram adapters externos por
  referência e possui somente as respectivas capabilities;
- o exemplo único `ina3221_voltage_current` usa MCB R1, `Wire`, SDA 21, SCL 22,
  endereço `0x40`, canal 0 e shunt R100 de `0,100 Ω`;
- o limite de conversão derivado do shunt não afirma capacidade térmica, e o
  ensaio inicial documentado fica limitado a `0,5 A`;
- nenhum artefato automatizado de teste integra a versão 0.1.

### Lacunas

- nenhuma lacuna normativa conhecida foi aberta na autoria;
- a biblioteca não expõe falha separada em toda leitura de registrador, de modo
  que a versão não garante detecção de toda desconexão posterior ao setup;
- a classificação de implementabilidade permanece reservada à análise formal.

### Débitos técnicos relacionados

- nenhum débito técnico foi aceito nesta transação.

### Relatórios e evidências materiais

- investigação dirigida das interfaces, capabilities, builders, factories,
  exemplos, dependências, mapa, dossiê e especificações relacionadas;
- confronto com a biblioteca Adafruit INA3221 1.0.3 e com o datasheet TI
  `SBOS576C`;
- rascunho conversacional reconciliado e ordem explícita do Arquiteto para
  registro normativo;
- `git diff --check`: aprovado sobre o delta documental;
- guarda estrutural EKOM executada e reprovada somente por passivos
  preexistentes fora do recorte: mapa do experimento NVS sem as seções do mapa
  principal, relatórios legados sem metadados exigidos pelo validador atual e
  seções históricas de análise incorporadas a `SCREEN-CONSOLE-TOOLING.md`.

### Resultado

`IOTSSC-INA3221-SENSORS@0.1` foi registrada em `Draft`, com análise de
implementabilidade pendente, implementação não iniciada e sem pré-requisito
arquitetural conhecido antes da análise formal. Nenhum código, teste,
dependência, build ou configuração funcional foi alterado.

## EKOM-CHG-0016 — Validação final da PowerEnergyCapability 0.3

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-POWER-ENERGY-CAPABILITY@0.3`

**Objetivo:** registrar a validação declarada pelo Arquiteto, encerrar a
especificação e integrar o recorte validado à `main`.

### Evidência humana recebida

O Arquiteto declarou em ordem direta que validou a implementação e determinou
o encerramento da especificação, sua promoção para `main`, commit e push. A
decisão considera suficiente o conjunto PWR-AC-001 a PWR-AC-009, sem exigir
reexecução pelo Consultor.

### Confrontação consultiva

O Consultor de Arquitetura, sem alegação de independência por ter participado
das etapas anteriores, confrontou especificação, implementação, relatórios e
composição Git sem identificar conflito arquitetural ou normativo bloqueante.

O build próprio do exemplo permanece aprovado. O build canônico reprovado
durante a Implementação permanece registrado com seu resultado original e não
é convertido em sucesso. A ordem não informou registros brutos nem caracterizou
se a validação recebida incluiu execução física; esta atuação não infere essa
evidência.

### Promoções

- estado normativo: `Draft` → Vigente [`Active`];
- estado da implementação: `In Progress` → Validada [`Validated`];
- estado da entrega: → Pronta para integração [`Ready for Integration`].

O relatório
`docs/reports/2026-09-02T203647Z-0.3-46cc009f-final-validation-report.md`
preserva a decisão, a confrontação e seus limites. A transação permanece em
andamento até a integração e sincronização efetivas com `main`.

### Integração e encerramento

O recorte validado foi integrado à `main` a partir da branch
`spec/power-energy-capability` por fast-forward, sem conflito. A entrega passa
de Pronta para integração [`Ready for Integration`] para Concluída [`Done`]. A
especificação permanece Vigente [`Active`], sua implementação permanece
Validada [`Validated`] e esta transação é encerrada por objetivo cumprido.

## EKOM-CHG-0015 — Implementação da PowerEnergyCapability 0.3

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-POWER-ENERGY-CAPABILITY@0.3`

**Objetivo:** implementar e validar por build o exemplo executável
`power_energy`, completando o recorte funcional contratado pela versão 0.3.

### Entrada

- análise formal `Ready` registrada em
  `docs/reports/analysis/2026-09-02T195142Z-0.3-22e4fb59-implementability-analysis.md`;
- ordem explícita do Arquiteto para implementar a versão corrente;
- branch de especificação e árvore inicialmente limpas;
- nenhum artefato de teste integra a versão.

### Estado operacional

A implementação permanece Em andamento [`In Progress`]. Testes, upload,
monitor serial e validação física não estão autorizados nesta atuação.

### Resultado material

- criado o exemplo `power_energy` com ownership externo dos adapters públicos,
  lifecycle explícito e registro exclusivo da `PowerEnergyCapability`;
- configurados ACS712-30A no símbolo `ITS_MCB01_J4_EXT_ADC` e divisor
  330 kΩ/10 kΩ no símbolo `ITS_MCB01_J4_EXT_IO33`;
- adicionados apresentação de potência, energia e estado, reset serial local,
  environment, seletor exclusivo, catálogo e documentação de bancada;
- nenhuma API pública ou implementação interna da capability foi alterada.

### Evidências e limitação

- `pio run -e example_power_energy_mcb_r1`: `SUCCESS`, código 0, 17,743 s,
  seguido de verificação final incremental em 7,661 s, com RAM
  68.916/327.680 bytes e flash 1.156.681/2.031.616 bytes;
- a primeira execução desse build falhou por uma qualificação local de
  namespace; a correção foi aplicada e a repetição alcançou sucesso;
- o ELF contém exatamente um `setup()` e um `loop()`, os dois adapters, a API
  pública, `powerEnergyMeasurement()` e `resetEnergy()`;
- `pio run -e esp32_dev`: `FAILED`, código 1, 13,514 s, por símbolos MCB R1 e
  enum de temperatura preexistentes e incompatíveis em `src/main.cpp`, arquivo
  fora do delta desta implementação;
- como o build canônico obrigatório não foi aprovado, a versão não avança para
  `Implemented` e a transação permanece aberta;
- nenhum teste foi criado, alterado ou executado.

### Encerramento

A validação e a suficiência das evidências foram posteriormente confirmadas
pelo Arquiteto em `EKOM-CHG-0016`. A limitação do build canônico permanece
preservada como evidência histórica, sem impedir a decisão humana de promover a
implementação para `Validated`.

## EKOM-CHG-0014 — Correção da PowerEnergyCapability 0.3

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-POWER-ENERGY-CAPABILITY@0.3`

**Objetivo:** incorporar o bloqueador da análise formal 0.2 e eliminar a
contradição entre o fora de escopo e a configuração dos adapters pelo exemplo
`power_energy`.

### Decisão do Arquiteto

- a exclusão de aquisição, configuração, calibração e validação física de
  tensão ou corrente aplica-se somente à implementação interna da
  `PowerEnergyCapability`;
- o exemplo permanece autorizado a instanciar, configurar e conduzir os
  adapters preexistentes estritamente para demonstrar a composição contratada;
- os demais requisitos, critérios, GPIOs, lifecycle externo e a proibição de
  artefatos de teste permanecem inalterados.

### Reconciliação

O bloqueador “Configuração dos sensores simultaneamente exigida e excluída”,
registrado em
`docs/reports/analysis/2026-09-02T193655Z-0.2-2fd4ef7f-implementability-analysis.md`,
foi incorporado mediante delimitação explícita do fora de escopo. A relação é
`Corrects` sobre a versão 0.2 e não cria capacidade arquitetural, API ou
comportamento adicional.

### Resultado

`IOTSSC-POWER-ENERGY-CAPABILITY@0.3` permanece em `Draft`, com implementação
`Not Started`, entrega `Not Ready` e análise `Pending Review`. Nenhum código,
teste, build ou configuração funcional foi alterado; a versão segue para nova
análise formal.

## EKOM-CHG-0013 — Autoria da PowerEnergyCapability 0.2

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-POWER-ENERGY-CAPABILITY@0.2`

**Objetivo:** corrigir a versão 0.1 ao contratar o exemplo executável
`power_energy`, omitido no recorte anterior, preservando o contrato funcional
da capability e tornando observável o lifecycle externo dos sensores.

### Decisões relacionadas

- o exemplo é destinado à MCB R1 e registra somente a
  `PowerEnergyCapability`;
- o ACS712-30A usa `ITS_MCB01_J4_EXT_ADC`/GPIO 34, e o divisor de tensão usa
  `ITS_MCB01_J4_EXT_IO33`/GPIO 33, expressamente autorizado pelo Arquiteto como
  segunda entrada analógica ADC1 do exemplo;
- os adapters são externamente possuídos pelo exemplo, recebem `setup()` antes
  de `SmartSysApp::setup()` e recebem `handle()` antes de
  `SmartSysApp::handle()` em cada ciclo;
- o ACS712 usa o perfil público de 3,3 V sem monitor de alimentação; por isso,
  potência e energia numéricas são apresentadas como `ESTIMATED`, sem afirmação
  de exatidão contratada;
- `resetEnergy()` é demonstrado somente pelo comando serial local `r`;
- nenhuma API pública será alterada para facilitar o exemplo;
- nenhum artefato de teste integra a versão e nenhum teste foi criado,
  alterado ou executado nesta autoria.

### Relações e evidências

- relação `Corrects` sobre `IOTSSC-POWER-ENERGY-CAPABILITY@0.1`;
- preservação de `IOTSSC-HW-EXAMPLES`, inclusive seleção por environment,
  símbolos oficiais de pinout, aplicação Arduino única e documentação de
  validação manual;
- investigação dirigida do precedente `current_sensor`, do exemplo
  `voltage_sensor`, dos adapters públicos, do runner, dos environments e do
  pinout da MCB R1;
- rascunho conversacional confirmado e ordem explícita do Arquiteto para
  registrar a versão 0.2.

### Resultado

`IOTSSC-POWER-ENERGY-CAPABILITY@0.2` foi registrada em `Draft`, com análise de
implementabilidade `Pending Review`, implementação `Not Started` e entrega
`Not Ready`. O código implementado da versão 0.1 permanece como baseline
histórica, mas seu relatório `Ready` não autoriza o novo recorte. Nenhum código,
teste, build ou configuração funcional foi alterado; a versão 0.2 segue para
nova análise formal.

## EKOM-CHG-0012 — Implementação da PowerEnergyCapability 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-POWER-ENERGY-CAPABILITY@0.1`

**Objetivo:** implementar a composição de potência e energia, sua API pública,
registro, publicação aditiva e ownership externo dos sensores contratados pela
versão 0.1.

### Entrada

- análise formal `Ready` registrada em
  `docs/reports/analysis/2026-09-02T022248Z-0.1-ab1fccfc-implementability-analysis.md`;
- ordem explícita do Arquiteto para implementar a mesma versão;
- branch de especificação e árvore inicialmente limpas;
- nenhum artefato de teste integra a versão.

### Resultado material

- criados contratos, estados, configuração e implementação da
  `PowerEnergyCapability`;
- implementados magnitude da potência, integração trapezoidal, energia volátil,
  reset, precedência de estados, finitude, cadência e publicação por mudança;
- adicionado o campo opcional `energyWh` nas serializações de evento e MQTT,
  preservando payloads preexistentes quando ausente;
- adicionados registro atômico no builder e fachada pública com ownership
  externo dos sensores;
- estado mecânico promovido a Implementada [`Implemented`].

### Evidências e limites

- relatório:
  `docs/reports/2026-09-02T023107Z-0.1-e3e419d7-implementation-report.md`;
- `pio run -e esp32_dev`: `SUCCESS`, código 0, 22,593 s, RAM 26.504/327.680
  bytes e flash 375.773/2.031.616 bytes;
- inspeção dos objetos confirma classe, métodos próprios, builder e fachada;
- `git diff --check` aprovado;
- guarda estrutural do delta aprovada; a varredura integral permanece reprovada
  somente por documentos preexistentes fora do recorte;
- nenhum teste foi criado, alterado ou executado;
- execuções instrumentadas, upload, monitor e hardware permanecem
  `Not Executed`.

### Resultado

A implementação integral e o build canônico estão concluídos. A especificação
permanece `Draft`, a entrega permanece `Not Ready` e o recorte segue para
Revisão; validação, conclusão e integração não são declaradas.

## EKOM-CHG-0011 — Autoria da PowerEnergyCapability 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-POWER-ENERGY-CAPABILITY@0.1`

**Objetivo:** registrar o contrato da `PowerEnergyCapability`, que compõe um
`IVoltageSensor` e um `ICurrentSensor` para publicar potência por magnitude e
energia acumulada em Wh, sem controlar o lifecycle dos sensores.

### Decisões relacionadas

- a capability recebe referências não proprietárias aos dois sensores e não
  chama nem verifica seus métodos `setup()` e `handle()`;
- a aplicação consumidora responde pela atualização e pela duração das
  referências, estejam os sensores ou não associados às capabilities próprias;
- potência é `abs(V × I)` e energia volátil usa integração trapezoidal pelo
  tempo real entre avaliações utilizáveis consecutivas;
- o intervalo de leitura é configurável na instanciação e possui default de
  1000 ms;
- potência ocupa o valor escalar e energia ocupa campo opcional próprio no
  evento;
- nenhum artefato de teste integra a versão por decisão explícita do Arquiteto.

### Lacunas

- nenhuma lacuna normativa conhecida foi aberta na autoria; a compatibilidade
  do ownership externo com o builder vigente deve ser confrontada pela análise
  formal de implementabilidade.

### Débitos técnicos relacionados

- nenhum débito técnico foi aceito nesta transação.

### Relatórios e evidências materiais

- investigação dirigida de `CurrentSensorCapability`, `VoltageSensorCapability`,
  interfaces, medições, evento, builder, API pública, lifecycle, mapa e
  especificações relacionadas;
- rascunho conversacional reconciliado e ordem explícita do Arquiteto para o
  registro, incluindo a proibição de implementar testes;
- integridade textual aprovada sobre o delta documental; a guarda estrutural
  foi executada e permaneceu reprovada somente por mapas experimentais,
  relatórios históricos e seções da especificação de console preexistentes e
  fora deste recorte.

### Resultado

`IOTSSC-POWER-ENERGY-CAPABILITY@0.1` foi registrada em `Draft`, com análise de
implementabilidade pendente, implementação não iniciada e sem bloqueio
arquitetural conhecido antes da análise formal. O mapa registra explicitamente
o lifecycle externo dos sensores. Nenhum código, teste, build ou configuração
funcional foi alterado.

## EKOM-CHG-0010 — Validação final da FanCapability 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-FAN-CAPABILITY@0.1`

**Objetivo:** registrar a revisão e a validação em hardware declaradas pelo
Arquiteto, encerrar a especificação e integrar o recorte validado à `main`.

### Evidência humana recebida

O Arquiteto confirmou em ordem direta que a implementação foi revisada e
validada em hardware e determinou o encerramento da especificação, o merge e o
push para `main`. A decisão considera suficiente o conjunto FAN-AC-001 a
FAN-AC-005.

### Confrontação consultiva

O Consultor de Arquitetura, sem alegação de independência por ter participado
das etapas anteriores, confrontou especificação, implementação, relatórios e
composição Git sem identificar conflito arquitetural ou normativo bloqueante.
Os ensaios físicos não foram reexecutados e seus registros brutos não foram
recebidos pelo Consultor.

O build canônico reprovado durante a Implementação permanece registrado com
seu resultado original e não é convertido em sucesso. A alteração preexistente
e aditiva de `ITS_MCB01_LED_PIN` presente na branch não altera requisitos nem
aceite de `IOTSSC-FAN-CAPABILITY@0.1`.

### Promoções

- estado normativo: `Draft` → Vigente [`Active`];
- estado da implementação: `In Progress` → Validada [`Validated`];
- estado da entrega: → Pronta para integração [`Ready for Integration`].

O relatório
`docs/reports/2026-08-30T033210Z-0.1-39da00a3-final-validation-report.md`
preserva a decisão, a confrontação e seus limites. A transação permanece em
andamento até a integração e sincronização efetivas com `main`.

### Integração e encerramento

O recorte validado foi integrado à `main` a partir da branch
`spec/fan-capability`, sem conflito. A entrega passa de Pronta para integração
[`Ready for Integration`] para Concluída [`Done`]. A especificação permanece
Vigente [`Active`], sua implementação permanece Validada [`Validated`] e esta
transação é encerrada por objetivo cumprido.

## EKOM-CHG-0009 — Implementação da FanCapability 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-FAN-CAPABILITY@0.1`

**Objetivo:** implementar a capability binária de ventilador, sua configuração
própria, a API pública e o exemplo executável contratados pela versão 0.1.

### Entrada

- análise formal `Ready` registrada em
  `docs/reports/analysis/2026-08-30T020625Z-0.1-879c8930-implementability-analysis.md`;
- ordem explícita do Arquiteto para implementar a mesma versão;
- branch de especificação e árvore inicialmente limpas.

### Resultado material

- criados `FanCapability`, `FanConfig` e `FAN_ACTUATOR_TYPE`, preservando o
  comportamento comum de `BinaryCommandCapability`;
- adicionados o registro atômico no builder e a API pública
  `SmartSysApp::addFanCapability()`;
- criado o exemplo `fan` para a MCB R1, com environment, runner, catálogo,
  documentação e matriz de build;
- o environment `example_fan_mcb_r1` foi construído com sucesso;
- a implementação permanece mecanicamente `In Progress`, pois o build
  canônico `esp32_dev` não foi aprovado.

### Limitação do gate canônico

O build `pio run -e esp32_dev` falhou em referências preexistentes de
`src/main.cpp`: `ITS_MCB01_K1_PIN`, `TemperatureSensorModel::DS18B20`,
`ITS_MCB01_J4_EXT_ADC` e `ITS_MCB01_J4_EXT_IO33`. Esse arquivo não foi alterado
pela implementação e sua correção não integra o recorte autorizado. A falha
impede promover o estado mecânico para `Implemented`.

### Evidências e limites

- `pio run -e example_fan_mcb_r1`: `SUCCESS`, RAM 81188/327680 bytes e flash
  1829117/2031616 bytes;
- ELF do exemplo: exatamente um `setup()` e um `loop()`, nova API e type
  `Fan Actuator` presentes;
- `git diff --check` aprovado e nenhum artefato em `test/` alterado;
- relatório:
  `docs/reports/2026-08-30T021453Z-0.1-5343b05b-implementation-report.md`;
- testes, upload, monitor, execução instrumentada e validação física não foram
  executados; nenhum artefato de teste foi criado.

### Encerramento

A revisão e a validação em hardware foram posteriormente confirmadas pelo
Arquiteto em `EKOM-CHG-0010`. A limitação do build canônico permanece
preservada como evidência histórica, sem impedir a decisão humana de promover a
implementação para `Validated`.

## EKOM-CHG-0008 — Autoria da FanCapability 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-FAN-CAPABILITY@0.1`

**Objetivo:** registrar o contrato da `FanCapability`, de sua configuração
própria, da API pública e do exemplo executável, preservando o comportamento
binário de `SwitchCapability` e usando o type `Fan Actuator`.

### Decisões relacionadas

- `FanCapability` deriva de `BinaryCommandCapability` e usa os estados
  `off`/`on` e as operações públicas do precedente de switch;
- o type público é exatamente `Fan Actuator`;
- `FanConfig` é distinta de `SwitchConfig` e preserva o contrato vigente de
  `HardwareConfig`;
- a fachada recebe `FanConfig` por `SmartSysApp::addFanCapability()`;
- a persistência binária aplica-se automaticamente pela derivação comum;
- o exemplo `fan` usa `ITS_MCB01_RELAY_PIN` na MCB R1 e segue o catálogo
  executável vigente;
- nenhum artefato de teste integra a versão por decisão explícita do
  Arquiteto.

### Lacunas

- nenhuma lacuna normativa conhecida foi aberta na autoria;
- a classificação de implementabilidade permanece reservada à análise formal.

### Débitos técnicos relacionados

- nenhum débito técnico foi aceito nesta transação.

### Relatórios e evidências materiais

- investigação dirigida de `SwitchCapability`, `SwitchConfig`,
  `BinaryCommandCapability`, builder, fachada, pinout, exemplo de tensão,
  contratos públicos, lifecycle, persistência, mapa e dossiê;
- rascunho conversacional reconciliado e ordem explícita do Arquiteto para
  registro normativo;
- integridade textual aprovada; a guarda estrutural EKOM 4.6 foi executada e
  permaneceu reprovada somente por mapas experimentais, relatórios e seções
  históricas preexistentes fora deste recorte, sem apontar o novo documento.

### Resultado

`IOTSSC-FAN-CAPABILITY@0.1` foi registrada em `Draft`, com análise de
implementabilidade pendente, implementação não iniciada e sem bloqueio
arquitetural conhecido antes da análise formal. Nenhum código, teste, build ou
configuração funcional foi alterado.

## EKOM-CHG-0007 — Validação final do sensor de temperatura NTC 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-NTC-TEMPERATURE-SENSOR@0.1`

**Objetivo:** registrar a validação do código em hardware declarada pelo
Arquiteto, encerrar a especificação e integrar o recorte validado à `main`.

### Evidência humana recebida

O Arquiteto confirmou em ordem direta ter executado os testes em hardware,
validado o código e considerado o resultado suficiente. Na mesma ordem,
determinou o encerramento da especificação, o merge e o push para `main`.

### Confrontação consultiva

O Consultor de Arquitetura, sem alegação de independência por ter participado
das etapas anteriores, confrontou especificação, implementação, relatórios e
composição Git sem identificar conflito arquitetural ou normativo bloqueante.
Os ensaios físicos não foram reexecutados e seus registros brutos não foram
recebidos pelo Consultor.

### Promoções

- estado normativo: `Draft` → Vigente [`Active`];
- estado da implementação: `Implemented` → Validada [`Validated`];
- estado da entrega: → Pronta para integração [`Ready for Integration`].

O relatório
`docs/reports/2026-08-28T151931Z-0.1-d95b28d5-final-validation-report.md`
preserva a decisão, a confrontação e seus limites. A transação permanece em
andamento até a integração e sincronização efetivas com `main`.

### Integração e encerramento

O recorte validado foi integrado à `main` a partir da branch
`spec/ntc-temperature-sensor`, sem conflito e sem alteração adicional de
comportamento. A entrega passa de Pronta para integração
[`Ready for Integration`] para Concluída [`Done`]. A especificação permanece
Vigente [`Active`], sua implementação permanece Validada [`Validated`] e esta
transação é encerrada por objetivo cumprido.

## EKOM-CHG-0006 — Implementação do sensor de temperatura NTC 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-NTC-TEMPERATURE-SENSOR@0.1`

**Objetivo:** implementar integralmente o adapter NTC, configuração, perfis,
factory, diagnóstico e exemplo executável autorizados pela versão 0.1.

### Entrada

- análise formal `Ready` registrada em
  `docs/reports/analysis/2026-08-28T025914Z-0.1-0f251e18-implementability-analysis.md`;
- ordem explícita do Arquiteto para implementar a mesma versão;
- branch de especificação e árvore inicialmente limpas.

### Resultado

- criado `NtcTemperatureSensor`, com configuração parametrizável, presets
  100 kΩ B3950 e MF52-103 10 kΩ/B3950, 16 amostras fracionárias, equação Beta,
  diagnóstico e sentinel exato `-1000.0f`;
- estendido somente o `SensorFactory` concreto, preservando
  `ITemperatureSensor`, `TemperatureSensorCapability`, `ISensorFactory` e
  `TemperatureSensorModel`;
- criado `environment_ntc` com o GPIO oficial J4 da MCB R1, catálogo,
  environment, runner exclusivo e matriz de CI reconciliados;
- estado mecânico da implementação promovido a `Implemented`; estado normativo
  permanece `Draft` e entrega permanece `Not Ready`.

### Evidências

- `pio run -e esp32_dev -e example_environment_ntc_mcb_r1 -e
  example_environment_dht_mcb_r1 -e example_voltage_sensor_mcb_r1`: quatro
  environments `SUCCESS`, código 0;
- inspeção do ELF do novo exemplo: exatamente um `setup()` e um `loop()`;
- configuração do PlatformIO resolvida, delta sem artefatos de teste e
  `git diff --check` aprovado;
- relatório:
  `docs/reports/2026-08-28T030901Z-0.1-a28aa929-implementation-report.md`.

### Limites

Upload, monitor serial, validação instrumentada e validação física permanecem
`Not Executed`. A transação não declara validação, conclusão normativa nem
integração.

## EKOM-CHG-0005 — Autoria do sensor de temperatura NTC 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-NTC-TEMPERATURE-SENSOR@0.1`

**Objetivo:** registrar o contrato do `NtcTemperatureSensor`, sua configuração
parametrizável, os perfis iniciais, o tratamento de leitura inválida e o exemplo
executável, preservando `ITemperatureSensor` e `TemperatureSensorCapability`.

### Decisões relacionadas

- o divisor usa resistor série ao positivo e NTC ao GND;
- cada leitura usa média fracionária de exatamente 16 amostras ADC;
- a conversão usa a equação Beta e parâmetros elétricos configuráveis;
- os perfis iniciais são 100 kΩ B3950 e MF52-103 10 kΩ empiricamente tratado
  como B3950;
- toda leitura inválida retorna exatamente `-1000.0f`;
- a capability e a interface vigentes permanecem inalteradas;
- nenhum teste automatizado integra a versão; o exemplo integra o recorte.

### Lacunas

- nenhuma lacuna normativa conhecida foi aberta na autoria;
- a classificação de implementabilidade permanece reservada à análise formal.

### Débitos técnicos relacionados

- nenhum débito técnico foi aceito nesta transação.

### Relatórios e evidências materiais

- investigação dirigida de `TemperatureSensorCapability`,
  `ITemperatureSensor`, `DHTSensor`, `DS18B20TemperatureSensor`,
  `SensorFactory`, `ResistiveDividerVoltageSensor` e `environment_dht`;
- rascunho conversacional reconciliado e ordem explícita do Arquiteto para
  registro normativo;
- integridade textual aprovada; a guarda estrutural EKOM 4.6 foi executada e
  permaneceu reprovada somente por mapas experimentais, relatórios e seções
  históricas preexistentes fora deste recorte, sem apontar o novo documento.

### Resultado

`IOTSSC-NTC-TEMPERATURE-SENSOR@0.1` foi registrada em `Draft`, com análise de
implementabilidade pendente, implementação não iniciada e sem bloqueio
arquitetural conhecido antes da análise formal. Nenhum código, teste, build ou
configuração funcional foi alterado.

## EKOM-CHG-0004 — Validação final da medição de tensão 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-VOLTAGE-SENSOR@0.1`

**Objetivo:** registrar a revisão e a validação em hardware declaradas pelo
Arquiteto, encerrar a especificação e integrar o recorte validado à `main`.

### Evidência humana recebida

O Arquiteto confirmou em ordem direta ter revisado o código, executado a
validação em hardware e considerado o resultado suficiente. Na mesma ordem,
determinou o encerramento da especificação, o merge e o push para `main`.

### Confrontação consultiva

O Consultor de Arquitetura, sem alegação de independência por ter participado
das etapas anteriores, confrontou especificação, implementação, relatórios e
composição Git sem identificar conflito arquitetural ou normativo bloqueante.
Os ensaios físicos não foram reexecutados e seus registros brutos não foram
recebidos pelo Consultor.

### Promoções

- estado normativo: `Draft` → Vigente [`Active`];
- estado da implementação: `Implemented` → Validada [`Validated`];
- estado da entrega: → Pronta para integração [`Ready for Integration`].

O relatório
`docs/reports/2026-08-28T005022Z-0.1-776c305a-final-validation-report.md`
preserva a decisão, a confrontação e seus limites. A transação permanece em
andamento até a integração e sincronização efetivas com `main`.

### Integração e encerramento

O recorte validado foi integrado à `main` a partir da branch
`spec/voltage-sensing-capability`, sem conflito e sem alteração adicional de
comportamento. A entrega passa de Pronta para integração
[`Ready for Integration`] para Concluída [`Done`]. A especificação permanece
Vigente [`Active`], sua implementação permanece Validada [`Validated`] e esta
transação é encerrada por objetivo cumprido.

## EKOM-CHG-0003 — Implementação da medição de tensão 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-VOLTAGE-SENSOR@0.1`

**Objetivo:** implementar a capability, o Hardware Adapter de divisor
resistivo, a API pública, a arbitragem bilateral de ADC e o exemplo executável
contratados pela versão 0.1.

### Decisões locais

- contratos e implementação seguem a mesma separação do sensor de corrente;
- a razão do divisor é calculada somente no adapter a partir de R1/R2;
- a reserva privada de ADC do builder passou a ser comum a corrente e tensão;
- o exemplo consulta somente a medição estável da capability; a razão exibida
  no boot vem do diagnóstico do adapter.

### Lacunas

- nenhuma lacuna normativa ou pré-requisito arquitetural foi identificado;
- validações instrumentadas, upload, monitor e hardware permanecem
  `Not Executed`.

### Débitos técnicos relacionados

- nenhum débito técnico foi aceito nesta transação.

### Relatórios e evidências materiais

- `docs/reports/2026-08-27T221102Z-0.1-323fe0bf-implementation-report.md`;
- `pio run -e esp32_dev`: `SUCCESS`, código 0;
- `pio run -e example_voltage_sensor_mcb_r1`: `SUCCESS`, código 0;
- `pio run -e example_current_sensor_mcb_r1`: `SUCCESS`, código 0;
- ELF do novo exemplo contém exatamente um `setup()` e um `loop()`;
- nenhum teste foi criado, alterado ou executado.

### Resultado

`IOTSSC-VOLTAGE-SENSOR@0.1` possui implementação integral no recorte e estado
mecânico Implementada [`Implemented`]. A entrega segue para revisão técnica;
validação física, conclusão e integração não são declaradas.

## EKOM-CHG-0001 — Migração da governança para EKOM 4.6

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** Não se aplica [`Not Applicable`]

**Objetivo:** atualizar a fundação documental do repositório da EKM 1.19 para
o EKOM 4.6 sem alterar código, testes, dependências, build, automações ou
configuração funcional.

### Decisões relacionadas

- adoção do método, regras comuns, perfis e templates vigentes do EKOM 4.6;
- preservação não retroativa do histórico e dos identificadores EKM 1.x;
- novas transações, lacunas e débitos usam o namespace `EKOM`;
- a especificação relacionada é `Not Applicable` por se tratar de governança.

### Lacunas

- nenhuma lacuna nova foi aberta.

### Débitos técnicos relacionados

- nenhum débito técnico foi aceito nesta transação.

### Relatórios e evidências materiais

- confronto documental com `EKOM-METHOD.md`, `GOVERNANCE.md`,
  `DESIGN-DECISIONS.md`, perfis e templates oficiais do EKOM 4.6;
- guarda estrutural EKOM 4.6 e `git diff --check` executados sobre o delta
  documental.
- o Consultor participou da migração e não alega revisão independente deste
  mesmo recorte.

### Resultado

O roteamento de agentes, as diretrizes locais, o mapa de conhecimento e o
adaptador do Claude Code passam a referenciar o EKOM 4.6. As fontes EKM 1.x
permanecem históricas; código, testes, dependências, build, automações e
configuração funcional não foram alterados.

## EKOM-CHG-0002 — Autoria da medição de tensão 0.1

**Estado:** Fechada [`Closed`]

**Especificação relacionada:** `IOTSSC-VOLTAGE-SENSOR@0.1`

**Objetivo:** registrar o contrato da `VoltageSensorCapability`, do
`IVoltageSensor`, do adapter de divisor resistivo, da API pública e do exemplo
executável, preservando a separação de responsabilidades do sensor de corrente.

### Decisões relacionadas

- capability e type são `VoltageSensorCapability` e `Voltage Sensor (V)`;
- R1/R2 determinam dinamicamente a razão `(R1 + R2) / R2`;
- não existe offset; `adcMinimumMv` possui default de 144 mV;
- leitura abaixo do mínimo publica `-1000.00` e `BELOW_MINIMUM`;
- valores usam duas casas; corrente e tensão arbitram bilateralmente o ADC;
- nenhum teste automatizado integra a versão; o exemplo integra o recorte.

### Lacunas

- nenhuma lacuna normativa conhecida foi aberta na autoria; a classificação de
  implementabilidade permanece reservada à análise formal.

### Débitos técnicos relacionados

- nenhum débito técnico foi aceito nesta transação.

### Relatórios e evidências materiais

- investigação dirigida do precedente `IOTSSC-CURRENT-SENSOR@0.6`, contratos
  públicos, lifecycle, builder, factory, evento, exemplo, mapa e dossiê;
- rascunho conversacional reconciliado e ordem explícita do Arquiteto para
  registro normativo;
- guarda estrutural EKOM 4.6 e integridade textual sobre o delta documental.

### Resultado

`IOTSSC-VOLTAGE-SENSOR@0.1` foi registrada em `Draft`, com análise de
implementabilidade pendente, implementação não iniciada e sem bloqueio
arquitetural conhecido antes da análise formal. Nenhum código, teste, build ou
configuração funcional foi alterado.
