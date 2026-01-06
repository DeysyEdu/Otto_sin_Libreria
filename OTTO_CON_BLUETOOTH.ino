#include <Servo.h>
#include <SoftwareSerial.h>
SoftwareSerial BT(A5, A4);  // RX, TX

Servo musloI;
Servo pieI;
Servo musloD;
Servo pieD;

// CENTROS
int centroMusloI = 95;
int centroPieI = 88;
int centroMusloD = 105;
int centroPieD = 74;

// AMPLITUDES
int amplitudMuslo = 27;
int amplitudPie = 25;

// SUAVIDAD
int suavidad = 3;  // antes era delay(suavidad)

// Variables de tiempo
unsigned long tiempoAnterior = 0;

// ===== Variables internas para for simulados =====
int indiceMuslo = 0;
int indicePie = 0;
int fase = 0;  // 0 = muslo izq, 1 = pie adelante, 2 = muslo vuelta, 3 = pie vuelve

// Comando recibido
char comando = 'S';  // S = stop, F = avanzar

void setup() {
  musloI.attach(A1);
  pieI.attach(A0);
  musloD.attach(A3);
  pieD.attach(A2);

  musloI.write(centroMusloI);
  pieI.write(centroPieI);
  musloD.write(centroMusloD);
  pieD.write(centroPieD);
  BT.begin(9600);  // Iniciar Bluetooth
}

void loop() {
  // Leer Bluetooth
  if (BT.available()) {
    char c = BT.read();
    if (c == 'F') comando = 'F';
    if (c == 'B') comando = 'B';
    if (c == 'S') comando = 'S';
    if (c == 'L') comando = 'L';
    if (c == 'R') comando = 'R';
  }

  // Ejecutar movimiento solo si comando es 'F'
  if (comando == 'F') {
    moverAdelanteMillis();
  } else if (comando == 'B') {
    moverAtrasMillis();
  } else if (comando == 'L') {
    girarIzquierdaMillis();
  } else if (comando == 'R') {
    girarDerechaMillis();
  } else {
    // Detener en posición central
    musloI.write(centroMusloI);
    musloD.write(centroMusloD);
    pieI.write(centroPieI);
    pieD.write(centroPieD);
  }
}

// ================= FUNCIONES =================
void moverAdelanteMillis() {
  unsigned long tiempoActual = millis();
  if (tiempoActual - tiempoAnterior < suavidad) return;  // esperar suavidad
  tiempoAnterior = tiempoActual;

  switch (fase) {
    case 0:  // Muslos suben (izquierda → derecha)
      musloI.write(centroMusloI - amplitudMuslo + indiceMuslo);
      musloD.write(centroMusloD - amplitudMuslo + indiceMuslo);
      indiceMuslo++;
      if (indiceMuslo > 2 * amplitudMuslo) {
        indiceMuslo = 0;
        fase = 1;
      }
      break;

    case 1:  // Pies avanzan
      pieI.write(centroPieI + indicePie);
      pieD.write(centroPieD + indicePie);
      indicePie++;
      if (indicePie > amplitudPie) {
        indicePie = 0;
        fase = 2;
      }
      break;

    case 2:  // Muslos vuelven (derecha → izquierda)
      musloI.write(centroMusloI + amplitudMuslo - indiceMuslo);
      musloD.write(centroMusloD + amplitudMuslo - indiceMuslo);
      indiceMuslo++;
      if (indiceMuslo > 2 * amplitudMuslo) {
        indiceMuslo = 0;
        fase = 3;
      }
      break;

    case 3:  // Pies vuelven al centro
      pieI.write(centroPieI + amplitudPie - indicePie);
      pieD.write(centroPieD - amplitudPie + indicePie);
      indicePie++;
      if (indicePie > amplitudPie) {
        indicePie = 0;
        fase = 0;
      }
      break;
  }
}

