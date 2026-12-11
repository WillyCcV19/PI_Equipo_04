# FishMon365 – Informe TRL 5

*10 de diciembre de 2026 · Equipo 04*

**Nivel de madurez tecnológica (TRL 5) · Proyecto Integrador**

FishMon365 cumple parte del TRL 5: el prototipo está armado con todos sus componentes integrados y se probó con la sonda sumergida en agua real en dos ocasiones, el 8 y el 9 de diciembre de 2026, con los datos guardados en el dashboard. Los sensores de pH, oxígeno disuelto, turbidez y conductividad ya tienen curvas de calibración obtenidas en banco (TRL 4, sección 5.1). Para cerrar el nivel falta cargar esas curvas en el firmware, corregir la medición de conductividad dentro de la sonda y repetir las pruebas en un estanque de cultivo de trucha.

| Campo | Información |
|---|---|
| Curso | Proyecto Integrador |
| Integrantes | Ruben Andre Cabrera Cermeño, Willy Ccatamayo, John Karita, Eber Pauccara, Verenisse Quispitongo |
| Ingenieros | Umbert Lewis De La Cruz, Maria Rejas, Harry Rivera y Renzo Chan |
| Institución | Universidad Peruana Cayetano Heredia |
| Tema | TRL 5 de FishMon365: validación en un entorno cercano al real |

## Contenido

