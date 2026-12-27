# Ampliação da capacidade de armazenamento das credenciais MQTT

**ID:** IOTSSC-MQTT-CREDENTIAL-STORAGE-CAPACITY

**Classe da fonte:** Normativa

**Versão:** 0.1

**Estado normativo:** Concluída [`Done`] por decisão do Arquiteto

**Registro de encerramento:** [homologação e decisão do Arquiteto](../reports/MQTT-CREDENTIAL-STORAGE-CAPACITY/2026-12-27T214215Z-0.1-finalization-report.md)

**Relação normativa:** Nova [`New`]. Preserva `RUN-002`, `RUN-005`, `RUN-009`,
`RUN-010` e `RUN-011` de [Core Runtime Lifecycle](CORE-RUNTIME-LIFECYCLE.md)
e os contratos públicos vigentes.

## Objetivo e escopo

Permitir que o Core persista e recupere as credenciais MQTT individuais
usadas na homologação de `AIOTSMARTHOME-DEVICE-PROVISIONING-SETTINGS-001@0.6`.
A [investigação publicada em `348f0a0`](https://github.com/iotsmartsys/IoTSmartSysCore/blob/348f0a0/docs/reports/mqtt-settings-reboot-loop/2026-12-27T203720Z-1.0.63-investigacao.md)
identificou um limite efetivo de 63 bytes por credencial e demonstrou a
divergência recorrente entre o cache e a API quando o limite é excedido.

A mudança pertence ao provider de settings Espressif no runtime suportado
Arduino sobre ESP32. Aplicam-se as [diretrizes locais](../rfc/EKOM-GUIDELINES.md)
e os invariantes do repositório. Os contratos de engenharia aprovados para
AVANT e INA228 têm alcance próprio.

## Requisitos

- **MQS-01 — Capacidade.** No formato fixo v8, cada perfil MQTT, primary,
  secondary e tertiary, dispõe de 256 bytes para username e 128 bytes para
  senha, incluindo o terminador NUL. O provider deve preservar byte a byte
  usernames de até 255 bytes úteis e senhas de até 127 bytes úteis, sem NUL
  interno, em configurações aceitas pelo caminho vigente. Os limites são
  medidos após a desserialização. As regras existentes para campos vazios
  permanecem aplicáveis.
- **MQS-02 — Compatibilidade de leitura.** O Core deve ler v3, v4, v5, v6, v7
  e v8, identificando o formato por tamanho e versão antes da conversão.
  Ler um blob legado deve restaurar a configuração operacional com as
  mesmas regras de compatibilidade e defaults da baseline, sem exigir
  gravação, consulta à API ou reprovisionamento. Bytes já perdidos em
  versões anteriores só podem ser recuperados de uma configuração íntegra.
- **MQS-03 — Migração.** A primeira gravação de settings sobre um blob legado
  válido deve produzir v8 na chave vigente, preservando integralmente os
  valores representáveis do legado que a operação não atualiza. Isso inclui
  os demais settings MQTT, Wi-Fi, API, firmware, flags, log level e intervalo
  de coleta, conforme disponíveis na versão de origem. A garantia cobre
  gravação completa e gravação somente de Wi-Fi. O provider não deve apagar
  previamente a chave para converter o formato. Uma falha de gravação ou
  commit não pode ser reportada como sucesso.
- **MQS-04 — Convergência e operação.** Após aplicar e persistir uma resposta
  válida com credenciais representáveis, a mesma resposta após o boot deve
  deixar de produzir alteração quando os demais campos e condições de
  comparação forem estáveis. A credencial íntegra deve chegar ao cliente
  MQTT do perfil selecionado. Com broker e credenciais válidos, rede
  disponível e configuração compatível, o dispositivo deve estabelecer a
  conexão e seguir o ciclo operacional vigente.
- **MQS-05 — Limites da mudança.** Preservar o modelo fixo, as interfaces
  públicas, a seleção de perfis, os defaults, o fluxo de reset e os demais
  comportamentos do Core, sem dependências novas. O firmware anterior pode
  ler o blob legado enquanto ele permanecer na NVS. Após a primeira
  gravação v8, a leitura direta desse blob por firmware anterior fica fora
  da garantia de compatibilidade desta versão.

## Critérios de aceitação

| Critério | Requisitos | Evidência e resultado esperado |
|---|---|---|
| AC-01 | MQS-01 | No teste do provider, gravar e recarregar v8 com dados sintéticos distintos nos três perfis. Verificar igualdade exata com senhas de 64, 65 e 127 bytes e usernames de 255 bytes em cada perfil, incluindo caso multibyte no limite em bytes. |
| AC-02 | MQS-02, MQS-03, MQS-05 | Semear blobs válidos v3 a v7 com valores distintos. Verificar leitura sem reescrita e, para cada versão, exercitar gravação completa e gravação somente de Wi-Fi em casos separados. Reabrir o v8 e comparar todos os valores legados conforme os defaults e as transformações vigentes, incluindo campos que uma atualização parcial deve preservar. Conferir também a remoção do blob pelo reset vigente. |
| AC-03 | MQS-02, MQS-03 | Verificar que combinação incompatível de tamanho e versão não é carregada como válida e que erro de escrita ou commit não retorna sucesso. Usar o mecanismo de teste já disponível ou evidência controlada de falha. |
| AC-04 | MQS-02, MQS-04 | Em bancada, atualizar um dispositivo com settings legados válidos sem apagar NVS nem repetir provisionamento. Servir resposta estável com senha sintética de 64 e de 65 bytes em rodadas distintas. Após o reboot de aplicação, confirmar que nova consulta com a mesma resposta não solicita outro reboot. Repetir com mudanças em cada perfil, incluindo pelo menos um perfil inativo. |
| AC-05 | MQS-01, MQS-04, MQS-05 | Em bancada, selecionar cada perfil e conectar ao broker com credenciais sintéticas válidas, incluindo a combinação de 255 bytes de username e 127 bytes de senha em broker que aceite esses tamanhos. Observar anúncio e operação. Cobrir ESP32 clássico e ESP32-S3 na reprodução integrada e verificar o build dos alvos suportados afetados conforme o relatório de impacto. |

Integra o recorte futuro a criação ou adequação dos casos do teste do
provider para AC-01 e AC-02. AC-03 permite evidência controlada sem exigir
nova infraestrutura de teste. AC-04 e AC-05 exigem autorização própria para
execução em hardware e integração. Usar valores sintéticos e registrar
igualdade, comprimentos e resultados, sem imprimir credenciais.

## Fora do escopo

DT-16 a DT-21 permanecem fora desta correção. O recorte não altera o modelo
para comprimento variável, o tratamento geral de truncamentos, a proteção
geral contra loops, as assimetrias de valores vazios, a diagnosticabilidade
ou a proteção física e criptográfica. São preservadas as políticas
operacionais de emissão, distribuição e uso. Smart ID, Device API, iOS e
firmwares consumidores ficam fora do recorte de mudança.
