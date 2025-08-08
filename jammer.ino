#include "RF24.h"
#include "esp_wifi.h"

// --- Pinos de Conexão ---
#define PIN_CE  4
#define PIN_CSN 5
#define LED_BUILTIN 2 

RF24 radio(PIN_CE, PIN_CSN);
SPIClass *vspi = nullptr;

// --- Variáveis de Controle da Varredura ---
byte channel = 45; 
int direction = 0; 

void setup(void) {
  
  pinMode(LED_BUILTIN, OUTPUT);

  // Desativa o Wi-Fi para reduzir interferência e consumo
  esp_wifi_stop();
  esp_wifi_deinit();

  Serial.begin(115200);
  Serial.println("Iniciando o transmissor NRF24L01...");

  vspi = new SPIClass(VSPI);
  vspi->begin();

  if (radio.begin(vspi)) {
    delay(200);
    radio.setAutoAck(false);
    radio.stopListening();
    radio.setRetries(0, 0);
    radio.setPayloadSize(5);
    radio.setAddressWidth(3);
    radio.setPALevel(RF24_PA_MAX, true);
    radio.setDataRate(RF24_2MBPS);
    radio.setCRCLength(RF24_CRC_DISABLED);

    Serial.println("Radio iniciado com sucesso. Iniciando varredura de frequência...");
    radio.printPrettyDetails();
    
  } else {
    Serial.println("Falha ao iniciar o radio. Verifique as conexões!");
    // Se falhar, pisca o LED rapidamente como um sinal de erro
    while (1) {
      digitalWrite(LED_BUILTIN, HIGH); delay(100);
      digitalWrite(LED_BUILTIN, LOW); delay(100);
    }
  }
}

void loop(void) {
  // Lógica de varredura 
  if (direction == 0) {
    channel += 2;
  } else {
    channel -= 2;
  }

  if ((channel > 79) && (direction == 0)) {
    direction = 1;
  } 
  else if ((channel < 2) && (direction == 1)) {
    direction = 0;
  }

  // Inicia a transmissão no novo canal
  radio.startConstCarrier(RF24_PA_MAX, channel);

  // Imprime no Serial (será ignorado na tomada, mas útil no PC)
  Serial.print("Transmitindo em frequência do canal: ");
  Serial.println(channel);

  
  // Acende o LED rapidamente para mostrar que o canal mudou.
  digitalWrite(LED_BUILTIN, HIGH);
  delay(20); 
  digitalWrite(LED_BUILTIN, LOW);

  // Espera um pouco antes de ir para o próximo canal
  delay(80); 
}