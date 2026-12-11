<h1 align="center">FishMon365</h1>

<h2 align="center">TRL 4 — Integración y validación preliminar en laboratorio</h2>

<p align="center"><strong>Sonda con cinco sensores, boya con Heltec V4, transmisión WiFi a un dashboard web y control remoto del motor de izado.</strong></p>

<h2 align="center">Información académica</h2>

<div align="center">
  <table>
    <thead>
      <tr>
        <th align="center">Campo</th>
        <th align="center">Información</th>
      </tr>
    </thead>
    <tbody>
      <tr>
        <td><strong>Proyecto</strong></td>
        <td align="center">FishMon365 (FISHMON 365) — Equipo 04</td>
      </tr>
      <tr>
        <td><strong>Curso</strong></td>
        <td align="center">Proyecto Integrador</td>
      </tr>
      <tr>
        <td><strong>Docentes</strong></td>
        <td>
          <ul>
            <li>Umbert Lewis de la Cruz Rodriguez</li>
            <li>Renzo Jose Chan Rios</li>
            <li>Maria Angelica Rejas Nuñez</li>
            <li>Harry Anderson Rivera Tito</li>
          </ul>
        </td>
      </tr>
      <tr>
        <td><strong>Integrantes</strong></td>
        <td>
          <ul>
            <li>Cabrera Cermeño, Ruben Andre</li>
            <li>Ccatamayo, Willy</li>
            <li>Karita, John</li>
            <li>Pauccara, Eber</li>
            <li>Quispitongo, Verenisse</li>
          </ul>
        </td>
      </tr>
      <tr>
        <td><strong>Periodo académico</strong></td>
        <td align="center">2026-2</td>
      </tr>
    </tbody>
  </table>
</div>

---

**Fecha de consolidación documental:** 10 de diciembre de 2026. Las evidencias corresponden a pruebas del equipo realizadas entre el 1 y el 10 de diciembre de 2026. La fecha de cada ensayo se toma del nombre del archivo de la fotografía o de la hora visible en la captura; no se dispone de una bitácora con fecha y hora individual para cada ensayo.

## 1. Introducción y objetivo

FishMon365 busca monitorear la calidad del agua en estanques de cultivo de trucha arco iris mediante una boya flotante con una sonda sumergible que mide oxígeno disuelto, temperatura, pH, turbidez y conductividad a tres profundidades. El objetivo de esta etapa fue integrar en laboratorio los subsistemas que en el TRL 3 se probaron por separado: adquirir los cinco parámetros en la sonda, transmitirlos a la boya, enviarlos por internet a un dashboard web y mover la sonda desde ese dashboard.

### 1.1. Alcance y procedencia de la evidencia

Se utilizan quince archivos proporcionados por el equipo: trece fotografías y dos capturas de pantalla. Las fotografías muestran el banco de pruebas y las PCB (1 de diciembre de 2026), la boya flotando en un estanque (8 de diciembre de 2026) y la prueba de inmersión en una cisterna con la pantalla OLED del firmware actual (9 de diciembre de 2026). Las capturas registran el dashboard desplegado en Render (10 de diciembre de 2026).

La descripción del firmware proviene de los programas del equipo: `Lower_sender.ino` (Arduino Nano de la sonda) y `Heltec_Boya.ino` (Heltec V4 de la boya), y del backend del dashboard (`main.py`). Las conexiones no se pueden certificar únicamente a partir de las fotografías del cableado.

## 2. Arquitectura prevista y arquitectura ensayada

**Arquitectura de campo prevista.** Una boya anclada en el estanque aloja la electrónica, las baterías y el motor de izado. Una sonda impresa en 3D cuelga de un nylon de izado y de un cable apantallado de datos y alimentación; el motor la ubica en superficie (0,30 m), media agua (1,50 m) y fondo (2,40 m). Las lecturas se envían a un dashboard web que muestra los valores por profundidad y emite alertas tempranas.

**Arquitectura demostrada en esta entrega.** Sensores → Arduino Nano → UART → Heltec V4 → WiFi/HTTPS → dashboard en Render con base de datos Postgres. En sentido inverso: dashboard → consulta periódica de la Heltec → motorreductor (subir, bajar, detener). Inicialmente se usaba una central en tierra con ESP-NOW; el equipo la reemplazó por la conexión WiFi directa de la boya, que es la arquitectura evaluada aquí.

