#include<Arduino.h>
#include<WiFi.h>
#include<WebServer.h>
const char* nom_red="auto_explora";
const char* pase_red="explora21";
WebServer server(80);
unsigned long ultimo_cmd=0;
const unsigned long rebote_ms=50;
enum EstadoMovimiento{
  PARADO,
  AVANZA,
  ATRAS,
  IZQUIERDA,
  DERECHA
};
EstadoMovimiento estado=PARADO;
// ===== Pines L298N =====
// Motor A
const int S1 = 17;
const int S2 = 18;
const int ACA = 19;
// Motor B
const int S3 = 25;
const int S4 = 26;
const int ACB = 27;

// ===== Perifericos =====
const int FARO_I = 22;
const int FARO_D = 23;
const int CLAXON = 33;
//Prototipos
void inicio();
void avanza();
void izquierda();
void derecha();
void atras();
void para();
void apaga();
void server_avanza();
void server_izquierda();
void server_derecha();
void server_atras();
void server_para();
void mover(EstadoMovimiento nuevo);
void setup(){
  Serial.begin(115200);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(nom_red,pase_red);
  Serial.println("WiFi AP iniciado");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());
  server.on("/",inicio);
  server.on("/avanza",server_avanza);
  server.on("/izquierda",server_izquierda);
  server.on("/derecha",server_derecha);
  server.on("/atras",server_atras);
  server.on("/para",server_para);
  server.begin();
  Serial.println("Servidor listo");
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(ACA, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(S4, OUTPUT);
  pinMode(ACB, OUTPUT);
  pinMode(FARO_I, OUTPUT);
  pinMode(FARO_D, OUTPUT);
  pinMode(CLAXON, OUTPUT);
  apaga();
}
void inicio(){
  server.send(200, "text/html", R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
  body {
    background: #111;
    color: white;
    font-family: sans-serif;
    text-align: center;
  }
  h1 {
    margin-bottom: 20px;
  }
  .fila {
    display: flex;
    justify-content: center;
  }
  button {
    width: 120px;
    height: 120px;
    font-size: 18px;
    margin: 10px;
    border-radius: 20px;
    border: none;
    background: #ffcc00;
  }
  button:active {
    background: #ffaa00;
  }
</style>
</head>

<body>
<h1>AUTO_EXPLORA</h1>

<div class="fila">
  <button
    onmousedown="send('/avanza')"
    onmouseup="send('/para')"
    ontouchstart="send('/avanza')"
    ontouchend="send('/para')">
    A
  </button>
</div>

<div class="fila">
  <button
    onmousedown="send('/izquierda')"
    onmouseup="send('/para')"
    ontouchstart="send('/izquierda')"
    ontouchend="send('/para')">
    I
  </button>

  <button
    onmousedown="send('/derecha')"
    onmouseup="send('/para')"
    ontouchstart="send('/derecha')"
    ontouchend="send('/para')">
    D
  </button>
</div>

<div class="fila">
  <button
    onmousedown="send('/atras')"
    onmouseup="send('/para')"
    ontouchstart="send('/atras')"
    ontouchend="send('/para')">
    R
  </button>
</div>

<script>
function send(cmd) {
  fetch(cmd);
}
</script>

</body>
</html>
)rawliteral");
}
void server_avanza(){
  mover(AVANZA);
  server.send(200,"text/plain","OK");
}
void server_atras(){
  mover(ATRAS);
}
void server_izquierda(){
  mover(IZQUIERDA);
}
void server_derecha(){
  mover(DERECHA);
}
void server_para(){
  estado=PARADO;
  para();
  Serial.println("PARADO");
  server.send(200,"text/plain","OK");
}
void mover(EstadoMovimiento nuevo){
  unsigned long ahora=millis();
  if(ahora-ultimo_cmd<rebote_ms){
    server.send(200,"text/plain","IGNORADO");
    return;
  }
  ultimo_cmd=ahora;
  if(estado!=PARADO && nuevo!=estado){
    estado=PARADO;
    Serial.println("CONFLICTO->PARA");
    server.send(200,"text/plain","PARA");
    return;
  }
  estado=nuevo;
  switch(estado){
    case AVANZA: Serial.println("AVANZA"); avanza();break;
    case ATRAS: Serial.println("ATRAS"); atras(); break;
    case IZQUIERDA: Serial.println("IZQUIERDA"); izquierda();break;
    case DERECHA: Serial.println("DERECHA"); derecha();break;
    case PARADO: Serial.println("PARADO"); para();break;
  }
  server.send(200,"text/plain","OK");
}
void avanza(){
  digitalWrite(ACA,HIGH);
  digitalWrite(ACB,HIGH);
  digitalWrite(S1,HIGH);
  digitalWrite(S2,LOW);
  digitalWrite(S3,HIGH);
  digitalWrite(S4,LOW);
}
void izquierda(){
  digitalWrite(ACA,HIGH);
  digitalWrite(ACB,HIGH);
  digitalWrite(S1,HIGH);
  digitalWrite(S2,LOW);
  digitalWrite(S3,LOW);
  digitalWrite(S4,HIGH);
}
void derecha(){
  digitalWrite(ACA,HIGH);
  digitalWrite(ACB,HIGH);
  digitalWrite(S1,LOW);
  digitalWrite(S2,HIGH);
  digitalWrite(S3,LOW);
  digitalWrite(S4,HIGH);
}
void atras(){
  digitalWrite(ACA,HIGH);
  digitalWrite(ACB,HIGH);
  digitalWrite(S1,LOW);
  digitalWrite(S2,HIGH);
  digitalWrite(S3,LOW);
  digitalWrite(S4,HIGH);
}
void para(){
    digitalWrite(ACA,LOW);
    digitalWrite(ACB,LOW);

}
void apaga(){
  digitalWrite(S1, LOW);
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  digitalWrite(S4, LOW);
  digitalWrite(ACA, LOW);
  digitalWrite(ACB, LOW);
  digitalWrite(FARO_I,LOW);
  digitalWrite(FARO_D,LOW);
  digitalWrite(CLAXON,LOW);
}

void loop(){
  server.handleClient();
}