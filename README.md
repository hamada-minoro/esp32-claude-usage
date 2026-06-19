# Claude Monitor — Firmware ESP32

Firmware em C++ (PlatformIO + Arduino Framework) que conecta no Wi-Fi, consulta a [Claude Usage API](../api/README.md) a cada 120 segundos e exibe o consumo no LCD1602 I2C. Troca de telas por botão físico. Portal Wi-Fi de configuração pelo celular no primeiro boot.

O countdown da tela de Sessão é calculado **localmente no ESP32** (com segundos, atualizando a cada 1s) a partir do `resetAtEpoch` enviado pela API — não depende de uma nova consulta HTTP para "andar". A barra de progresso usa o bloco sólido nativo do LCD (`0xFF`) em vez do caractere `#` literal.

> Compilado e validado com `pio run` (build SUCCESS, RAM 14.6%, Flash 74.6%). Os testes **físicos** (LCD, botão, Wi-Fi real) são responsabilidade sua — veja o checklist ao final.

## Ligações (wiring)

| LCD1602 I2C | ESP32 |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

| Botão | ESP32 |
|---|---|
| Um terminal | GPIO 14 |
| Outro terminal | GND |

O botão usa `INPUT_PULLUP` — não precisa de resistor externo.

> Endereço I2C padrão usado no código: `0x27`. Se o LCD não acender/exibir nada, rode um scanner I2C (veja seção de troubleshooting) e ajuste `LCD_I2C_ADDR` em [`src/config.h`](src/config.h) (outro valor comum é `0x3F`).

## Ambiente no Zorin OS / Linux

Garanta permissão na porta serial:

```bash
sudo usermod -aG dialout $USER
```

Reinicie a sessão (logout/login) depois desse comando.

Descobrir a porta do ESP32 conectado via USB:

```bash
ls /dev/ttyUSB*
# ou
ls /dev/ttyACM*
```

## Instalar o PlatformIO

Recomendado via extensão "PlatformIO IDE" no VS Code. Alternativa via CLI:

```bash
pip install --user --break-system-packages -U platformio
```

## Compilar

```bash
cd firmware
pio run
```

Saída esperada: `[SUCCESS]` com o resumo de uso de RAM/Flash.

## Upload (com o ESP32 conectado via USB)

```bash
pio run --target upload
```

Se a porta não for detectada automaticamente:

```bash
pio run --target upload --upload-port /dev/ttyUSB0
```

## Monitor Serial

```bash
pio device monitor
```

Use `Ctrl+C` para sair.

## Primeiro boot — configurar Wi-Fi e API pelo celular

1. Ligue o ESP32. Se não houver configuração salva, o LCD mostra:

   ```txt
   CONFIG WIFI
   192.168.4.1
   ```

2. No celular, conecte na rede Wi-Fi:

   ```txt
   SSID: ClaudeMonitor-Setup
   Senha: claude123
   ```

3. Abra no navegador do celular:

   ```txt
   http://192.168.4.1
   ```

4. Preencha:
   - SSID do Wi-Fi de casa
   - Senha do Wi-Fi de casa
   - URL da API, por exemplo: `http://192.168.3.12:3333`
   - Chave da API (`x-device-key`) — o mesmo valor de `DEVICE_API_KEY` configurado no `.env` da API

   > Descubra o IP da máquina rodando a API com `hostname -I` (veja o [README da API](../api/README.md)). A chave é **obrigatória**: sem ela (ou com valor errado), a API responde `401` e a tela de Status mostra `API ERRO`.

5. Toque em "Salvar". O ESP32 reinicia e tenta conectar na rede de casa.

> Os 4 campos (SSID, senha, URL da API e chave) são obrigatórios para o ESP32 considerar a configuração completa. Se faltar algum, o portal de configuração abre de novo no próximo boot.

## Botão físico

```txt
Clique curto  → próxima tela (Sessão → Semana → Reset → Status → Sessão)
Clique longo (5s) → limpa configuração salva e volta ao modo portal de configuração
```

Debounce de 250ms já implementado em [`src/button.cpp`](src/button.cpp).

## Telas