<p align="center"><strong>Tabla 1. Alcance de la validación por subsistema</strong></p>

| Subsistema o enlace | Evidencia disponible | Conclusión permitida | Pendiente |
|---|---|---|---|
| Sonda: Arduino Nano y 5 sensores | Figuras 3, 9 y 10 | Adquisición de los 5 parámetros en valores crudos | Calibración de pH, OD, turbidez y conductividad |
| Enlace UART sonda → boya | Figuras 9 y 10 | Recepción de los 5 valores en la Heltec | Registro de tramas y tasa de errores |
| Enlace WiFi boya → dashboard | Figura 11 | Lecturas reales visibles en el dashboard | Registro de envíos, pérdidas y latencia |
| Control del motor desde el dashboard | Figura 12 | Órdenes subir, bajar y detener recibidas por la boya | Posicionamiento verificado en 3 profundidades |
| Energía (4 × 18650 + MT3608) | Figuras 1, 2 y 5 | Alimentación del montaje de banco | Consumo y autonomía medidos |
| Fabricación 3D de la sonda | Figuras 6, 13 y 14 | Sonda sellada y sumergida en un tanque | Hermeticidad con duración y profundidad registradas |
| Boya en agua | Figura 15 | Flotación de la boya con la sonda colgando | Estabilidad y operación prolongada |

## 3. Materiales, entorno y montaje

<p align="center"><strong>Tabla 2. Componentes y herramientas de las pruebas</strong></p>

| Elemento | Cantidad / configuración | Función y observación |
|---|---|---|
| Arduino Nano en PCB propia | 1, en la sonda | Lee los 5 sensores y envía 5 valores por UART cada 2 s aproximadamente |
| Heltec V4 (ESP32-S3) con OLED | 1, en la boya | Recibe por UART (GPIO47, 300 baudios), muestra en OLED y envía por WiFi |
| Sensor de oxígeno disuelto DFRobot Gravity | 1 | Salida en voltios; sin calibrar |
| Electrodo de pH | 1 | Salida en voltios; sin calibrar |
| Sensor de turbidez | 1 | Salida en voltios; sin calibrar |
| Celda de conductividad | 1 | Se reporta como resistencia (Ω); constante de celda sin determinar |
| Sensor de temperatura DS18B20 | 1 | Salida digital en °C |
| Motorreductor con encoder y carrete directo | 1, en tubo de PVC | Sube y baja la sonda; driver con INA (PWM) e INB (dirección) |
| Baterías 18650 y convertidores MT3608 | 4 celdas en porta-baterías impreso en 3D | Alimentación del montaje |
| Dashboard web | FastAPI + Postgres en Render | Recepción, visualización, alertas, exportación y control del motor |
| Osciloscopio portátil y soluciones de prueba | Presentes en el banco | Apoyo a las pruebas de sensores; no se registraron mediciones |

No se registraron tensión bajo carga, corriente, temperatura ambiente de cada ensayo ni duración completa de las pruebas. La presencia de instrumentos en la mesa no constituye una medición documentada.

<p align="center"><strong><em>Figura 1. Montaje general del sistema en banco.</em></strong></p>

![Montaje en banco con baterías, placa de la Heltec V4, driver del motor, PCB de la sonda y sensores](evidencias/fotos/01_montaje_general_banco.jpg)

*Nota. Fotografía del 1/12/2026. Montaje provisional en mesa: porta-baterías con 4 celdas 18650, placa de la boya con la Heltec V4 y los MT3608, driver del motor, PCB del Arduino Nano y sensores.*

<p align="center"><strong><em>Figura 2. Sistema de energía e izado.</em></strong></p>

![Motorreductor dentro de un tubo de PVC junto al porta-baterías y la placa de la boya](evidencias/fotos/02_energia_e_izado.jpg)

*Nota. Motorreductor dentro del tubo de PVC con el carrete de izado. No se midieron torque ni velocidad.*

<p align="center"><strong><em>Figura 3. PCB de la sonda con sensores conectados.</em></strong></p>

![PCB con Arduino Nano, sensor de turbidez en un vaso con agua y sensor DS18B20](evidencias/fotos/03_pcb_sonda_sensores.jpg)

*Nota. Arduino Nano en su PCB, con el sensor de turbidez en un vaso con agua y el DS18B20. La asignación de pines se verifica con el firmware.*

