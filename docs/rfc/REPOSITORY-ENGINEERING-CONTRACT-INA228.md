# Repository Engineering Contract — INA228

**Classe da fonte:** Normativa

**Estado:** Aprovado [`Approved`]

**Versão:** 0.1

**Repositório:** `iotsmartsys/IoTSmartSysCore`

**Escopo:** `INA228-SENSORS`

**Responsável técnico:** Marcelo Miranda, Arquiteto do IoTSmartSysCore

**Aprovação:** Versão 0.1 aprovada em 08/12/2026 (America/Bahia).

**Decisão humana:** `INA228-ENG-DEC-001`, Marcelo Miranda, Arquiteto.
Na sessão de qualificação, aprovou expressamente a versão 0.1 do recorte
`INA228-SENSORS`, os precedentes da seção 11 e os itens não aplicáveis
da seção 7. A proposta aprovada é a do commit `7c5e50a`.

**Baseline técnica:** `c3a7048a572f548fabd5658d11620e9254a37aa3`

## 1. Alcance e autoridade

Aplicar estas regras ao dispositivo, aos adapters, às configurações públicas,
ao manifesto, à resolução das dependências, aos environments de construção
afetados, ao exemplo MCB R1 e às respectivas evidências de
[IOTSSC-INA228-SENSORS@0.1](../specs/INA228-SENSORS.md). O contrato rege
a construção, e a especificação rege o comportamento. O contrato aprovado
de AVANT continua regendo seu próprio escopo.

## 2. Arquitetura e limites

Manter comunicação I²C e conversões específicas do INA228 na integração
Arduino. Fazer as capabilities consumirem as interfaces de tensão e corrente
já existentes. Manter o registro anterior ao setup e o processamento
cooperativo. Preservar o limite vigente de capabilities do perfil de build.
Usar um dispositivo compartilhado pela aplicação quando ambos os adapters
usarem o mesmo par barramento e endereço.

## 3. Organização de arquivos

Colocar os tipos públicos associados ao sensor junto aos adapters em
`src/Platform/Arduino/Sensors/` e expô-los pelo aggregate de `src/SmartSysApp.h`.
Usar o seletor de `src/ExecutableExampleRunner.cpp` para o exemplo, seus
artefatos em `examples/executable/ina228_voltage_current/` e sua configuração
em `configs/executable_examples.ini`. Manter manifestos e definições de
environments nos destinos já usados pelo projeto. Registrar evidências em
`docs/reports/`.

## 4. Nomenclatura e estilo

Seguir os pares `.h` e `.cpp`, namespaces, chaves em linha própria e
indentação de quatro espaços usados nos adapters INA3221. Usar PascalCase em
tipos, lowerCamelCase em métodos e parâmetros, e o sufixo `Config` em tipos
de configuração pública. Tornar unidades explícitas em nomes de parâmetros
de grandezas e intervalos. Usar os nomes públicos e o seletor de exemplo
compatíveis com a especificação e o catálogo existentes.

## 5. Dependências

Usar `adafruit/Adafruit INA228 Library@^3.0.0` como dependência publicada e
resolver o BusIO pelo grafo declarado. Declarar a biblioteca no manifesto e
resolver explicitamente a dependência nos environments locais que compilam o
adapter, por declaração direta ou herança. Manter os tipos da biblioteca na
integração Arduino e o Core dependente das interfaces do projeto. Preservar
os filtros dos targets mínimos e evitar dependência de uma instalação global.

## 6. Padrões de implementação

Implementar os contratos `IVoltageSensor` e `ICurrentSensor` sem ampliar
interfaces do Core. Integrar pelos overloads existentes de `SmartSysApp`.
Concentrar a inicialização idempotente e o acesso ao dispositivo compartilhado
no adapter de plataforma responsável pelo chip. Usar os tipos de snapshot
vigentes e manter os acessos de consulta livres de I²C. Usar o exemplo apenas
para configuração, registro e apresentação das medições.

