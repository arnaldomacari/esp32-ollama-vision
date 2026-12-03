#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>  // De Benoit Blanchon
#include <LittleFS.h>  
#include "base64.h"
#include "senhas_e_IP.h"    // Arquivo pessoal, não sobe para o github, veja o README.md




void enviarImagemParaOllama(const char* caminhoArquivo) {
    File img = LittleFS.open(caminhoArquivo, "r");
    if (!img) {
        Serial.println("Erro: arquivo nao encontrado!");
        return;
    }

    size_t tamanho = img.size();
    Serial.printf("Tamanho da imagem: %u bytes\n", tamanho);

    // Aloca buffer na RAM (usa PSRAM automaticamente se disponível)
    uint8_t* buffer = (uint8_t*)malloc(tamanho);
    if (!buffer) {
        Serial.println("Erro: RAM insuficiente para carregar a imagem!");
        img.close();
        return;
    }

    img.read(buffer, tamanho);
    img.close();

    // Converte para Base64 e libera o buffer bruto imediatamente
    Serial.println("Codificando em Base64...");
    String imagemBase64 = base64::encode(buffer, tamanho);
    free(buffer);

    Serial.printf("RAM livre antes do envio: %u bytes\n", ESP.getFreeHeap());

    HTTPClient http;
    http.begin(ollamaUrl);
    http.addHeader("Content-Type", "application/json");
    http.setTimeout(60000); // 30 segundos de margem

    // Monta o JSON direto em String para evitar duplicar a imagem na memória
    String payload = "{\"model\":\"qwen2.5vl:7b\",";
    payload += "\"prompt\":\"Identifique o objeto principal nesta imagem. Responda em portugues em no maximo 5 palavras.\",";
    payload += "\"images\":[\"" + imagemBase64 + "\"],";
    payload += "\"keep_alive\":\"60m\",";
    payload += "\"stream\":false}";

    imagemBase64 = ""; // Libera a String Base64 antes de transmitir

    Serial.println("Enviando para o Ollama...");
    unsigned long inicio = millis();
    int httpCode = http.POST(payload);
    payload = ""; // Libera o payload assim que o envio termina

    if (httpCode > 0) {
        String respostaJson = http.getString();
        unsigned long duracao = millis() - inicio;

        JsonDocument doc;
        DeserializationError erro = deserializeJson(doc, respostaJson);

        if (!erro) {
            const char* respostaIA = doc["response"];
            Serial.printf("\n[Sucesso em %lu ms]\n", duracao);
            Serial.print("Resposta do Ollama: ");
            Serial.println(respostaIA);
        } else {
            Serial.print("Erro ao ler JSON: ");
            Serial.println(erro.c_str());
        }
    } else {
        Serial.printf("Falha HTTP (%d): %s\n", httpCode, http.errorToString(httpCode).c_str());
    }

    http.end();
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    if (!LittleFS.begin(true)) {
        Serial.println("Erro ao montar LittleFS");
        return;
    }

    WiFi.begin(ssid, password);
    Serial.print("Conectando ao Wi-Fi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWi-Fi conectado! IP: " + WiFi.localIP().toString());

    // Executa o envio de validação logo na inicialização
    enviarImagemParaOllama("/image3.jpg");
}

void loop() {
    // Permite reenviar digitando 'r' no Monitor Serial
    if (Serial.available() && Serial.read() == 'r') {
        enviarImagemParaOllama("/image2.jpg");
    }
}