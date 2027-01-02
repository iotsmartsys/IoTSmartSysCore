# Provisionamento remoto por MQTT

**ID:** IOTSSC-MQTT-REMOTE-PROVISIONING

**Classe da fonte:** Normativa

**Versão:** 0.1

**Estado normativo:** Em andamento [`In Progress`]

## Objetivo e escopo

Permitir que a GMUD Smart ID abra uma sessão de provisionamento no ESP32 por
MQTT. Extensão `New` do fluxo Arduino, sob as [diretrizes locais](../rfc/EKOM-GUIDELINES.md).
Preserva o lifecycle cooperativo de [RUN](CORE-RUNTIME-LIFECYCLE.md), o protocolo
dos canais e a ordem gravação, sucesso e reinício de [BCS-026](BINARY-COMMAND-STATE-PERSISTENCE.md).
Os contratos de engenharia específicos de AVANT e INA228 não incidem neste recorte.

O recorte inclui apenas o Core. Exclui migração de credenciais MQTT,
investigação de BLE no C6 e alterações nos firmwares consumidores.

## Requisitos

1. Reconhecer `START_PROVISIONING` como comando de sistema. Builds sem
   provisionamento ou sem canal habilitado rejeitam a solicitação sem reiniciar.
2. Usar `device/<device_id>/command` e o JSON vigente. Enviar
   `{"type":"SYSTEM","device_id":"<device_id>","capability_name":"","value":"START_PROVISIONING"}`.
   O parser exige `device_id`, `capability_name` e `value` como strings.
3. Registrar solicitação transitória, reiniciar pelo mecanismo seguro e
   consumir a solicitação uma vez no boot imediatamente seguinte.
4. Usar os canais e prioridades atuais sem alterar os settings para entrar.
5. Expirar após cinco minutos desde o início da sessão remota. Rejeitar novas
   submissões após o prazo e reiniciar com os settings anteriores se válidos.
   Uma gravação admitida antes do prazo decide seu resultado antes do reinício.
6. Aplicar somente campos recebidos, preservando settings alheios e demais
   perfis Wi-Fi. Manter as conversões de armazenamento vigentes.
7. Gravação falha mantém os settings anteriores, sinaliza falha e permite
   nova tentativa dentro do prazo. Sucesso exige persistência confirmada.
8. Publicar com `retain=false`. Rejeitar entrega marcada como retida pelo
   cliente MQTT. Em MQTT 3.1.1, a entrega ao assinante já inscrito pode chegar
   com RETAIN zero mesmo quando o publicador solicitou retenção.
9. Preservar a entrada inicial em provisionamento e o efeito dos demais
   comandos de sistema. O prazo se aplica somente à sessão remota.
10. Registrar recebimento, rejeição, entrada, conclusão, falha e expiração
    sem registrar credenciais.

## Evidências

| Critério | Requisitos | Verificação |
|---|---|---|
| AC-01 | 1–4, 9–10 | Em ESP32 com settings válidos e MQTT online, publicar o JSON sem retenção. Observar reinício, entrada no canal esperado e ausência de gravação na entrada. Revisar builds sem canal e preservação dos demais comandos. |
| AC-02 | 6–7, 10 | Enviar nova API Key pelo canal existente e confirmar operação normal após reinício. Comparar os demais settings, inclusive perfis Wi-Fi, MQTT, OTA, log e métricas, sem coletar segredos no relatório. |
| AC-03 | 3, 5, 9–10 | Solicitar nova sessão e deixar expirar. Observar retorno à operação após cinco minutos sem reaplicar o comando e sem alterar os settings. |
| AC-04 | 2, 8, 10 | Com o dispositivo fora da assinatura, publicar a mensagem retida. Reconectar, verificar rejeição sem reinício e então limpar a mensagem retida no broker. |
| AC-05 | 5–7, 9–10 | Revisar o caminho de falha de persistência e a arbitragem com a expiração. Confirmar ausência de sucesso, canais disponíveis para nova tentativa e manutenção dos settings anteriores. |

Build canônico `pio run -e esp32_dev` e variantes pertinentes ao recorte.
Nenhum novo artefato de teste integra a versão. Homologação física prevista,
com execução em ordem operacional própria.