<p align="center"><strong><em>Figura 4. Reverso de la PCB de la sonda.</em></strong></p>

![Reverso de la PCB de la sonda con el logo UPCH y cables de puente soldados](evidencias/fotos/04_pcb_sonda_reverso.jpg)

*Nota. PCB diseñada por el equipo (Proyecto Integrador, Grupo 4). Los cables soldados por detrás son puentes que corrigen conexiones del diseño original; deben pasarse a pistas en la siguiente versión.*

<p align="center"><strong><em>Figura 5. PCB de la boya.</em></strong></p>

![PCB de la boya con Heltec V4, tres convertidores MT3608 y módulo cargador USB-C](evidencias/fotos/05_pcb_boya.jpg)

*Nota. Placa de la boya con la Heltec V4, tres convertidores MT3608, el módulo cargador de baterías con USB-C y los conectores hacia la sonda y el motor.*

<p align="center"><strong><em>Figura 6. Tapa de la sonda impresa en 3D con pasacables sellados.</em></strong></p>

![Tapa octogonal gris impresa en 3D con orificios sellados con adhesivo](evidencias/fotos/06_tapa_sonda_sellada.jpg)

*Nota. Tapa impresa en 3D con los orificios de los sensores sellados con adhesivo. La hermeticidad se evalúa aparte, con un ensayo de inmersión.*

## 4. Metodología y secuencia experimental

La siguiente secuencia reconstruye lo observado y lo reportado por el equipo, sin atribuir horas ni número de intentos que no estén registrados.

1. **Montaje físico.** Se conectaron en banco la PCB de la sonda, la placa de la boya, el driver del motor y las baterías (Figuras 1 a 5).
2. **Prueba de sensores en soluciones.** El electrodo de pH y los demás sensores se sumergieron en soluciones de distintos colores, con un osciloscopio portátil en la mesa (Figuras 7 y 8). No se registraron los voltajes obtenidos en cada solución.
3. **Enlace UART.** Con un firmware preliminar a 9600 baudios, la Heltec mostró en su OLED los cinco valores recibidos y el mensaje `UART: 9600 OK` (Figura 9). El firmware actual usa 300 baudios y muestra las lecturas con unidades (Figura 10).
4. **Envío al dashboard.** La Heltec se conectó por WiFi y envió las lecturas por HTTPS al dashboard, que las mostró con la etiqueta `DATOS REALES` (Figura 11).
5. **Control del motor.** Desde el panel de control manual del dashboard se enviaron órdenes de subir, bajar y detener; la boya las consultó por WiFi y las confirmó (Figura 12).
6. **Inmersión de la sonda.** La sonda se sumergió en un tanque de agua con su cable de datos (Figura 14).
7. **Flotación de la boya.** La boya se colocó en un estanque con la sonda colgando bajo el agua (Figura 15).

### 4.1. Pruebas de sensores en soluciones

<p align="center"><strong><em>Figura 7. Electrodo de pH en una solución de prueba (roja).</em></strong></p>

![Electrodo de pH sumergido en un vaso con solución roja, con osciloscopio portátil al lado](evidencias/fotos/07_ph_solucion_roja.jpg)

*Nota. Electrodo de pH en una de las soluciones de prueba. No se anotaron el pH nominal de cada solución ni el voltaje medido.*

<p align="center"><strong><em>Figura 8. Electrodo de pH en una segunda solución (amarilla).</em></strong></p>

![Electrodo de pH sumergido en un vaso con solución amarilla junto a otras soluciones](evidencias/fotos/08_ph_solucion_amarilla.jpg)

*Nota. Misma prueba con otra solución. Sin los voltajes registrados no se puede armar la curva de calibración.*

## 5. Resultados experimentales

### 5.1. Recepción de datos en la boya

<p align="center"><strong><em>Figura 9. Recepción UART con firmware preliminar.</em></strong></p>

![Pantalla OLED con RECIBIDO, Cond 519.300, Temp 24.000, Turb 2.500, pH 0.185, DO 0.010 y UART 9600 OK](evidencias/fotos/09_oled_uart_preliminar.jpg)

*Nota. Fotografía del 1/12/2026, con firmware preliminar a 9600 baudios. Los valores (24.000, 2.500, 0.185, 0.010) se repiten en otra foto de la misma sesión, por lo que se toman como valores de prueba del enlace UART y no como mediciones.*

