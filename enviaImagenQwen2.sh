#!/bin/bash

echo "Lendo e codigficando imagem em base64"
IMG_B64=$(base64 -w 0 esp32Ollama/data/image2.jpg)
echo "Enviando imagem, o primeiro envio pode demorar... "
echo ""
curl http://192.168.77.19:11434/api/generate -d "{
  \"model\": \"qwen2.5vl:7b\",
  \"prompt\": \"Identifique o objeto principal nesta imagem em no máximo 5 palavras.\",
  \"images\": [\"$IMG_B64\"],
  \"stream\": false,
  \"keep_alive\":\"60m\"
}"
echo ""
echo ""
echo "Dados do processamento"
ollama ps
echo ""
read -p "Pressione Enter para fechar..."
