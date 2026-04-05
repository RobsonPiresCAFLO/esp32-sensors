#include <WiFi.h>
#include <DHT.h>

// --- Mapeamento de Hardware ---
const int PIN_R = 32;       
const int PIN_G = 26;       
const int PIN_B = 25;       
const int PIN_S = 27;       
const int PIN_DHT = 13;     
const int PIN_TRIG = 12;    
const int PIN_ECHO = 14;    

// O LED Azul do RGB também é o indicador de WiFi
const int PIN_LED_WIFI = PIN_B; 

// --- Variáveis de Sistema ---
String ssid_atual = "MG54ROBSON";
String password_atual = "1234abcd";
bool mostrarTemp = false, mostrarUmid = false, mostrarDist = false, tentandoWifi = false;
unsigned long tempoLento = 0, tempoRapido = 0, delayPisca = 0;

#define DHTTYPE DHT22
DHT dht(PIN_DHT, DHTTYPE);


void wifi_clean() {
  Serial.println("\n[SISTEMA] Executando Limpeza Profunda (Deep Clean)...");
  WiFi.disconnect(true); // Apaga credenciais salvas na flash
  WiFi.mode(WIFI_OFF);   // Desliga o rádio fisicamente
  delay(1000);
  WiFi.mode(WIFI_STA);   // Reativa o modo Estação
  delay(500);
  Serial.println("[SISTEMA] Rádio reiniciado.");
}

// --- Função para imprimir o Menu ---
void exibirMenu() {
  Serial.println("\n========= MENU DE COMANDOS ESP32 =========");
  Serial.println("[ R0 / R1 ] - Desligar / Ligar LED Vermelho");
  Serial.println("[ G0 / G1 ] - Desligar / Ligar LED Verde");
  Serial.println("[ B0 / B1 ] - Desligar / Ligar LED Azul");
  Serial.println("[ S0 / S1 ] - Desligar / Ligar Buzzer (Som)");
  Serial.println("[ T0 / T1 ] - Monitorar Temperatura (DHT22)");
  Serial.println("[ U0 / U1 ] - Monitorar Umidade (DHT22)");
  Serial.println("[ D0 / D1 ] - Monitorar Distancia (HC-SR04)");
  Serial.println("[ W0 / W1 ] - Desconectar / Conectar WiFi");
  Serial.println("[ WW ]      - Configurar Novo SSID e Senha");
  Serial.println("[ WC ]      - Limpar Wifi");
  Serial.println("[ WP ]      - Printar Credenciais Atuais");
  Serial.println("[ MN ]      - Exibir este Menu novamente");
  Serial.println("==========================================\n");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_R, OUTPUT); pinMode(PIN_G, OUTPUT); pinMode(PIN_B, OUTPUT);
  pinMode(PIN_S, OUTPUT); pinMode(PIN_TRIG, OUTPUT); pinMode(PIN_ECHO, INPUT);

  // Iniciar LEDs apagados (Lógica Anodo Comum: HIGH = OFF)
  digitalWrite(PIN_R, HIGH); digitalWrite(PIN_G, HIGH); 
  digitalWrite(PIN_B, HIGH); digitalWrite(PIN_S, LOW);

  dht.begin();
  exibirMenu();
}

void loop() {
  // 1. Escuta Serial
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    processarComando(cmd);
  }

  // 2. Feedback Visual WiFi (Piscar)
  if (tentandoWifi) {
    if (WiFi.status() == WL_CONNECTED) {
      tentandoWifi = false;
      digitalWrite(PIN_LED_WIFI, LOW); // Fixo ligado (conector)
      Serial.println("\n[FEEDBACK] WiFi Conectado com Sucesso!");
      Serial.print("[INFO] Endereco IP: "); Serial.println(WiFi.localIP());
    } else if (millis() - delayPisca >= 400) {
      delayPisca = millis();
      digitalWrite(PIN_LED_WIFI, !digitalRead(PIN_LED_WIFI));
    }
  }

  // 3. Leituras de Sensores
  if (mostrarDist && (millis() - tempoRapido >= 250)) {
    tempoRapido = millis();
    digitalWrite(PIN_TRIG, LOW); delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH); delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);
    Serial.println(">> Distancia: " + String(pulseIn(PIN_ECHO, HIGH) * 0.034 / 2) + "cm");
  }

  if ((mostrarTemp || mostrarUmid) && (millis() - tempoLento >= 2000)) {
    tempoLento = millis();
    if (mostrarTemp) Serial.println(">> Temperatura: " + String(dht.readTemperature()) + "C");
    if (mostrarUmid) Serial.println(">> Umidade: " + String(dht.readHumidity()) + "%");
  }
}