<p align="center"><strong><em>Figura 10. Lecturas de los sensores con el firmware actual.</em></strong></p>

![Pantalla OLED con R -11074 ohm, Temp 26.25 C, Turb 1.837 V, pH -0.344 V, DO 1.383 V y Enviando](evidencias/fotos/10_oled_firmware_actual.jpg)

*Nota. Fotografía del 9/12/2026, con el firmware actual. La temperatura (26.25 °C) es un valor físico; el resto son lecturas crudas. La resistencia negativa no es válida y obliga a revisar el circuito o el firmware de conductividad.*

<p align="center"><strong>Tabla 3. Lecturas transcritas de la OLED con el firmware actual</strong></p>

| Parámetro | Lectura 1 (Figura 10) | Lectura 2 | Observación |
|---|---|---|---|
| Temperatura | 26.25 °C | 24.12 °C | Valor físico del DS18B20 |
| Oxígeno disuelto | 1.383 V | 1.267 V | Requiere calibración en saturación |
| pH | −0.344 V | −0.326 V | Requiere buffers pH 4 y 7 |
| Turbidez | 1.837 V | 1.780 V | Requiere punto de 0 NTU |
| Conductividad | −11 074 Ω | −11 555 Ω | Negativo en ambas: revisar circuito o firmware |

### 5.2. Transmisión y visualización en el dashboard

<p align="center"><strong><em>Figura 11. Recepción de datos reales en el dashboard.</em></strong></p>

![Dashboard con DATOS REALES y los cinco parámetros en superficie](evidencias/capturas/11_dashboard_datos_reales.png)

*Nota. Captura del 10/12/2026, 22:38. Última lectura recibida en superficie. Las tarjetas salen en "Crítico" porque los rangos están en unidades físicas y las lecturas todavía son crudas.*

<p align="center"><strong>Tabla 4. Datos transcritos del dashboard (Figura 11)</strong></p>

| Parámetro | Superficie | Media agua | Fondo |
|---|---|---|---|
| Oxígeno disuelto | 1.851 V | Sin datos | Sin datos |
| Temperatura | 29.06 °C | Sin datos | Sin datos |
| pH | 0.035 V | Sin datos | Sin datos |
| Turbidez | 1.995 V | Sin datos | Sin datos |
| Conductividad | 1 068 669 Ω | Sin datos | Sin datos |

*Nota. 1,07 MΩ es prácticamente un circuito abierto, coherente con la celda fuera del agua.*

### 5.3. Control remoto del motor

<p align="center"><strong><em>Figura 12. Control manual del motor desde el dashboard.</em></strong></p>

![Panel de control manual del motor con historial de órdenes recibidas por la boya](evidencias/capturas/12_control_motor_dashboard.png)

*Nota. Captura del 10/12/2026, 22:39. Las órdenes del 7/12 entre las 15:28 y las 15:29 figuran como "Recibida por la boya". La del 8/12 quedó "Vencida" porque la boya no la consultó en 2 minutos. El rótulo "ESP-NOW / INTERNET" corresponde a la arquitectura anterior.*

<p align="center"><strong>Tabla 5. Órdenes del motor transcritas (Figura 12)</strong></p>

| Fecha y hora | Acción | Duración | Estado |
|---|---|---|---|
| 7/12/2026 15:28:10 | Bajar | 2 000 ms | Recibida por la boya |
| 7/12/2026 15:28:30 | Detener | — | Recibida por la boya |
| 7/12/2026 15:28:37 | Bajar | 2 000 ms | Recibida por la boya |
| 7/12/2026 15:28:51 | Subir | 2 000 ms | Recibida por la boya |
| 7/12/2026 15:28:57 | Subir | 2 000 ms | Recibida por la boya |
| 7/12/2026 15:29:14 | Subir | 5 000 ms | Recibida por la boya |
| 7/12/2026 15:29:31 | Subir | 10 000 ms | Recibida por la boya |
| 8/12/2026 19:36:34 | Subir | 1 500 ms | Vencida |

*Nota. "Recibida por la boya" confirma que la Heltec obtuvo la orden; no mide cuánto se desplazó la sonda.*

### 5.4. Inmersión de la sonda y flotación de la boya

<p align="center"><strong><em>Figura 13. Lugar de la prueba de inmersión.</em></strong></p>

