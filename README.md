# esp32-ollama-vision

Projeto de reconhecimento visual com ESP32 e Ollama, usando Wi-Fi local e modelos de visão como o `qwen2.5vl:7b`.

O ESP32 envia uma imagem armazenada no `LittleFS`, codificada em Base64, para a API `/api/generate` do Ollama. A resposta da inteligência artificial é exibida no Monitor Serial.

## Status do Projeto

- [x] Leitura de imagens `.jpg` armazenadas no `LittleFS`
- [x] Conversão da imagem para Base64
- [x] Envio para o Ollama pela rede local
- [x] Exibição da resposta no Monitor Serial
- [ ] Captura de imagem pela câmera
- [ ] Integração com display OLED/LCD

## Arquitetura

1. A imagem é armazenada na memória flash do ESP32.
2. O firmware lê o arquivo e converte seu conteúdo para Base64.
3. O ESP32 envia uma requisição HTTP `POST` para o Ollama.
4. O modelo analisa a imagem e retorna uma descrição curta.
5. A resposta e o tempo de processamento são exibidos no Monitor Serial.

## Hardware

- ESP32-S3-WROOM-1 16R8
- Rede Wi-Fi local
- Computador Linux com Ollama
- Imagens `.jpg` armazenadas no `LittleFS`

![ESP32-S3-WROOM-1 16R8](image/esp32-s3-wroom-1-16r8.jpg)

## Configuração do Servidor

Os exemplos abaixo consideram Linux Mint.

### 1. Instalar o Ollama

Abra o terminal com `Ctrl + Alt + T` e execute:

```bash
curl -fsSL https://ollama.com/install.sh | sh
```

Confirme a instalação e habilite o serviço:

```bash
ollama --version
sudo systemctl enable --now ollama
```

### 2. Permitir acesso pela rede local

Abra a configuração do serviço:

```bash
sudo systemctl edit ollama.service
```

Adicione o conteúdo abaixo no arquivo:

```ini
[Service]
Environment="OLLAMA_HOST=0.0.0.0:11434"
```

Salve o arquivo e reinicie o Ollama:

```bash
sudo systemctl daemon-reload
sudo systemctl restart ollama
```

### 3. Baixar o modelo de visão

```bash
ollama pull qwen2.5vl:7b
```

Confira os modelos instalados:

```bash
ollama list
```

Saída esperada:

```text
NAME            SIZE
qwen2.5vl:7b    6.0 GB
```

## Configuração do ESP32

1. Instale a biblioteca [ArduinoJson](https://arduinojson.org/).
2. Configure o nome da placa ESP32 no Arduino IDE.
3. Crie o arquivo `esp32Ollama/senhas_e_IP.h` com as configurações locais:

```cpp
const char* ssid = "NOME_DA_REDE";
const char* password = "SENHA_DA_REDE";
const char* ollamaUrl = "http://IP_DO_SERVIDOR:11434/api/generate";
```

O arquivo `senhas_e_IP.h` já está incluído no `.gitignore` e não deve ser enviado ao repositório.

4. Copie as imagens de `esp32Ollama/data/` para o `LittleFS` do ESP32.
5. Compile e envie o firmware.
6. Abra o Monitor Serial em `115200` baud.

### Saída esperada no Monitor Serial

```text
Conectando ao Wi-Fi
Wi-Fi conectado! IP: 192.168.77.30
Tamanho da imagem: 25277 bytes
Codificando em Base64...
RAM livre antes do envio: 221324 bytes
Enviando para o Ollama...
[Sucesso em 1941 ms]
Resposta do Ollama: Folha verde vibrante
```

Durante a execução, digite `r` no Monitor Serial para enviar outra imagem configurada no firmware.

## Resultados

### Imagem 1

![Imagem 1](esp32Ollama/data/image1.jpg)

- Tempo: `1941 ms`
- Resposta: **Folha verde vibrante**

### Imagem 2

![Imagem 2](esp32Ollama/data/image2.jpg)

- Tempo: `2437 ms`
- Resposta: **Gato siamês com olhos azuis**

### Imagem 3

![Imagem 3](esp32Ollama/data/image3.jpg)

- Tempo: `2157 ms`
- Resposta: **Chá em xícara decorada**

## Licença

Este projeto está licenciado sob a [MIT License](LICENSE).

