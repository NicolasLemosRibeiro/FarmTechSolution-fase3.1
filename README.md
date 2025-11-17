# Sistema de Irrigação Inteligente - FarmTech Solutions

## Visão Geral

Este projeto implementa um sistema de irrigação inteligente utilizando o ESP32 para monitorar parâmetros do solo (fósforo, potássio, pH e umidade) e acionar automaticamente uma bomba d'água quando necessário. O sistema foi desenvolvido como parte da Fase 3, Capítulo 1 do projeto acadêmico da FIAP.

## Componentes do Sistema

O sistema é composto pelos seguintes componentes simulados no Wokwi:

| Componente | Tipo Real | Simulação | Função |
|------------|-----------|-----------|--------|
| ESP32 | Microcontrolador | ESP32 DevKit V1 | Unidade de controle central |
| Sensor de Fósforo (P) | Sensor químico | Push Button | Detecta presença/ausência de fósforo |
| Sensor de Potássio (K) | Sensor químico | Push Button | Detecta presença/ausência de potássio |
| Sensor de pH | Eletrodo de pH | LDR (Light Dependent Resistor) | Mede o nível de pH do solo (0-14) |
| Sensor de Umidade | Sensor de umidade do solo | DHT22 | Mede a umidade do solo em % |
| Bomba d'água | Bomba submersível | Módulo Relé | Aciona a irrigação quando necessário |
| Indicador de status | Implementação real | LED | Indica visualmente o status da irrigação |

## Diagrama do Circuito

O circuito foi implementado na plataforma Wokwi utilizando as ferramentas de simulação disponíveis.

![Diagrama do Circuito no Wokwi](/circuit.png)

## Lógica de Controle

A lógica de controle do sistema é baseada nas seguintes regras:

1. **Coleta de dados**: O sistema lê continuamente dados dos sensores (fósforo, potássio, pH e umidade).
2. **Análise**: Com base nos dados coletados, o algoritmo decide se a irrigação é necessária.
3. **Decisão de irrigação**: A irrigação é ativada quando:
   - A umidade do solo está abaixo de 40%, E
   - Existe deficiência de fósforo OU potássio no solo (simulado pelos botões pressionados)

```cpp
bool needWater = (humidity < 40.0) && (hasP || hasK);
```

4. **Acionamento da bomba**: Se necessário, o relé é acionado para ligar a bomba d'água.
5. **Registro de dados**: Os dados são continuamente enviados via serial em formato CSV para posterior processamento e armazenamento em banco de dados.

## Fluxo de Dados

Os dados coletados são enviados pela porta serial no formato CSV (Comma-Separated Values) com a seguinte estrutura:

```
P,K,pH,humidity
```

Onde:
- **P**: Booleano indicando presença de fósforo (1) ou ausência (0)
- **K**: Booleano indicando presença de potássio (1) ou ausência (0)
- **pH**: Valor de pH do solo (entre 0 e 14)
- **humidity**: Percentual de umidade do solo

## Implementação

O sistema foi implementado utilizando:
- PlatformIO como ambiente de desenvolvimento
- Framework Arduino para ESP32
- Biblioteca DHT para leitura do sensor de umidade
- Wokwi para simulação do circuito

### Principais Arquivos

- `src/main.cpp`: Código principal do sistema
- `platformio.ini`: Configuração do projeto PlatformIO
- `wokwi.toml`: Configuração da simulação Wokwi
- `diagram.json`: Definição do circuito no Wokwi

## Instruções de Uso

1. **Simulação no Wokwi**:
   - Abra o projeto no VS Code com extensão PlatformIO
   - Compile o projeto (`pio run`)
   - Inicie a simulação usando a extensão Wokwi no VS Code

2. **Visualizando os dados**:
   - Abra o monitor serial para visualizar os dados em formato CSV
   - A taxa de transmissão está configurada para 115200 bps

3. **Interação**:
   - Clique nos botões P e K para simular a presença de nutrientes
   - Ajuste o sensor LDR para simular diferentes níveis de pH
   - Modifique a configuração do DHT22 para simular diferentes níveis de umidade


## Licença

Este projeto é parte de um trabalho acadêmico e está disponível para fins educacionais.
