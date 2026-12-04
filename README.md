![Microcontroller](https://img.shields.io/badge/Microcontroller-ESP32--S3-blue)
![OS](https://img.shields.io/badge/OS-Linux_Mint-87CF3E?logo=linuxmint&logoColor=white)
![AI Engine](https://img.shields.io/badge/Server-Ollama-orange?logo=ollama&logoColor=white)
![Model](https://img.shields.io/badge/Vision_Model-Qwen2.5--VL_7B-8A2BE2)
![Status](https://img.shields.io/badge/Status-Em_Desenvolvimento-yellow)
![License](https://img.shields.io/badge/License-MIT-green)

# ESP32-Ollama-Vision

Projeto de **Edge AI e Visão Computacional** utilizando microcontroladores ESP32 e o servidor Ollama, processando inferências multimodais com o modelo ***`qwen2.5vl:7b`*** via Wi-Fi local.

Na etapa atual, o ESP32 lê uma imagem armazenada em sua memória flash (`LittleFS`), converte os dados binários para Base64 e envia uma requisição `POST` para a API REST do Ollama (`/api/generate`). A resposta da Inteligência Artificial, juntamente com a latência da rede, é exibida no Monitor Serial.

## Status do Projeto

- [x] Leitura de imagens `.jpg` armazenadas nativamente no `LittleFS`
- [x] Conversão otimizada de imagem para Base64
- [x] Transmissão HTTP em rede local para o servidor Ollama
- [x] Decodificação do JSON e exibição do resultado no Monitor Serial
- [ ] Captura de imagens em tempo real via câmera
- [ ] Integração com display OLED/LCD via barramento SPI

## Arquitetura do Sistema

1. Imagens estáticas são armazenadas na partição de dados da memória flash do ESP32.
2. O firmware acessa o arquivo selecionado e converte seu conteúdo para uma string Base64.
3. O ESP32 monta um *payload* JSON e envia uma requisição HTTP `POST` para o endpoint local do Ollama.
4. O modelo de linguagem visual (`VLM`) processa a imagem e retorna uma descrição concisa.
5. O microcontrolador interpreta a resposta e exibe o *output* e a telemetria (tempo de processamento) no Monitor Serial.

## Hardware Utilizado

- Computador executando Linux Mint (Host do Ollama)
- Rede Wi-Fi local de 2.4 GHz
- ESP32-S3-WROOM-1 N16R8 (16MB Flash / 8MB PSRAM)
![ESP32-S3-WROOM-1 16R8](image/esp32-s3-wroom-1-16r8.jpg)

## Configuração do Servidor (Host)

Os comandos abaixo são destinados ao ambiente **Linux Mint / Ubuntu**.

### 1. Instalar o Ollama

Abra o terminal (`Ctrl + Alt + T`) e execute o script de instalação oficial:

```bash
curl -fsSL https://ollama.com/install.sh | sh
```

Valide a instalação e garanta que o serviço esteja rodando:

```bash
ollama --version
sudo systemctl enable --now ollama
```

### 2. Permitir acesso pela rede local

Por padrão, o Ollama escuta apenas em `localhost`. Para permitir que o ESP32 se conecte via IP, modifique as variáveis de ambiente do serviço:

```bash
sudo mkdir -p /etc/systemd/system/ollama.service.d
echo -e '[Service]\nEnvironment="OLLAMA_HOST=0.0.0.0:11434"' | sudo tee /etc/systemd/system/ollama.service.d/override.conf
```

Aplique as alterações e reinicie o daemon do Ollama:

```bash
sudo systemctl daemon-reload
sudo systemctl restart ollama
```

Em seguida, libere a porta 11434 no firewall (UFW) do Linux Mint:

```bash
sudo ufw allow 11434/tcp
```

### 3. Baixar o modelo de visão

Faça o pull do modelo utilizado no projeto:

```bash
ollama pull qwen2.5vl:7b
```

Confirme se o modelo foi baixado com sucesso:

```bash
ollama list
```

*Saída esperada:*
```text
NAME            SIZE
qwen2.5vl:7b    6.0 GB
```

### 4. Teste em Shell

Para garantir que a API está respondendo antes de programar o ESP32, utilize o script `enviaImagemQwen2.sh`. Lembre-se de dar permissão de execução:

```bash
chmod +x enviaImagemQwen2.sh
./enviaImagemQwen2.sh
```

*Saída de log esperada:*
```text
Lendo e codificando imagem em base64...
Enviando imagem, o primeiro envio pode demorar... 
```

*Retorno JSON:*
```json
{"model":"qwen2.5vl:7b","created_at":"2026-12-04T00:28:21.278Z","response":"Gato siamês com olhos azuis.","done":true}
```

*Telemetria:*
```text
NAME            ID              SIZE      PROCESSOR          CONTEXT    RUNNER      UNTIL               
qwen2.5vl:7b    5ced39dfa4ba    1.5 GB    86%/14% CPU/GPU    4096       llamacpp    59 minutes from now    

Pressione Enter para fechar...
```

## Configuração do ESP32

1. No Gerenciador de Bibliotecas da Arduino IDE (ou PlatformIO), instale a biblioteca **[ArduinoJson](https://arduinojson.org/)** (versão 7.x) desenvolvida por Benoit Blanchon.
2. Crie o arquivo `senhas_e_IP.h` dentro do diretório `esp32Ollama/` com as suas credenciais locais:

```cpp
const char* ssid = "NOME_DA_SUA_REDE";
const char* password = "SENHA_DA_SUA_REDE";
const char* ollamaUrl = "http://IP_DO_SEU_SERVIDOR:11434/api/generate";
```
> **Nota de Segurança:** O arquivo `senhas_e_IP.h` já está incluído no `.gitignore` para prevenir o vazamento de credenciais na nuvem.

3. Pela sua IDE, faça o upload do diretório `esp32Ollama/data/` para gerar a partição do `LittleFS` na memória do ESP32.
4. Compile e grave o firmware na placa.
5. Abra o Monitor Serial configurado para `115200` baud.

### Saída no Monitor Serial

Durante a inicialização e envio, o firmware exibirá a seguinte progressão:

```text
Conectando ao Wi-Fi.......
Wi-Fi conectado! IP: 192.168.77.30
Tamanho da imagem: 25277 bytes
Codificando em Base64...
RAM livre antes do envio: 221324 bytes
Enviando para o Ollama...

[Sucesso em 1941 ms]
Resposta do Ollama: Folha verde vibrante.
```
*(Dica de debug: Com a placa rodando, envie o caractere `r` pelo Monitor Serial para acionar um novo disparo imediatamente).*

## Resultados de Inferência

Abaixo estão os testes documentados utilizando o ESP32 operando como cliente remoto:

### Imagem 1
![Imagem 1](esp32Ollama/data/image1.jpg)
- **Latência de rede + inferência:** `1941 ms`
- **Retorno VLM:** "Folha verde vibrante."

### Imagem 2
![Imagem 2](esp32Ollama/data/image2.jpg)
- **Latência de rede + inferência:** `2437 ms`
- **Retorno VLM:** "Gato siamês com olhos azuis."

### Imagem 3
![Imagem 3](esp32Ollama/data/image3.jpg)
- **Latência de rede + inferência:** `2157 ms`
- **Retorno VLM:** "Chá em xícara decorada."

## Próximos Passos

A evolução da arquitetura foca na remoção das imagens estáticas da flash, migrando para processamento dinâmico:
- Integrar uma **câmera USB** à porta USB OTG do ESP32-S3.
- Decodificar o *feed* MJPEG na própria placa e exibir o *preview* em um display TFT/OLED colorido.
- Automatizar os envios para identificar e descrever o ambiente em tempo real.

## Licença

Este projeto está licenciado sob a [MIT License](LICENSE).