//mover atras
void moverAtrasMillis() {
  unsigned long tiempoActual = millis();
  if (tiempoActual - tiempoAnterior < suavidad) return;  // esperar suavidad
  tiempoAnterior = tiempoActual;

  switch (fase) {
    case 0:  // Muslos suben (izquierda → derecha)
      musloI.write(centroMusloI - amplitudMuslo + indiceMuslo);
      musloD.write(centroMusloD - amplitudMuslo + indiceMuslo);
      indiceMuslo++;
      if (indiceMuslo > 2 * amplitudMuslo) {
        indiceMuslo = 0;
        fase = 1;
      }
      break;

    case 1:  // Pies retroceden (invertido)
      pieI.write(110 - indicePie); //88
      pieD.write(86  - indicePie); //74
      indicePie++;
      if (indicePie > amplitudPie) {
        indicePie = 0;
        fase = 2;
      }
      break;

    case 2:  // Muslos vuelven (derecha → izquierda)
      musloI.write(centroMusloI + amplitudMuslo - indiceMuslo);
      musloD.write(centroMusloD + amplitudMuslo - indiceMuslo);
      indiceMuslo++;
      if (indiceMuslo > 2 * amplitudMuslo) {
        indiceMuslo = 0;
        fase = 3;
      }
      break;

    case 3:  // Pies vuelven al centro (invertido)
      pieI.write(centroPieI + amplitudPie - indicePie);
      pieD.write(centroPieD + amplitudPie - indicePie);
      indicePie++;
      if (indicePie > amplitudPie) {
        indicePie = 0;
        fase = 0;
      }
      break;
  }
}

// mover izquierda
void girarIzquierdaMillis() {
  unsigned long tiempoActual = millis();
  if (tiempoActual - tiempoAnterior < suavidad) return;
  tiempoAnterior = tiempoActual;

  switch (fase) {
    case 0:  // Muslos se mueven igual que avanzar
      musloI.write(centroMusloI - amplitudMuslo + indiceMuslo);
      musloD.write(centroMusloD - amplitudMuslo + indiceMuslo);
      indiceMuslo++;
      if (indiceMuslo > 2 * amplitudMuslo) {
        indiceMuslo = 0;
        fase = 1;
      }
      break;

    case 1:                                // Pies ajustados para girar a la izquierda
      pieI.write(centroPieI);              // Pie izquierdo casi fijo
      pieD.write(centroPieD + indicePie);  // Pie derecho avanza más → giro
      indicePie++;
      if (indicePie > amplitudPie) {
        indicePie = 0;
        fase = 2;
      }
      break;

    case 2:
      musloI.write(centroMusloI + amplitudMuslo - indiceMuslo);
      musloD.write(centroMusloD + amplitudMuslo - indiceMuslo);
      indiceMuslo++;
      if (indiceMuslo > 2 * amplitudMuslo) {
        indiceMuslo = 0;
        fase = 3;
      }
      break;

    case 3:  // Pies vuelven al centro para completar giro
      pieI.write(centroPieI);
      pieD.write(centroPieD - indicePie);
      indicePie++;
      if (indicePie > amplitudPie) {
        indicePie = 0;
        fase = 0;
      }
      break;
  }
}

// girar derecha
void girarDerechaMillis() {
  unsigned long tiempoActual = millis();
  if (tiempoActual - tiempoAnterior < suavidad) return;
  tiempoAnterior = tiempoActual;

  switch (fase) {
    case 0:  // Muslos igual que avanzar
      musloI.write(centroMusloI - amplitudMuslo + indiceMuslo);
      musloD.write(centroMusloD - amplitudMuslo + indiceMuslo);
      indiceMuslo++;
      if (indiceMuslo > 2 * amplitudMuslo) {
        indiceMuslo = 0;
        fase = 1;
      }
      break;

    case 1: 
    //ERA centroPieI EN VEZ DE 77   centroPieD EN VEZ DE 65// Pies ajustados para girar a la derecha
      pieI.write(77 + indicePie);  // Pie izquierdo avanza
      pieD.write(65);              // Pie derecho casi fijo
      indicePie++;
      if (indicePie > amplitudPie) {
        indicePie = 0;
        fase = 2;
      }
      break;

    case 2:
      musloI.write(centroMusloI + amplitudMuslo - indiceMuslo);
      musloD.write(centroMusloD + amplitudMuslo - indiceMuslo);
      indiceMuslo++;
      if (indiceMuslo > 2 * amplitudMuslo) {
        indiceMuslo = 0;
        fase = 3;
      }
      break;

    case 3:  // Pies vuelven al centro
      pieI.write(centroPieI - indicePie);
      pieD.write(centroPieD);
      indicePie++;
      if (indicePie > amplitudPie) {
        indicePie = 0;
        fase = 0;
      }
      break;
  }
}