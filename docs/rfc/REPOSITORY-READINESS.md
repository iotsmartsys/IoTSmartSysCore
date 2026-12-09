# Repository Readiness — IoTSmartSysCore

**Classe da fonte:** Operacional

**Estado:** `AVIR-INTERPRETER` e `INA228-SENSORS` Ready e habilitados nos escopos registrados. `INA228-POWER` Ready e habilitado.

**Repositório:** `iotsmartsys/IoTSmartSysCore`

**Contrato e revisão AVANT:** [REPOSITORY-ENGINEERING-CONTRACT.md](REPOSITORY-ENGINEERING-CONTRACT.md),
0.1, aprovado por Marcelo Miranda em `AVIR-ENG-DEC-001`

**Avaliação vigente AVANT:** [avaliação AVANT 0.1](../reports/repository-readiness/2026-10-21T025824Z-0.1-1828a725-6b44-4573-8353-3df2fc27cf2f-repository-readiness.md)

**Decisão humana de habilitação:** `AVIR-ENG-DEC-002`, Marcelo Miranda,
Arquiteto, confirmação nesta sessão registrada em 2026-10-21T03:03:35Z:
"Confirmo a habilitação de AVIR-INTERPRETER conforme contrato v0.1 e avaliação
apresentada, sem estender a outros escopos."

## Escopos

| Escopo e dependências materiais | Estado da avaliação | Bloqueadores ou limites | Decisão humana e alcance |
|---|---|---|---|
| `AVIR-INTERPRETER`: interpreter AVANT, constantes, enum, interfaces preservadas, documentação e build `esp32_dev`, conforme especificação 0.1 | Ready | Sem bloqueador técnico identificado | Habilitado por Marcelo Miranda em `AVIR-ENG-DEC-002`, somente neste alcance. |
| `INA228-SENSORS`: dispositivo, adapters, dependências, builds e exemplo MCB R1 para INA228 0.1 | Ready | Contrato 0.1 aprovado em `INA228-ENG-DEC-001`. [Avaliação vigente](../reports/repository-readiness/2026-12-09T002941Z-0.1-307caa09-0ec4-423a-b641-6d3a78728dee-repository-readiness.md) | Habilitado em `INA228-ENG-DEC-002`. |
| `INA228-POWER`: adapter e integração pública de potência da versão 0.2 | Ready | [Adendo aprovado](REPOSITORY-ENGINEERING-CONTRACT-INA228-POWER.md) em `INA228-PWR-ENG-DEC-001`. [Avaliação vigente](../reports/repository-readiness/2026-12-09T172805Z-0.2-52f9812b-0f67-4f11-b316-8da1e347e88c-repository-readiness.md) | Habilitado em `INA228-PWR-ENG-DEC-002`. |
| Demais funcionalidades, platforms, environments e serviços | Não avaliados / não habilitados | Fora do contrato; não extrapolar o resultado AVANT | Nenhuma habilitação concedida. |

Não se declara `Ready` global do IoTSmartSysCore. O resultado técnico do recorte
não substitui sua habilitação humana nem a ordem explícita para implementar
uma versão com análise funcional `Ready`.

O contrato aprovado, a avaliação válida e a habilitação de AVANT estão registrados.
As recusas anteriores por ausência de qualificação permanecem históricas; essa
condição de entrada foi suprida sem dispensa e sem alterar a análise funcional.
Esta entrega é documental e não inicia a implementação.

## Qualificação do recorte INA228

O [contrato de engenharia 0.1](REPOSITORY-ENGINEERING-CONTRACT-INA228.md) foi aprovado
em `INA228-ENG-DEC-001`. A
[avaliação do contrato aprovado](../reports/repository-readiness/2026-12-09T002941Z-0.1-307caa09-0ec4-423a-b641-6d3a78728dee-repository-readiness.md)
classificou o recorte como `Ready` na baseline
`c3a7048a572f548fabd5658d11620e9254a37aa3`.
Em 08/12/2026, Marcelo Miranda, Arquiteto, confirmou a habilitação desse
recorte conforme contrato 0.1 e avaliação vigente (`INA228-ENG-DEC-002`).

## Habilitação do delta de potência INA228

Em 09/12/2026, Marcelo Miranda, Arquiteto, confirmou a habilitação de
`INA228-POWER` conforme o adendo 0.1 aprovado e a avaliação `Ready`
(`INA228-PWR-ENG-DEC-002`).

## Validade e reavaliação do recorte AVANT

Baseline técnica: `b72778c7e07819a0d212d8237cbd35078a03e161`.
Contrato aprovado: versão 0.1, identificado também por hash na avaliação.
Especificação: `IOTSSC-AVANT-LS963231305-IR-COMMAND@0.1`.

Nova avaliação é exigida após mudança material de contrato, comportamento,
interfaces, dependências, build ou alcance. Aprovação revogada ou evidência
superada suspende a habilitação aplicável. A simples execução de uma tarefa
conforme não exige repetir aprovação vigente.

A qualificação é específica do recorte e não reclassifica achados fora dele,
incluindo a exposição preexistente de credenciais em outro environment.
Nenhuma operação de hardware, teste, release, merge ou deploy é habilitada por
este documento. Relatórios anteriores são históricos e não devem ser alterados.
