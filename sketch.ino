#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>


unsigned long ultimoPrint = 0;
int leituraA;
int leituraB;
int leituraC;

float coefA;
float coefB;
float coefC;

float ultimoA = 999;
float ultimoB = 999;
float ultimoC = 999;


bool estadoAnterior = HIGH;
unsigned long ultimoClique = 0;

#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST   4

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);
unsigned long ultimoFrame = 0;

float funcaoSen(float x) {
  return coefA * sin(coefB * x) + coefC;
}
float funcaoCos(float x) {
  return coefA * cos(coefB * x) + coefC;
}
float funcaoTan(float x) {

  float y = coefA * tan(coefB * x) + coefC;

  if (abs(y) > 100)
    return NAN;

  return y;
}
float funcaoLog(float x) {

  float valor = coefB * x;

  if (valor <= 0.01) {
    return NAN;
  }

  return coefA * log(valor) + coefC;
}
float funcaoAfim(float x) {
  return coefA * x + coefC;
}
float funcaoExp(float x) {
  float expo = coefB * x;

  if (expo > 10)
    expo = 10;

  if (expo < -10)
    expo = -10;

  return coefA * exp(expo) + coefC;
}
float funcaoQuadratica(float x) {
  return coefA * (coefB * x) * (coefB * x) + coefC;
}

enum Funcao {
  SENO,
  COSSENO,
  TANGENTE,
  LOGARITMO,
  EXPONENCIAL,
  AFIM,
  QUADRATICA
};
const char* nomeFuncao[] = {
  "SENO",
  "COSSENO",
  "TANGENTE",
  "LOGARITMO",
  "EXPONENCIAL",
  "AFIM",
  "QUADRATICA"
};

Funcao ultimaFuncao = SENO;

Funcao funcaoAtual = SENO;



void lerPotenciometros() {

  leituraA = analogRead(33);
  leituraB = analogRead(32);
  leituraC = analogRead(34);

  coefA = ((float)leituraA - 2048.0) / 204.8;
coefB = ((float)leituraB - 2048.0) / 1024.0;
  coefC = ((float)leituraC - 2048.0) / 204.8;
}
void lerBotao() {

  bool estadoAtual = digitalRead(5);

  if (estadoAnterior == HIGH &&
      estadoAtual == LOW &&
      millis() - ultimoClique > 200)
  {
    funcaoAtual = (Funcao)((funcaoAtual + 1) % 7);

    ultimoClique = millis();
  }

  estadoAnterior = estadoAtual;
}
void atualizarSerial() {

  if (millis() - ultimoPrint >= 100) {
    float y = calcularY(1.0);

    Serial.print("Y(1) = ");
    Serial.println(y, 2);
    Serial.print("Funcao: ");
    Serial.println(nomeFuncao[funcaoAtual]);

    Serial.print("A = ");
    Serial.print(coefA, 2);

    Serial.print(" | B = ");
    Serial.print(coefB, 2);

    Serial.print(" | C = ");
    Serial.println(coefC, 2);

    Serial.println();

    ultimoPrint = millis();
  }
}
float calcularY(float x)
{
  switch (funcaoAtual)
  {
    case SENO:
      return funcaoSen(x);

    case COSSENO:
      return funcaoCos(x);

    case TANGENTE:
      return funcaoTan(x);

    case LOGARITMO:
      return funcaoLog(x);

    case EXPONENCIAL:
      return funcaoExp(x);

    case AFIM:
      return funcaoAfim(x);

    case QUADRATICA:
      return funcaoQuadratica(x);
  }

  return 0;
}
void desenharEixos() {

  tft.drawLine(0, 120, 319, 120, ILI9341_WHITE);

  tft.drawLine(160, 0, 160, 239, ILI9341_WHITE);
}

void mostrarFormula() {

  tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);
  tft.setTextSize(2);

 
  tft.setCursor(5, 210);

  switch (funcaoAtual) {

    case SENO:
      tft.printf("%.1fsin(%.1fx)+%.1f",
                 coefA, coefB, coefC);
      break;

    case COSSENO:
      tft.printf("%.1fcos(%.1fx)+%.1f",
                 coefA, coefB, coefC);
      break;

    case TANGENTE:
      tft.printf("%.1ftan(%.1fx)+%.1f",
                 coefA, coefB, coefC);
      break;

    case LOGARITMO:
      tft.printf("%.1flog(%.1fx)+%.1f",
                 coefA, coefB, coefC);
      break;

    case EXPONENCIAL:
      tft.printf("%.1fe^(%.1fx)+%.1f",
                 coefA, coefB, coefC);
      break;

    case AFIM:
      tft.printf("%.1fx+%.1f",
                 coefA, coefC);
      break;

    case QUADRATICA:
      tft.printf("%.1f(%.1fx)^2+%.1f",
                 coefA, coefB, coefC);
      break;
  }
}
void desenharGrafico() {

mostrarFormula();
  bool primeiro = true;

  int ultimoX = 0;
  int ultimoY = 0;
float yMin = 999999;
float yMax = -999999;

for (int px = 0; px < 320; px += 2) {

  float x = (px - 160) / 20.0;
  float y = calcularY(x);

  if (isnan(y))
    continue;

  if (y < yMin)
    yMin = y;

  if (y > yMax)
    yMax = y;
}

float intervalo = yMax - yMin;
float maiorModulo = 1;

for (int px = 0; px < 320; px += 2) {

float x = (px - 160) / 40.0;
  float y = calcularY(x);

  if (isnan(y))
    continue;

  if (abs(y) > maiorModulo)
    maiorModulo = abs(y);
}
if (intervalo < 1)
  intervalo = 1;

float escalaY = 100.0 / maiorModulo;
  for (int px = 0; px < 320; px += 2) {

    float x = (px - 160) / 20.0;

    float y = calcularY(x);
    if (px % 40 == 0) {
  Serial.print("x=");
  Serial.print(x);
  Serial.print(" y=");
  Serial.println(y);
}

    if (isnan(y) || abs(y) > 1000) {
      primeiro = true;
      continue;
    }
int py = 120 - (y * escalaY);

    if (py < 0 || py >= 240) {
      primeiro = true;
      continue;
    }

    if (!primeiro) {
      tft.drawLine(
        ultimoX,
        ultimoY,
        px,
        py,
        ILI9341_GREEN
      );
    }

    ultimoX = px;
    ultimoY = py;

    primeiro = false;
  }
  tft.setCursor(5, 25);

  tft.setTextSize(2);

  tft.setCursor(5, 5);
  tft.setTextColor(ILI9341_YELLOW, ILI9341_BLACK);
  tft.println(nomeFuncao[funcaoAtual]);


}

void setup() {
  Serial.begin(115200);
  pinMode(5, INPUT_PULLUP);
  tft.begin();

  tft.setRotation(1);

tft.fillRect(80, 0, 240, 240, ILI9341_BLACK);

  desenharEixos();
  desenharGrafico();
  tft.setCursor(20, 20);


}

void loop() {

  lerPotenciometros();

  lerBotao();

  atualizarSerial();

  bool mudou =
    abs(coefA - ultimoA) > 0.1 ||
    abs(coefB - ultimoB) > 0.1 ||
    abs(coefC - ultimoC) > 0.1 ||
    funcaoAtual != ultimaFuncao;

  if (mudou) {

    tft.fillScreen(ILI9341_BLACK);

    desenharEixos();

    desenharGrafico();

    ultimoA = coefA;
    ultimoB = coefB;
    ultimoC = coefC;
    ultimaFuncao = funcaoAtual;
  }
}