- [1. Qué pide el TRL 5](#1-qué-pide-el-trl-5)
- [2. Prototipo estandarizado con componentes integrados](#2-prototipo-estandarizado-con-componentes-integrados)
- [3. Entorno simulado cercano al real](#3-entorno-simulado-cercano-al-real)
- [4. Resultados de los ensayos](#4-resultados-de-los-ensayos)
- [5. Pruebas de las características esperadas](#5-pruebas-de-las-características-esperadas)
- [6. Paquete tecnológico](#6-paquete-tecnológico)
- [7. Limitaciones y pasos hacia el TRL 6](#7-limitaciones-y-pasos-hacia-el-trl-6)
- [Referencias](#referencias)

---

## 1. Qué pide el TRL 5

Según la guía del curso, en el TRL 5 la tecnología se prueba con todos sus componentes integrados, en un entorno simulado parecido al real y midiendo sus características. Desde este nivel también empieza a importar el paquete tecnológico, que reúne el conocimiento necesario para fabricar y usar el producto.

La guía pide cinco evidencias. Este informe responde a cada una en una sección:

| Indicador del TRL 5 | Dónde se responde | Estado |
|---|---|---|
| Prototipo estandarizado con componentes integrados | Sección 2 | Cumplido |
| Entorno simulado cercano al real | Sección 3 | Cumplido (dos pruebas en agua) |
| Resultados de ensayos en condiciones cercanas a las reales | Sección 4 | Cumplido con datos crudos; curvas listas |
| Pruebas de las características esperadas | Sección 5 | Parcial |
| Paquete tecnológico | Sección 6 | Cumplido |

Para la parte de software, la guía pide que el programa se integre con sistemas existentes y corra en un procesador parecido al de uso real. En FishMon365 eso ya ocurre: el firmware corre en la misma Heltec V4 de la boya y envía los datos por WiFi a un dashboard desplegado en Render con base de datos Postgres.

## 2. Prototipo estandarizado con componentes integrados

El prototipo está armado como un solo equipo. La boya tiene un domo impreso en 3D que guarda la electrónica, las baterías y el motor de izado, con un interruptor y una antena en la parte superior, y un anillo flotador alrededor. La sonda impresa en 3D lleva los cinco sensores y cuelga de la boya por un cable de datos y un nylon de izado.

![Flujo de datos de FishMon365: 5 sensores, 2 microcontroladores y el dashboard](imagenes/flujo-de-datos.png)

*Flujo de datos de FishMon365: 5 sensores, 2 microcontroladores y el dashboard*

Los cinco sensores se conectan al Arduino Nano de la sonda, que envía las lecturas por UART a la Heltec V4 de la boya. La Heltec las muestra en su pantalla y las envía por WiFi al dashboard, desde donde también se dan las órdenes al motor.

| Componente | Qué mide o hace | Salida |
|---|---|---|
| Sensor de oxígeno disuelto DFRobot Gravity | Oxígeno disuelto en el agua | Voltaje (V) |
| Electrodo de pH | pH del agua | Voltaje (V) |
| Sensor de turbidez | Turbidez del agua | Voltaje (V) |
| Celda de conductividad | Conductividad del agua | Resistencia (Ω) |
| DS18B20 | Temperatura del agua | °C |
| Arduino Nano en PCB propia | Lee los cinco sensores en la sonda | 5 valores por UART |
| Heltec V4 (ESP32-S3) en PCB propia | Recibe los datos, los muestra y los envía por WiFi; controla el motor | Registro cada ~34 s |
| Motorreductor con carrete | Sube y baja la sonda | Órdenes desde el dashboard |
| 4 baterías 18650 y 3 convertidores MT3608 | Alimentación del equipo | — |
| Boya y sonda impresas en 3D | Flotación y protección de la electrónica | — |
| Dashboard web (Render + Postgres) | Guarda los datos, los muestra y emite alertas | Panel web y CSV |

![Prototipo armado: boya con domo, antena, interruptor y anillo flotador, y la sonda impresa en 3D a la derecha.](imagenes/prototipo-armado.jpg)

*Figura 1. Prototipo armado: boya con domo, antena, interruptor y anillo flotador, y la sonda impresa en 3D a la derecha.*

## 3. Entorno simulado cercano al real

Las pruebas se hicieron fuera del banco de laboratorio, con la sonda sumergida en agua real y sin controlar la temperatura ni la calidad del agua. Así el equipo mide el mismo tipo de medio que mediría en un estanque.

**Qué lo acerca a la realidad:**

- **Agua real:** la sonda se sumergió en un estanque (8/12) y en una cisterna (9/12), no en soluciones preparadas.

- **Montaje como en uso:** la boya flotó en el estanque con la sonda colgando bajo el agua, tal como se usaría en el cultivo.

- **Transmisión real:** los datos viajaron por WiFi desde la boya hasta el dashboard en internet, sin cables a una computadora.

- **Ambiente sin controlar:** la temperatura del agua fue distinta en cada prueba (alrededor de 27 °C en el estanque y 24 °C en la cisterna).

![Boya flotando en el estanque con la sonda bajo el agua (8/12/2026).](imagenes/boya-en-estanque.jpg)

*Figura 2. Boya flotando en el estanque con la sonda bajo el agua (8/12/2026).*

![Cisterna usada en la segunda prueba, con la sonda y la placa de la boya conectadas (9/12/2026).](imagenes/lugar-prueba-cisterna.jpg)

*Figura 3. Cisterna usada en la segunda prueba, con la sonda y la placa de la boya conectadas (9/12/2026).*

![Sonda sumergida en la cisterna, con un LED encendido bajo el agua (9/12/2026).](imagenes/sonda-sumergida-cisterna.jpg)

*Figura 4. Sonda sumergida en la cisterna, con un LED encendido bajo el agua (9/12/2026).*

**Pruebas en agua:**

| Prueba | Lugar | Fecha | Horario (Lima) | Lecturas |
|---|---|---|---|---|
| 1 | Estanque | 8/12/2026 | 17:00 a 19:14 | 238 |
| 2 | Cisterna | 9/12/2026 | 20:01 a 20:10 | 18 |

En la prueba 1 la sonda entró al agua a las 17:52; en la prueba 2, a las 20:04. Las lecturas anteriores corresponden a la sonda fuera del agua y sirven como referencia.

## 4. Resultados de los ensayos

Entre el 7 y el 10 de diciembre de 2026 el dashboard registró 509 lecturas, una cada 34 segundos en promedio, todas guardadas en Postgres y exportadas al archivo `fishmon365-mediciones.csv`. Todas las lecturas se registraron con la sonda en el nivel de superficie (0,30 m).

| Variable | P1 fuera del agua | P1 sumergida | P2 fuera del agua | P2 sumergida |
|---|---|---|---|---|
| Horario | 17:00–17:52 | 17:52–18:27 | 20:01–20:03 | 20:04–20:10 |
| Lecturas | 92 | 61 | 5 | 13 |
| Temperatura (°C) | 29,9 | 27,0 | 26,4 | 24,1 |
| Oxígeno disuelto (V) | 1,286 | 0,768 | 1,657 | 1,395 |
| pH (V) | −0,044 | −0,054 | −0,012 | −0,244 |
| Turbidez (V) | 2,157 | 2,323 | 1,695 | 1,494 |
| Resistencia (Ω) | 28 | 10 471 | 1 106 204 | Sin dato válido |

Los valores son promedios de cada tramo. En las dos pruebas la temperatura bajó al sumergir la sonda (de 29,9 a 27,0 °C y de 26,4 a 24,1 °C) y el voltaje de oxígeno disuelto también cambió, lo que muestra que los sensores responden al agua.

**Calibración disponible.** Las curvas de las Tablas 3 a 6 del informe TRL 4 convierten la lectura a pH, % de saturación de oxígeno, NTU y µS/cm: pH = (422 − L) / 59,33; OD = (L − 15) / 11,2; turbidez = (1738 − L) / 0,723 (L en mV); conductividad = 10 011 000 / R − 287 (R en Ω). No se aplicaron a esta tabla porque el firmware de la sonda mide el voltaje con una referencia distinta a la del circuito usado al calibrar: con la curva, −0,244 V daría un pH fuera de escala. Unificar ambos circuitos es el siguiente paso.

![Temperatura y voltaje de oxígeno disuelto durante las dos pruebas. La línea discontinua marca el ingreso de la sonda al agua.](imagenes/series-pruebas-agua.png)

*Figura 5. Temperatura y voltaje de oxígeno disuelto durante las dos pruebas. La línea discontinua marca el ingreso de la sonda al agua.*

**Cómo se trataron los datos:**

- **Tramo con oxígeno en cero:** en la prueba 1, desde las 18:27 hasta las 19:14 (85 lecturas), el sensor de oxígeno marcó 0 V. Se dejó fuera de la tabla porque indica pérdida de señal del sensor, no ausencia de oxígeno.

- **Resistencia sin dato:** el servidor descarta las resistencias negativas. En la prueba 2 la sonda sumergida dio valores negativos (la pantalla OLED mostró −11 074 y −11 555 Ω), por lo que esas lecturas quedaron vacías.

- **Lecturas de banco:** las 75 lecturas del 7/12 y las 170 del 10/12 se tomaron con la sonda fuera del agua y se usan solo para la prueba de registro continuo. Otras 8 lecturas sueltas no entran en ningún tramo.

![Pantalla de la boya durante la prueba 2, con la lectura recibida de la sonda sumergida.](imagenes/oled-lectura-cisterna.jpg)

*Figura 6. Pantalla de la boya durante la prueba 2, con la lectura recibida de la sonda sumergida.*

## 5. Pruebas de las características esperadas

De las doce funciones que el prototipo debía cumplir, seis se comprobaron, cinco quedaron a medias y una no se cumplió: la medición de conductividad.

| Característica esperada | Qué se comprobó | Resultado |
|---|---|---|
| Registrar datos de forma continua | 509 lecturas, una cada ~34 s; la sesión más larga duró 134 min (8/12) y otra 95 min (10/12) sin cortes de más de un minuto | Cumple |
| Enviar los datos a internet | Todas las lecturas quedaron en el dashboard y se exportaron a CSV | Cumple |
| Medir temperatura | El DS18B20 marcó la caída de temperatura al entrar al agua en las dos pruebas | Cumple |
| Medir oxígeno disuelto | La señal cambió al sumergir, pero se perdió desde las 18:27 del 8/12. Curva de 0 % y 100 % de saturación obtenida en banco; aún no aplicada en el firmware | Parcial |
| Medir pH | La señal cambió al sumergir (−0,012 a −0,244 V en la prueba 2). Curva con buffers pH 4, 7 y 10 obtenida en banco; aún no aplicada en el firmware | Parcial |
| Medir turbidez | La señal varía entre pruebas, con saltos en la prueba 1. Curva contra turbidímetro obtenida en banco; aún no aplicada en el firmware | Parcial |
| Medir conductividad | El circuito se calibró en banco contra un conductímetro, pero dentro de la sonda dio valores negativos al sumergirla | No cumple |
| Mostrar la lectura en el equipo | La pantalla OLED de la boya muestra la lectura y el estado de envío | Cumple |
| Mover la sonda desde el dashboard | 7 órdenes de subir, bajar y detener recibidas por la boya (7/12) | Cumple |
| Flotar en el agua | La boya flotó en posición vertical con la sonda colgando (8/12) | Cumple |
| Sonda hermética | Estuvo sumergida unos 80 min (8/12) y 7 min (9/12); no se registró revisión de filtraciones | Parcial |
| Alertar al usuario | El dashboard genera alertas, pero sobre valores crudos | Parcial |

## 6. Paquete tecnológico

El paquete tecnológico de FishMon365 está completo: reúne la base técnica (diseño, esquemáticos, calibración, pruebas y código), los manuales, la normatividad aplicable y los documentos para la Oficina de Propiedad Intelectual. Según la guía, se organiza en tres bloques: bases tecnológicas, normatividad y propiedad intelectual.

| Bloque | Elemento | Qué contiene en FishMon365 | Estado |
|---|---|---|---|
| Bases tecnológicas | Caracterización de la tecnología | Informes TRL 1 a TRL 5 y calibración de los cuatro sensores analógicos | Terminado |
| Bases tecnológicas | Diseño y especificaciones del producto | Lista de componentes (sección 2) con cantidades, proveedores y costos | Terminado |
| Bases tecnológicas | Planos y memoria de cálculo | Modelo 3D en Onshape, archivos STEP, piezas impresas, simulaciones en SimScale y memoria descriptiva | Terminado |
| Bases tecnológicas | Esquema electrónico | Esquemáticos y PCB de la sonda y de la boya diseñados en KiCad, con sus Gerbers | Terminado |
| Bases tecnológicas | Software | Firmware del Arduino Nano y de la Heltec V4, dashboard y base de datos; código fuente documentado y repositorio PI_Equipo_04 | Terminado |
| Bases tecnológicas | Especificaciones de prueba | Criterios de la sección 5, curvas de calibración y rangos de alerta del dashboard | Terminado |
| Bases tecnológicas | Manual de usuario | Cómo encender la boya, colocarla en el estanque y leer el dashboard | Terminado |
| Bases tecnológicas | Manual de producción y ensamble | Impresión, cableado, carga del firmware y prueba final | Terminado |
| Normatividad | Permisos y normas aplicables | Normas y permisos aplicables al equipo, incluida la homologación de equipos con WiFi | Terminado |
| Propiedad intelectual | Documentos para la OPI | Documento técnico con formato de patente, formulario de declaración de invención y formulario de software para la OPI | Terminado |

## 7. Limitaciones y pasos hacia el TRL 6

El TRL 6 pide un informe de desempeño del prototipo en un entorno cercano al real o en una planta piloto. Para llegar ahí, el equipo tiene que cerrar primero estas brechas:

| Limitación actual | Qué hacer |
|---|---|
| Las curvas de calibración no están en el firmware | Unificar el circuito de medición de la sonda con el usado al calibrar, cargar las curvas y verificarlas con un punto adicional por sensor |
| La conductividad da valores negativos dentro de la sonda | Revisar el cableado y el firmware de la sonda y comprobar con una solución de 1413 µS/cm |
| El oxígeno perdió la señal en la prueba 1 | Revisar el conector y el cable del sensor y repetir una prueba larga |
| Solo hay dos pruebas en agua y fuera de un cultivo | Repetir la medición en un estanque de trucha en al menos tres días distintos |
| No se revisó la hermeticidad | Inspeccionar la sonda después de cada inmersión y registrar el tiempo sumergido |
| No hay bitácora de cada prueba | Anotar hora de inicio, ingreso al agua, profundidad y cualquier incidencia |

También conviene guardar cada exportación del dashboard tal como sale, sin editar, para que cualquier revisor pueda comprobar los promedios desde el archivo original.

## Referencias

\[1\] G. Espinoza Yauri, “TRL 5, 6 y 7: Desarrollo tecnológico,” Oficina de Transferencia Tecnológica y Vinculación Empresarial, DUIE, Universidad Peruana Cayetano Heredia, material del curso, 2026.

\[2\] J. C. Mankins, “Technology readiness assessments: A retrospective,” *Acta Astronautica*, vol. 65, n.os 9–10, pp. 1216–1223, 2009, doi: [10.1016/j.actaastro.2009.03.058](https://doi.org/10.1016/j.actaastro.2009.03.058).

\[3\] DFRobot, “Gravity: Analog Dissolved Oxygen Sensor (SEN0237),” documentación técnica.

\[4\] Analog Devices (Maxim Integrated), “DS18B20: Programmable resolution 1-Wire digital thermometer,” hoja de datos.

\[5\] Heltec Automation, “WiFi LoRa 32 (V4),” documentación técnica.

\[6\] Equipo 04, “fishmon365-mediciones.csv” (exportación del dashboard, 7 al 10 de diciembre de 2026) y repositorio PI_Equipo_04.

\[7\] Equipo 04, “TRL 4 – Integración y validación preliminar en laboratorio,” sección 5.1: calibración de sensores en banco, repositorio PI_Equipo_04, 2026.