## 7. Dados e ownership

Tratar referências ao barramento, dispositivo e adapters como emprestadas,
com lifetime mantido pela aplicação conforme a especificação. Armazenar
configuração, snapshots e timestamps em memória. Persistência, migração,
banco e mudanças no contrato de serialização não se aplicam, pois a extensão
fornece medições aos consumidores existentes.

## 8. Falhas e observabilidade

Usar o logger existente do projeto para registrar categoria de falha e
contexto técnico suficiente para identificar o INA228. Distinguir falha
detectada de transporte de uma medição zero e verificar o resultado da
configuração. Propagar os estados e timestamps da especificação. Registrar
falha de registro do exemplo antes de usar qualquer referência devolvida.
Usar o padrão local de logging dos adapters Arduino.

## 9. Tecnologias e abstrações

Usar Arduino sobre ESP32, `TwoWire`, toolchain PlatformIO e o perfil C++17
de `configs/base_esp.ini`. Preservar as opções vigentes de compilação,
incluindo as restrições de exceções e RTTI. Manter a compatibilidade do
ciclo cooperativo. Suporte nativo a ESP-IDF e suporte a ESP8266 ficam fora
do recorte.

## 10. Build, testes e conformidade

Verificar o delta e executar os builds canônicos da implementação
`pio run -e esp32_dev` e
`pio run -e example_ina228_voltage_current_mcb_r1`. Conferir por inspeção os
limites das dependências e os filtros dos targets mínimos. Registrar
resultado, código de saída e consumo de memória informado pelo build.
Aplicar os meios e permissões de INA228 0.1. A versão não exige novos
artefatos automatizados de teste. Execução instrumentada e operações em
hardware dependem de ordem própria.

## 11. Precedentes oficiais

| Tipo | Fonte | Regra exemplificada e alcance |
|---|---|---|
| Dispositivo e adapters | `src/Platform/Arduino/Sensors/INA3221Device.h`, `INA3221Device.cpp` e os pares `INA3221VoltageSensor` e `INA3221CurrentSensor` | Um dispositivo compartilhado, adapters de plataforma, snapshots e logger. As semânticas de erro do driver INA3221 não definem as do INA228. |
| Registro público | `src/SmartSysApp.h`, overloads `addVoltageSensor` e `addCurrentSensor` para sensores externos | Registro por referência com ownership na aplicação. |
| Construção e exemplo | `library.json`, `src/ExecutableExampleRunner.cpp`, `configs/executable_examples.ini` e `examples/executable/ina3221_voltage_current/` | Declaração de dependência, seleção mutuamente exclusiva, environment MCB R1 e documentação. Valores elétricos seguem a especificação INA228. |

## 12. Evolução e exceções

Conter a extensão no padrão de integração existente. Submeter ao Arquiteto
mudanças de fronteira, novas abstrações transversais ou desvios deste
contrato. Uma exceção exige decisão humana com regra, motivo, alcance e
validade. Alteração material de contrato, escopo ou baseline exige nova
avaliação proporcional antes da implementação.

## 13. Informações sensíveis e versionamento

Usar somente exemplos sintéticos ou sanitizados em código, logs, documentos,
artefatos e metadados Git. Preservar os destinos locais ignorados
`private.ini`, `wifi_credentials.ini`, `configs/wifi_credentials.ini` e
`src/Config/WifiCredentials.generated.h`. O pré-build existente pode gerar
o header local ignorado. Conferir o delta e os commits antes do envio e
impedir que valores reais, arquivos privados ou artefatos de credenciais
sejam incluídos.

A exposição preexistente registrada no parecer AVANT está em outro
environment. A proposta não cobre esse environment, e os builds do
recorte não devem herdar seus valores nem reproduzi-los. O achado
histórico continua sujeito a disposição própria.

## 14. Aprovação e habilitação

A habilitação depende de avaliação válida do contrato aprovado e de
decisão humana registrada no estado operacional.