![Cisterna abierta con la sonda y la placa de la boya conectadas en el piso](evidencias/fotos/13_lugar_prueba_inmersion.jpg)

*Nota. Fotografía del 9/12/2026. Cisterna doméstica usada para la prueba, con la sonda y la placa de la boya conectadas junto a la tapa.*

<p align="center"><strong><em>Figura 14. Sonda sumergida en un tanque de agua.</em></strong></p>

![Sonda impresa sumergida en un tanque de agua con su cable, con un LED rojo encendido](evidencias/fotos/14_sonda_sumergida_tanque.jpg)

*Nota. Fotografía del 9/12/2026. Sonda sumergida en un tanque con un LED rojo encendido. No se registraron profundidad, tiempo de inmersión ni revisión posterior de filtraciones.*

<p align="center"><strong><em>Figura 15. Boya flotando en un estanque.</em></strong></p>

![Boya blanca con anillo flotador y antena en un estanque, con la sonda colgando bajo el agua](evidencias/fotos/15_boya_en_estanque.jpg)

*Nota. Fotografía del 8/12/2026. La boya flota en posición vertical con la sonda bajo el agua. Es un estanque recreativo y no se guardaron datos de esta prueba; se toma como ensayo preliminar de flotación.*

## 6. Limitaciones reales y reproducibilidad

- **Sensores sin calibrar.** Solo la temperatura se reporta en unidades físicas. pH, oxígeno disuelto y turbidez se muestran en voltios y la conductividad como resistencia; no hay curvas de calibración.
- **Ensayo en soluciones sin registro.** Las Figuras 7 y 8 muestran el electrodo en varias soluciones, pero no se anotaron los valores nominales ni los voltajes medidos.
- **Conductividad por revisar.** Se registraron valores negativos (−11 074 Ω) y de circuito abierto (1,07 MΩ). Hace falta revisar el circuito o el firmware antes de calibrar.
- **Valores de prueba en la Figura 9.** Las lecturas del firmware preliminar pueden ser valores fijos de prueba; solo acreditan la comunicación.
- **Hermeticidad sin caracterizar.** Hay inmersión de la sonda (Figura 14), pero sin duración, profundidad ni inspección posterior.
- **Energía sin caracterizar.** No hay mediciones de corriente, consumo por medición ni autonomía con las baterías 18650.
- **Sin bitácora de envíos.** No se registraron número de envíos, pérdidas ni latencia del enlace WiFi.
- **Rótulo desactualizado en el dashboard.** La tarjeta de comunicación todavía menciona ESP-NOW.

## 7. Plan de siguientes pruebas y criterios de cierre propuestos

Los criterios de esta tabla son propuestas para una campaña futura, no resultados obtenidos. Los umbrales deben definirse con el equipo y los docentes antes del ensayo.

<p align="center"><strong>Tabla 6. Campaña necesaria para ampliar la validación</strong></p>

| Prioridad | Prueba propuesta | Registro requerido | Criterio de cierre propuesto |
|---|---|---|---|
| 1 | Calibrar pH | Voltaje en buffers pH 4 y 7, temperatura | Ecuación pH = a·V + b y error en un tercer buffer |
| 2 | Revisar y calibrar conductividad | Resistencia en solución de 1413 µS/cm | Lecturas positivas y constante de celda K determinada |
| 3 | Calibrar oxígeno disuelto | Voltaje en agua saturada de aire y temperatura | Conversión a mg/L con tabla de saturación |
| 4 | Calibrar turbidez | Voltaje en agua destilada y, si es posible, un estándar | Punto de 0 NTU y curva ajustada |
| 5 | Hermeticidad de la sonda | Profundidad, duración e inspección posterior | Ausencia de filtraciones documentada |
| 6 | Energía | Corriente en reposo, medición, envío y motor | Energía por medición y autonomía estimada |
| 7 | Enlace WiFi | Envíos realizados, recibidos y tiempos | Tasa de entrega y latencia reportadas |
| 8 | Estanque de trucha (TRL 5) | Operación continua con registro de datos | Funcionamiento en entorno relevante |

## 8. Conclusiones

