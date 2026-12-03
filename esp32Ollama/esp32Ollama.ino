#include <LittleFS.h>

void setup() {
    Serial.begin(115200);
    delay(1000);

    if (!LittleFS.begin(true)) {
        Serial.println("Erro ao montar LittleFS");
        return;
    }

    File img = LittleFS.open("/image1.jpg", "r");

    if (!img) {
        Serial.println("Erro: arquivo nao encontrado!");
        return;
    }

    Serial.print("Tamanho da imagem: ");
    Serial.print(img.size());
    Serial.println(" bytes");

    img.close();
}

void loop() {
    // Nada a fazer
}