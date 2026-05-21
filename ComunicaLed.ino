#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4

#define DATA_PIN 11
#define CLK_PIN 13
#define CS_PIN 12

#define BUZZER 1

MD_Parola display = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

// controle
bool animando = false;
String mensagem = "";

// estado dos botões
bool estadoAnterior[11];

void setup() {
  display.begin();
  display.setIntensity(5);
  display.displayClear();

  pinMode(BUZZER, OUTPUT);

  for (int i = 2; i <= 10; i++) {
    pinMode(i, INPUT_PULLUP);
    estadoAnterior[i] = HIGH;
  }
}

void loop() {

  for (int i = 2; i <= 10; i++) {
    bool estadoAtual = digitalRead(i);

    // detecta quando apertou (HIGH → LOW)
    if (estadoAnterior[i] == HIGH && estadoAtual == LOW && !animando) {

      digitalWrite(BUZZER, HIGH);
      delay(300);
      digitalWrite(BUZZER, LOW);

      switch(i) {
        case 2: mensagem = "Nao Entendi"; break;
        case 3: mensagem = "Preciso de Ajuda"; break;
        case 4: mensagem = "Posso ir ao banheiro"; break;
        case 5: mensagem = "Posso beber agua"; break;
        case 6: mensagem = "Gostei!"; break;
        case 7: mensagem = "Nao Gostei"; break;
        case 8: mensagem = "Estou com fome"; break;
        case 9: mensagem = "Por favor"; break;
        case 10: mensagem = "Obrigado"; break;
      }

      // inicia scroll
      display.displayClear();
      display.displayScroll(mensagem.c_str(), PA_LEFT, PA_SCROLL_LEFT, 50);

      animando = true;
    }

    estadoAnterior[i] = estadoAtual;
  }

  if (animando) {
    if (display.displayAnimate()) {
      animando = false;
    }
  }
}