1. Se integraron en un solo prototipo la sonda con cinco sensores, la boya con Heltec V4, la transmisión WiFi, el dashboard web y el motor de izado.
2. La cadena sonda → boya → dashboard funciona: la Heltec recibe los cinco valores por UART y el dashboard muestra lecturas reales de superficie.
3. El dashboard envía órdenes de subir, bajar y detener que la boya recibe y confirma; además detecta y marca como vencidas las órdenes no atendidas.
4. Solo la temperatura está en unidades físicas. pH, oxígeno disuelto, turbidez y conductividad requieren calibración, y la conductividad necesita revisión previa.
5. Esta entrega respalda integración preliminar en laboratorio orientada a TRL 4. La calibración, la hermeticidad y la prueba en un estanque de trucha necesitan nuevos registros antes de afirmar la madurez del sistema completo.

## 9. Trazabilidad y fuentes del proyecto

<p align="center"><strong>Tabla 7. Relación entre fuentes y resultados de esta entrega</strong></p>

| Fuente | Aporte | Relación con TRL 4 |
|---|---|---|
| `Lower_sender.ino` | Lectura de los 5 sensores y envío por UART a 300 baudios | Firmware de la sonda |
| `Heltec_Boya.ino` | Recepción UART, OLED, envío WiFi y control del motor | Firmware de la boya |
| `main.py` del dashboard | API de mediciones, órdenes del motor y vencimiento a 2 minutos | Backend en Render |
| Figuras 1–6 | Montaje, energía, PCB y fabricación 3D | Evidencia física de banco |
| Figuras 7–8 | Ensayo del electrodo en soluciones | Antecedente de calibración, sin valores |
| Figuras 9–10 | Recepción UART en la OLED | Comunicación sonda → boya |
| Figuras 11–12 | Dashboard y control del motor | Comunicación boya → dashboard y control remoto |
| Figuras 13–15 | Inmersión de la sonda y flotación de la boya | Ensayos preliminares en agua |

### 9.1. Inventario de evidencias versionadas

| Figura | Archivo | Tipo y alcance |
|---|---|---|
| 1 | [01_montaje_general_banco.jpg](evidencias/fotos/01_montaje_general_banco.jpg) | Fotografía del banco |
| 2 | [02_energia_e_izado.jpg](evidencias/fotos/02_energia_e_izado.jpg) | Fotografía de energía e izado |
| 3 | [03_pcb_sonda_sensores.jpg](evidencias/fotos/03_pcb_sonda_sensores.jpg) | Fotografía de la PCB de la sonda |
| 4 | [04_pcb_sonda_reverso.jpg](evidencias/fotos/04_pcb_sonda_reverso.jpg) | Fotografía del reverso de la PCB de la sonda |
| 5 | [05_pcb_boya.jpg](evidencias/fotos/05_pcb_boya.jpg) | Fotografía de la PCB de la boya |
| 6 | [06_tapa_sonda_sellada.jpg](evidencias/fotos/06_tapa_sonda_sellada.jpg) | Fotografía de fabricación |
| 7 | [07_ph_solucion_roja.jpg](evidencias/fotos/07_ph_solucion_roja.jpg) | Fotografía de ensayo en solución |
| 8 | [08_ph_solucion_amarilla.jpg](evidencias/fotos/08_ph_solucion_amarilla.jpg) | Fotografía de ensayo en solución |
| 9 | [09_oled_uart_preliminar.jpg](evidencias/fotos/09_oled_uart_preliminar.jpg) | Fotografía de OLED, firmware preliminar |
| 10 | [10_oled_firmware_actual.jpg](evidencias/fotos/10_oled_firmware_actual.jpg) | Fotografía de OLED, firmware actual |
| 11 | [11_dashboard_datos_reales.png](evidencias/capturas/11_dashboard_datos_reales.png) | Captura del dashboard |
| 12 | [12_control_motor_dashboard.png](evidencias/capturas/12_control_motor_dashboard.png) | Captura del control del motor |
| 13 | [13_lugar_prueba_inmersion.jpg](evidencias/fotos/13_lugar_prueba_inmersion.jpg) | Fotografía del lugar de prueba |
| 14 | [14_sonda_sumergida_tanque.jpg](evidencias/fotos/14_sonda_sumergida_tanque.jpg) | Fotografía de inmersión |
| 15 | [15_boya_en_estanque.jpg](evidencias/fotos/15_boya_en_estanque.jpg) | Fotografía de flotación |

Los quince archivos se conservan sin recortes ni alteraciones respecto a los recibidos del equipo.
