# ina228_voltage_current

Este exemplo usa a MCB R1 e um módulo INA228 5832 STEMMA QT/Qwiic com shunt
de 15 mΩ. Uma instância de `INA228Device` é compartilhada pelos adapters
`INA228VoltageSensor` e `INA228CurrentSensor`. A aplicação inicializa
`Wire`, possui os adapters e o dispositivo e registra as duas capabilities
em `SmartSysApp` antes de chamar `setup()`. O loop aciona `handle()` e
exibe os snapshots e seus estados no monitor serial a cada segundo.

## Montagem de bancada

Confira a pinagem, o shunt e os limites documentados do exemplar antes
de energizar. Alimente a lógica com 3,3 V. Para a montagem no lado positivo
da carga, ligue a fonte e a carga conforme a tabela.

| MCB R1 ou bancada | INA228 5832 |
|---|---|
| `ESP32_SDA` (GPIO 21) | SDA |
| `ESP32_SCL` (GPIO 22) | SCL |
| 3,3 V de lógica | VCC/VLogic |
| GND comum da MCB, do módulo e da fonte | GND |
| Positivo da fonte CC limitada | VIN+ e VBUS |
| Positivo da carga | VIN− |
| Negativo da carga | Negativo da fonte (GND comum) |

No 5832, confira se o jumper entre VIN+ e VBUS está fechado. Se estiver
aberto, conecte VBUS ao positivo da fonte para medir a tensão de entrada.
A corrente é positiva no sentido VIN+ → VIN−. Deixe o endereço do módulo
em `0x40` e use somente um dispositivo por endereço nesse barramento.

## Configuração

| Parâmetro | Valor |
|---|---|
| Faixa ADC do shunt | ±40,96 mV |
| Resistência do shunt | 0,015 Ω |
| Média e conversão | 16 amostras, 1052 µs para barramento e 1052 µs para shunt |
| Janela de publicação de tensão | 0 V inclusivo a 6 V exclusivo |
| Corrente absoluta máxima para publicação | 0,5 A |
| Deadband e mínimo reportável | 0,005 A e 0,010 A |
| Aquisição e apresentação | 500 ms por adapter e 1000 ms para avaliação e serial |

A faixa de shunt selecionada tem escala teórica de aproximadamente ±2,73 A
com 15 mΩ. Os valores de publicação tratam estados de software. Os limites
elétricos e térmicos reais dependem da placa adquirida, do shunt, dos
terminais e da instalação. Use uma fonte CC limitada a **5 V e 0,5 A**
no ensaio inicial.

## Build, upload e monitor

```sh
pio run -e example_ina228_voltage_current_mcb_r1
pio run -e example_ina228_voltage_current_mcb_r1 -t upload
pio device monitor -e example_ina228_voltage_current_mcb_r1
```

## Sequência de validação

1. Com a fonte desligada, confira o terra comum, a referência VBUS e a
   orientação VIN+/VIN−. Configure os limites de tensão e corrente da fonte.
2. Alimente a lógica e observe a identificação e a configuração no serial.
   Logo após o setup, os snapshots ficam em `NOT_READY` até a primeira
   aquisição. Falhas de registro ou I²C devem aparecer no diagnóstico.
3. Energize uma carga CC dentro do envelope inicial. Compare VBUS com um
   voltímetro e a corrente com um amperímetro em série. Registre configuração,
   valores e desvios. O estado de alimentação esperado é `NOT_MONITORED`.
4. Desligue a fonte antes de inverter os terminais do caminho de corrente
   VIN+/VIN− para conferir o sinal negativo. Mantenha a ligação de VBUS
   no positivo da fonte e confirme se o jumper do módulo permite essa
   ligação independente. Repita a medição com a mesma limitação de bancada.

As referências de pinagem e conversão são a
[ficha do módulo 5832](https://www.adafruit.com/product/5832) e o
[datasheet do INA228](https://www.ti.com/lit/ds/symlink/ina228.pdf).