void processarComando(String cmd) {
  cmd.trim();
  cmd.toUpperCase();
  if (cmd.length() == 0) return;

  // Comandos de Texto (Menu, WiFi Print, WiFi Write)
  if (cmd == "MN") { exibirMenu(); return; }
  
  if (cmd == "WP") {
    Serial.println("[FEEDBACK] Lendo credenciais...");
    Serial.println("SSID: [" + ssid_atual + "] | Senha: [" + password_atual + "]");
    return;
  }

  if (cmd == "WW") {
    Serial.println("[ENTRADA] Digite o SSID:");
    while (!Serial.available()); ssid_atual = Serial.readStringUntil('\n'); ssid_atual.trim();
    Serial.println("[ENTRADA] Digite a Senha:");
    while (!Serial.available()); password_atual = Serial.readStringUntil('\n'); password_atual.trim();
    Serial.println("[FEEDBACK] Credenciais alteradas com sucesso!");
    return;
  }

  // Comandos de Ação (Letra + Número)
  char acao = cmd[0];
  char valor = cmd[1];

  switch (acao) {
    case 'R': 
      digitalWrite(PIN_R, (valor == '1' ? LOW : HIGH)); 
      Serial.println(valor == '1' ? "[FEEDBACK] LED Vermelho LIGADO" : "[FEEDBACK] LED Vermelho DESLIGADO");
      break;
    case 'G': 
      digitalWrite(PIN_G, (valor == '1' ? LOW : HIGH)); 
      Serial.println(valor == '1' ? "[FEEDBACK] LED Verde LIGADO" : "[FEEDBACK] LED Verde DESLIGADO");
      break;
    case 'B': 
      digitalWrite(PIN_B, (valor == '1' ? LOW : HIGH)); 
      Serial.println(valor == '1' ? "[FEEDBACK] LED Azul LIGADO" : "[FEEDBACK] LED Azul DESLIGADO");
      break;
    case 'S': 
      digitalWrite(PIN_S, (valor == '1' ? HIGH : LOW)); 
      Serial.println(valor == '1' ? "[FEEDBACK] Buzzer (Som) LIGADO" : "[FEEDBACK] Buzzer (Som) DESLIGADO");
      break;
    case 'T': 
      mostrarTemp = (valor == '1'); 
      Serial.println(valor == '1' ? "[FEEDBACK] Monitor de Temperatura ATIVADO" : "[FEEDBACK] Monitor de Temperatura DESATIVADO");
      break;
    case 'U': 
      mostrarUmid = (valor == '1'); 
      Serial.println(valor == '1' ? "[FEEDBACK] Monitor de Umidade ATIVADO" : "[FEEDBACK] Monitor de Umidade DESATIVADO");
      break;
    case 'D': 
      mostrarDist = (valor == '1'); 
      Serial.println(valor == '1' ? "[FEEDBACK] Monitor de Distancia ATIVADO" : "[FEEDBACK] Monitor de Distancia DESATIVADO");
      break;
    case 'W':
      if (valor == '1') {
        Serial.println("[FEEDBACK] Tentando conectar ao WiFi...");

        WiFi.begin(ssid_atual.c_str(), password_atual.c_str());
        tentandoWifi = true;        
      } else if (valor == 'C') {
          wifi_clean();
      } else {
        WiFi.disconnect(true); tentandoWifi = false;
        digitalWrite(PIN_LED_WIFI, HIGH);
        Serial.println("[FEEDBACK] WiFi DESCONECTADO.");
      }
      break;
    default:
      Serial.println("[ERRO] Comando '" + cmd + "' nao reconhecido. Digite MN para ajuda.");
      break;
  }
}