```txt
1. Sessão     SS [bloco]72%  /  RST 01:34:07
2. Semana     SM [bloco]41%  /  RST 3D08H
3. Reset      SS RST 01:34:07 /  SM RST 3D08H
4. Status     WIFI OK        /  API OK
```

A barra de progresso e os percentuais vêm prontos no campo `display` do JSON da API — o firmware só troca cada `#` pelo bloco sólido nativo do LCD (byte `0xFF` do charset HD44780, padrão na grande maioria dos módulos LCD1602 com PCF8574).

O countdown da sessão (`RST HH:MM:SS`) é a exceção: o firmware recebe o epoch bruto (`session.resetAtEpoch` e `serverEpoch`) e recalcula localmente a cada segundo, sem precisar de uma nova consulta HTTP. Isso dá o efeito de relógio "vivo" mesmo com a API sendo consultada só a cada 120s.

## Estrutura

```txt
firmware/
├── platformio.ini
└── src/
    ├── main.cpp        # setup/loop, orquestra os módulos
    ├── config.h/.cpp   # pinos, constantes, DeviceConfig, Preferences
    ├── display.h/.cpp  # LiquidCrystal_I2C, renderização das 4 telas
    ├── button.h/.cpp   # leitura com debounce e clique longo
    ├── api_client.h/.cpp  # HTTPClient + ArduinoJson, consulta /usage
    └── portal.h/.cpp   # AP + WebServer, página de configuração
```

## Checklist de teste manual

Marque conforme for validando no hardware físico:

```txt
[ ] ESP32 liga.
[ ] LCD acende e mostra "CLAUDE MONITOR / LCD OK" no boot.
[ ] Sem configuração salva, LCD mostra "CONFIG WIFI / 192.168.4.1".
[ ] Rede ClaudeMonitor-Setup aparece no celular.
[ ] Página de configuração abre em http://192.168.4.1.
[ ] Wi-Fi, URL da API e chave da API são salvos ao clicar em "Salvar".
[ ] ESP32 reinicia sozinho após salvar.
[ ] ESP32 conecta na rede Wi-Fi de casa.
[ ] Tela de Sessão mostra percentual e barra corretos (compare com curl).
[ ] Tela de Semana mostra percentual e barra corretos.
[ ] Tela de Reset mostra os dois countdowns.
[ ] Tela de Status mostra "WIFI OK" e "API OK".
[ ] Clique curto no botão troca de tela corretamente.
[ ] Clique longo (5s) limpa configuração e volta ao portal.
[ ] Sistema continua funcionando após 5 minutos ligado.
[ ] Sistema reconecta corretamente após reiniciar.
[ ] Desligar a API faz a tela Status mostrar "API ERRO".
[ ] Desligar o Wi-Fi do roteador faz a tela Status mostrar "WIFI ERRO".
[ ] Chave da API errada/vazia faz a tela Status mostrar "API ERRO" (401 da API).
```

## Troubleshooting

| Problema | Causa provável |
|---|---|
| LCD não mostra nada | Endereço I2C errado (tente `0x3F`) ou contraste do módulo |
| Texto cortado/zoado | Confirme que a API está formatando linhas com até 16 colunas |
| Botão troca várias telas de uma vez | Debounce insuficiente — confirme fiação no GND |
| ESP32 não conecta no Wi-Fi | Senha errada ou sinal fraco — confirme no Serial Monitor |
| ESP32 não acessa a API | IP errado, porta fechada, ou API escutando só em `localhost` (deve ser `0.0.0.0`) |
| JSON não parseia | Payload da API mudou — confira contrato em `GET /usage` via curl |
| API retorna 401 / tela mostra "API ERRO" mesmo com Wi-Fi OK | Chave digitada no portal não bate com `DEVICE_API_KEY` do `.env` da API — refaça a configuração (clique longo no botão) |

Para reportar um problema, envie: comportamento esperado, comportamento atual, foto do display (se possível), log do Serial Monitor e resposta do `curl http://IP:3333/usage`.

### Scanner I2C (se o LCD não responder)

```cpp
#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(115200);
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("Dispositivo encontrado em 0x");
      Serial.println(addr, HEX);
    }
  }
}

void loop() {}
```
