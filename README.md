# Proyecto P4P01

## Integrantes
- Ayleen Sterpin
- Benjamín Contreras
- Elías Salum
- Lucas Caballero

## Equipo docente

| **Profesor** | Harold Valenzuela |
| :--- | :--- |
| **Auxiliares** | Benjamín Bou <br> Emilia Gutiérrez |
| **Ayudantes** | Fernanda Echeverría<br>Hernán Reyes<br>Joaquín Zúñiga |

## Índice
1. [Introducción](#introducción)
2. [Objetivos](#objetivos)
3. [Listado de Materiales](#listado_de_materiales)
4. [Diseño y Archivos CAD](#diseño_3d)
5. [Diagrama Eléctrico y Esquemático](#esquematico)
6. [Código](#codigo)
7. [Manual de Armado](#manual_de_armado)

## 1. Introducción<a name="introducción"></a>

Un robot auto-balancín es un péndulo invertido sobre dos ruedas: por sí solo cae, y solo se mantiene en equilibrio si un controlador corrige de forma continua su inclinación. Este tipo de sistema es un problema clásico de control, ya que es inestable en lazo abierto y exige una respuesta rápida del sensor, el controlador y los actuadores.

Este repositorio contiene toda la información necesaria para replicar el **Mini Robot Auto-Balancín P4P01**, desarrollado por el Grupo 3 del curso ME4250 (2026-2) de la Facultad de Ciencias Físicas y Matemáticas de la Universidad de Chile (Lucas Caballero, Benjamín Contreras, Elías Salum y Ayleen Sterpin). El robot está inspirado en un Minion y es controlado por un Arduino UNO mediante un algoritmo PID.

Metodológicamente, se desarrolló una estructura modular de dos pisos en MDF e impresión 3D, que integra dos motorreductores TT, un driver L298N y una IMU MPU-6050, con una sintonización del PID basada en el método de Ziegler-Nichols. Como resultado, se obtuvo un prototipo operativo de 451,8 g con sensado angular en tiempo real. El offset del sensor y el ajuste experimental de las ganancias del PID fueron el mayor desafío para sostener el equilibrio.

El repositorio incluye:

- Modelos 3D del sistema y sus componentes.
- Esquemáticos de conexiones eléctricas y electrónicas.
- Manual de armado y puesta en marcha.
- Listado completo de piezas y materiales necesarios.


## 2. Objetivos<a name="objetivos"></a>
### Objetivo general

Diseñar, fabricar y controlar un mini robot auto-balancín que se mantenga en equilibrio mediante un controlador PID.

### Objetivos específicos

- Diseñar y modelar en CAD la estructura del robot.
- Seleccionar y justificar técnicamente los motores, el driver y el sensor de inclinación.
- Construir e integrar el prototipo físico (Arduino UNO, L298N, MPU-6050 y baterías).
- Programar y calibrar la IMU para medir el ángulo de inclinación.
- Estimar las constantes del PID con Ziegler-Nichols y ajustarlas por tanteo.


## 3. Listado de Materiales<a name="listado_de_materiales"></a>

A continuación se detalla el inventario de componentes electrónicos, actuadores y elementos estructurales empleados en la fabricación y ensamblaje del robot autobalancín.

### 3.1 Electrónica y Actuadores

| Cantidad | Componente | Función en el Sistema |
| :---: | :--- | :--- |
| 1 | **Arduino UNO** | Unidad de procesamiento encargada de ejecutar el filtro complementario y el lazo de control PID. |
| 1 | **Sensor MPU-6050** | Unidad de medición inercial (IMU) de 6 ejes para estimar el ángulo y la velocidad angular de inclinación. |
| 1 | **Driver L298N** | Módulo puente H que gestiona la potencia, el sentido de giro y la velocidad (vía PWM) de los motores. |
| 2 | **Motores DC tipo TT (6V)** | Actuadores encargados de generar el torque necesario para corregir la inclinación y mantener el equilibrio. |
| 2 | **Baterías de Litio** | Suministro de energía principal para la etapa de potencia y la lógica de control. |
| 1 | **Interruptor basculante** | Corte y habilitación manual de la alimentación eléctrica del circuito. |
| Varios | **Cables Jumpers** | Interconexión de señales de control, comunicación I2C y líneas de alimentación (M-M, H-H, M-H). |

---

### 3.2 Estructura y Hardware Mecánico

| Cantidad | Material / Pieza | Descripción de Manufactura |
| :---: | :--- | :--- |
| 2 | **Ruedas** | Ruedas acopladas a los ejes de los motores DC para la tracción sobre la superficie. |
| Varios | **Tornillos M3** | Fijación mecánica de la estructura, soporte de motores y montaje de placas electrónicas. |
| Varios | **Tuercas de seguridad M3** | Aseguramiento de los tornillos M3 para lograr un apriete firme en los ensambles y evitar aflojamientos por vibración. |
| 19x80 [mm] | **Cinta doble faz** | Sujeción para el portapilas, soporta hasta 2 [Kg/in<sup>2</sup>]. |
| Varios | **Piezas en MDF** | Chasis modular principal y niveles internos fabricados mediante corte láser. |
| Varios | **Piezas en PLA** | Cubiertas de ruedas y elementos estructurales/estéticos fabricados mediante impresión 3D. |

## 4. Diseño y Archivos CAD<a name="diseño_3d"></a>
El diseño está inspirado en el grupo de personajes llamado *Minions* de la serie de películas *Mi Villano Favorito*, aunque se tomó como principal inspiración al *Minion Phil* que se muestra en la figura de abajo. 

<img src="./Archivos CAD/Phil.webp" alt="Minion Phil" width="50%"/> 

*Figura 1: Minion Phil de las películas Mi Villano Favorito.*

Para llevar a cabo el diseño se utilizo MDF o *Medium Density Fibreboard* con corte láser y pinturas acrílicas. Los archivos CAD que muestran el diseño se encuentran en la carpeta [Archivos CAD](./Archivos%20CAD/).
## 5. Diagrama Eléctrico y Esquemático<a name="esquematico"></a>
La arquitectura eléctrica y electrónica del robot autobalancín se divide en cuatro subsistemas principales: alimentación, etapa de potencia (actuadores), control de motores y adquisición de datos (sensor inercial).

!["Diagrama eléctrico del proyecto."](./Electronica/diagrama.jpeg)
*Figura 2: Esquema de conexiones del circuito.*
### 5.1. Sistema de alimentación
El suministro de energía se realiza mediante un pack de baterías conectado en serie con un interruptor de encendido general, distribuyendo la potencia desde el puente H hacia el microcontrolador:

* **Positivo de batería (`+`) → Interruptor → `+12V` (L298N):** El interruptor basculante corta o habilita la alimentación principal hacia el driver de motores.
* **Negativo de batería (`-`) → `GND` (L298N):** Referencia común de tierra para la etapa de potencia.
* **`+5V` (L298N) → `Vin` (Arduino UNO):** Alimentación del microcontrolador utilizando la salida regulada del módulo L298N.
* **`GND` (L298N) → `GND` (Arduino UNO):** Tierra común entre el driver de motores y el Arduino para asegurar referencias de voltaje consistentes en las señales de control.

---

### 5.2. Etapa de potencia y actuadores (L298N → Motores DC)
Los dos motores DC tipo TT encargados de la estabilización y desplazamiento se conectan directamente a las borneras de salida del puente H **L298N**:

| Componente | Terminal | Conexión en L298N |
| :--- | :--- | :--- |
| **Motor Izquierdo** | Terminal 1 | `OUT1` |
| **Motor Izquierdo** | Terminal 2 | `OUT2` |
| **Motor Derecho** | Terminal 1 | `OUT3` |
| **Motor Derecho** | Terminal 2 | `OUT4` |

---

### 5.3. Control de motores (Arduino UNO → L298N)
Las señales lógicas de dirección y modulación por ancho de pulso (PWM) para regular la velocidad y el sentido de giro se envían desde los pines digitales del Arduino UNO hacia los pines de entrada del L298N:

| Pin en Arduino UNO | Función | Conexión en L298N |
| :--- | :--- | :--- |
| `D3` (PWM) | Control / Velocidad | `IN1` / `ENA` |
| `D4` | Dirección | `IN4` |
| `D5` (PWM) | Dirección / Velocidad | `IN3` |
| `D6` (PWM) | Dirección / Velocidad | `IN2` |
| `D7` | Control / Habilitación | `ENA` / `IN1` |

> **Nota:** Los pines `D3` a `D7` gestionan el sentido de giro y la velocidad mediante señales PWM generadas por el controlador PID.

---

### 5.4. Adquisición de datos (MPU-6050 → Arduino UNO)
El sensor inercial **MPU-6050** (acelerómetro y giroscopio de 6 ejes) se comunica con el Arduino UNO mediante el protocolo **I2C** para medir el ángulo de inclinación del chasis en tiempo real:

| Pin en MPU-6050 | Pin en Arduino UNO | Descripción |
| :--- | :--- | :--- |
| `VCC` | `5V` | Alimentación del sensor |
| `GND` | `GND` | Tierra común |
| `SCL` | `A5` | Línea de reloj I2C (Serial Clock) |
| `SDA` | `A4` | Línea de datos I2C (Serial Data) |

*(Los pines `XDA`, `XCL`, `AD0` e `INT` del módulo MPU-6050 no se utilizan en esta configuración).*

## 6. Código<a name="codigo"></a>
El [código](./Código/codigo_pid_final.ino) fue programado en el software *Arduino IDE* que utiliza una versión simplificada de C y C++, también llamado *framework de Wiring*, el IDE compila el código en C++ para enviarlo al microcontrolador.

El código implementa el control de equilibrio en lazo cerrado, integrando el sensor MPU-6050 por I2C y el accionamiento de los motores DC mediante PWM y pines de dirección.

Al arrancar, calibra automáticamente el offset del giroscopio con 500 muestras y ejecuta un ciclo de control no bloqueante cada 10 ms (100 Hz), donde estima el ángulo de inclinación (roll) combinando giroscopio y acelerómetro mediante un filtro complementario (ALPHA = 0.98). Con esta lectura, un controlador PID paralelo con protección anti-windup, ajustado  con **Kp = 40.0, Ki = 0.0, Kd = 4.0** y **objetivo en 0.2°**, calcula la potencia saturada en el rango [-255, 255] para corregir la inclinación en ambos motores, mientras envía telemetría por puerto serie cada 100 ms (ángulo, error y PWM) sin retrasar el lazo de control. 

Se sugiere continuar iteraciones para los valores del PID, dado que se podría mejorar la estabilidad del robot.

## 7. Manual de Armado<a name="manual_de_armado"></a>

### 7.1. Requisitos Previos y Herramientas
Antes de comenzar el ensamblaje, verificar que se cuenta con todos los componentes del [Listado de Materiales](#listado_de_materiales) y las siguientes herramientas:
* Destornillador y llave de dados, para pernos allen M3.
* Cautín, estaño y multímetro (para verificación de continuidad y medición de voltaje).
* Cable USB-B para programación del Arduino UNO.
* Computador con **Arduino IDE** instalado.

---

### 7.2. Armado Mecánico

#### 7.2.1. Unidad de Motores (Estructura Inferior)
1. **Fijación de motores:** Montar los 2 motorreductores DC en las tapas laterales alineados con el eje de giro.
2. **Acoples y ruedas:** Instalar los acoples en los ejes de los motores y fijar ambas ruedas verificando que giren libremente sin rozar la estructura.

#### 7.2.2. Estructura Superior y Distribución de Masas
1. **Unión de estructuras:** Acoplar cada parte de la estructura (MDF-3mm) a las paredes laterales, mediante piezas de PLA y pernos M3 ([ver CAD](./Archivos%20CAD/)).
2. **Ubicación de componentes:** Montar las baterías, el driver L298N y el Arduino UNO siguiendo el diseño CAD, priorizando mantener el centro de masa centrado y lo más cercano posible al eje de las ruedas ([ver CAD](./Archivos%20CAD/)).
3. **Montaje de sensores:**
   * **IMU MPU-6050:** Fijar de forma rígida, alineado con los ejes del robot (según CAD), cerca del eje de rotación/centro de masa, alejado de los motores y cables de potencia.
4. **Interruptor maestro y estética:** Instalar el interruptor de encendido, accesible del chasis y montar los accesorios estéticos finales.
5. **Conexiones:** Seguir [esquema de conexiones](#5-diagrama-eléctrico-y-esquemático).
6. **Montaje estético:** Montar tapas frontales con la temática de minion. 

---

### 7.3. Conexiones Eléctricas y Electrónicas
*(Consultar [Diagrama Eléctrico y Esquemático](#5-diagrama-eléctrico-y-esquemático) antes de energizar).*

| Componente | Pin / Terminal | Conexión en Arduino UNO / Sistema |
| :--- | :--- | :--- |
| **Baterías** | `+V` / `GND` | Directo a bornera de potencia del **L298N** (con interruptor maestro en serie en `+V`). |
| **Referencia** | `GND` | **GND común** entre baterías, L298N, Arduino UNO y sensores. |
| **Driver L298N** | `IN1` – `IN4` | Pines digitales `[~D3, D4, D7, D8]` (control de sentido de giro). |
| **Driver L298N** | `ENA` / `ENB` | Pines PWM `[~D5, ~D6]` (control de velocidad). |
| **MPU-6050** | `VCC` / `GND` | `5V` y `GND` del Arduino UNO. |
| **MPU-6050** | `SDA` / `SCL` | Pines `A4` (SDA) y `A5` (SCL) — Bus I2C. |


> **Advertencia:** Alimentar los motores directamente desde las baterías al driver L298N (nunca desde el Arduino) para evitar sobrecorrientes y reinicios por ruido inductivo.

---

### 7.4. Carga de Software y Calibración

#### 7.4.1. Carga del Código
1. Conectar el Arduino UNO al computador mediante USB (mantener el **interruptor maestro en OFF**).
2. Abrir el archivo [codigo_pid_final.ino](./Código/codigo_pid_final.ino) ubicado en la carpeta [codigo](./Código/) con Arduino IDE.
3. Verificar que estén instalada las librerías `Wire.h`.
4. Seleccionar la placa **Arduino UNO** y el puerto COM correspondiente, y subir el código.

#### 7.4.2. Calibración del Sensor IMU (MPU-6050)
1. Abrir el Monitor Serial a **9600 baudios**.
2. Colocar el robot completamente quieto y nivelado sobre una superficie plana.
3. Iniciar la rutina de calibración (`calibrateGyro()`) para calcular los *offsets*.
4. Verificar en el Monitor Serial que los ángulos (`Pitch` / `Roll`) respondan de forma estable al inclinar el robot manualmente.

---

### 7.5. Puesta en Marcha y Pruebas
1. **Verificación previa:** Comprobar que el voltaje de las baterías esté dentro del rango nominal y que no existan cables sueltos cerca de las ruedas.
2. **Encendido:** Colocar el robot en posición vertical sobre una superficie plana y pasar el interruptor maestro a **ON**.
3. **Equilibrio PID:** Esperar a que finalice la inicialización del sensor y soltar el robot suavemente para verificar que el lazo cerrado PID estabilice el ángulo.

---

### 7.6. Solución de Problemas Comunes (Troubleshooting)
* **El robot oscila bruscamente o cae de inmediato:** Revisar la orientación de los ejes del MPU-6050, el sentido de giro de los motores o ajustar las constantes PID (**Kp, Ki, Kd**).
* **El Arduino se reinicia al acelerar los motores:** Verificar que la alimentación de potencia vaya directo al L298N, que el `GND` sea común, que las baterías tengan carga suficiente y que los cables se encuentren en buen estado, esto se puede hacer midiendo continuidad o al mover los cables mientras se encuentra encendido el robot.
* **No hay lectura del MPU-6050:** Revisar continuidad en los cables `SDA` (A4) y `SCL` (A5) y confirmar la dirección I2C (`0x68`).