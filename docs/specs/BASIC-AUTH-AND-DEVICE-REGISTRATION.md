# Eliminação de Basic e do autorregistro HTTP

**ID:** IOTSSC-BASIC-AUTH-AND-DEVICE-REGISTRATION

**Classe da fonte:** Normativa

**Versão:** 0.2

**Estado normativo:** Concluída [`Done`] por decisão do Arquiteto.

**Registro de encerramento:** [homologação operacional e decisão](../reports/BASIC-AUTH-AND-DEVICE-REGISTRATION/2026-12-28T160119Z-0.2-finalization-report.md).

## Objetivo e autoridades

Retirar a dependência de Basic e o autorregistro HTTP do Core no runtime
Arduino sobre ESP32. O cadastro é responsabilidade externa ao Core.

- `Amends` [MQS-03](MQTT-CREDENTIAL-STORAGE-CAPACITY.md) somente para a
  limpeza do campo Basic legado na gravação completa ou somente de Wi-Fi.
  Preserva os demais valores, a leitura dos formatos suportados e as
  garantias de MQTT.
- `Amends` [RUN-006](CORE-RUNTIME-LIFECYCLE.md) somente para retirar o
  processamento do autorregistro. Preserva as demais obrigações cooperativas
  e as condições de operação independentes do registro.
- Preserva os tipos públicos conforme [API-002 e API-008](PUBLIC-API-COMPATIBILITY.md)
  e o contrato de conclusão do provisionamento após gravação bem-sucedida
  de [BCS-025 e BCS-026](BINARY-COMMAND-STATE-PERSISTENCE.md).
- A evolução é a retirada de autorregistro prevista em P-04/D-09 de
  `AIOTSMARTHOME-DEVICE-PROVISIONING-SETTINGS-001`. O cadastro antecipado
  no app e o formato legado do BLE permanecem compatíveis.

Aplicam-se as [diretrizes locais](../rfc/EKOM-GUIDELINES.md) e o
`AGENTS.md`. Os contratos aprovados de AVANT e INA228 têm escopo próprio.

## Requisitos

- **BA-01 — Provisionamento.** Preservar framing, fragmentação e formatos
  BLE legados, incluindo a quinta posição do payload delimitado e as
  variantes JSON aceitas. Aceitar Basic preenchido ou vazio e descartar
  seu valor. No SoftAP, retirar a exigência do campo e aceitar envios
  legados que o incluam. Preservar as demais validações e a conclusão
  condicionada ao sucesso da persistência.
- **BA-02 — Configuração da API.** Validar URL e API Key pelos critérios
  vigentes. Excluir Basic da validação, da comparação e da aplicação dos
  settings, inclusive em respostas HTTP. Preservar os membros existentes
  dos tipos públicos para compatibilidade de código-fonte.
- **BA-03 — HTTP.** Consultar settings com o mesmo Device ID, a API Key
  em `x-api-key` e o header `client_id`. As chamadas HTTP do Core não
  enviam `Authorization: Basic`, inclusive em redirecionamentos. Preservar
  os demais headers e o comportamento de OTA.
- **BA-04 — Autorregistro.** Remover o POST e os mecanismos exclusivos
  de agendamento, task, conclusão, retry, fallback e gravação de resultado.
  Nenhuma consulta de existência ou validação cadastral substitui o POST.
  Preservar a geração e os demais usos do Device ID.
- **BA-05 — Operação.** Manter a espera vigente enquanto a consulta de
  settings está em andamento. Prosseguir pelo caminho existente de settings
  disponíveis, Wi-Fi válido e configuração MQTT válida, independentemente
  de `device_registered`. Preservar recuperação, aplicação e persistência
  dos settings, condições de conectividade, descoberta, anúncio,
  subscriptions, reconexão e fallback das tarefas para o loop principal.
  Com falha na consulta e cache operacional, o cache continua elegível.
  Sem configuração operacional, aguardar settings válidos pelo fluxo vigente.
- **BA-06 — NVS.** Ler v3 a v8 sem limpar ou regravar o blob no boot e sem
  exigir reprovisionamento. Ignorar Basic armazenado. Na próxima gravação
  normal, completa ou somente de Wi-Fi, gravar vazio no campo legado de
  Basic, preservando versão, tamanho, layout e chave v8. Preservar os
  demais dados de acordo com as regras vigentes.
- **BA-07 — Flag legado.** Preservar o membro público `device_registered`
  e o byte legado no layout NVS, ambos sem efeito operacional ou na
  aplicação de settings. Conservar o byte de um blob existente ao regravá-lo
  e usar zero em novos blobs, inclusive quando a versão de origem não
  contém esse campo.

## Critérios de aceitação

| Critério | Requisitos | Ação e resultado verificável |
|---|---|---|
| AC-01 | BA-01, BA-02 | Exercitar BLE delimitado e JSON com Basic preenchido e vazio, além de SoftAP sem Basic e com envio legado. Configurações válidas completam o fluxo. Falha de gravação preserva o tratamento de falha, sem restart de sucesso. |
| AC-02 | BA-06, BA-07 | Ler fixtures válidas v3 a v8 com Basic legado e ambos os valores do flag nas versões que o armazenam. Verificar leitura sem reescrita e exercitar, separadamente, gravação completa e somente de Wi-Fi. Reabrir v8 e conferir Basic vazio, flag preservado ou zero quando ausente e demais campos conforme a conversão vigente. Em bancada, atualizar e inicializar com a NVS existente, sem reprovisionamento. |
| AC-03 | BA-02, BA-03 | Capturar o GET efetivo com `x-api-key` e `client_id`, também quando houver redirecionamento. Confirmar ausência de Authorization e retorno de settings válidos com API Key na rota usada pelo firmware. Alterar apenas Basic em resposta válida não provoca mudança nem reboot. Alteração válida em outro campo segue o fluxo vigente. |
| AC-04 | BA-04, BA-07 | Inspecionar o delta e observar boot e reconexão com flag legado 0 e 1. Verificar ausência de POST, consulta cadastral, retry de registro e gravação motivada pelo flag. O Device ID deve permanecer igual. |
| AC-05 | BA-05, BA-07 | Exercitar cache válido, settings válidos obtidos da API, consulta em andamento e falha da consulta com e sem cache operacional. Confirmar a espera vigente, a operação com configuração válida para ambos os valores do flag, o anúncio e a troca de mensagens MQTT. Sem configuração operacional, o transporte permanece inativo e a recuperação de settings continua disponível. |

O recorte de implementação inclui adequar o teste existente do provider NVS
ao AC-02, cobrindo leitura e as duas rotas de gravação com dados sintéticos.
Build, inspeção estática e observação de execução cumprem papéis distintos.
Execução de testes, hardware e integração dependem de autorização própria.
Critério sem evidência de execução exigida permanece não verificado.

## Dependência externa e delimitação

A aceitação do GET de settings exclusivamente com API Key, sem o header
Authorization, foi confirmada pelo Arquiteto na homologação de AC-03. Uma
resposta de ausência de settings não representa confirmação de falha de
autenticação. O Core conserva o tratamento vigente da consulta em ambos
os casos. Alterações no iOS, Device API, APISIX ou na política cadastral,
de autenticação ou autorização estão fora do recorte.

DT-04, DT-05 e DT-06 foram resolvidos por decisão do Arquiteto,
conforme o registro de encerramento. DT-07 permanece aberto para
compatibilidade do iOS com firmwares legados.
