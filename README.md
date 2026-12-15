# Demo del medidor de energia TSC1641 con STM32F411

Demostracion de lectura y configuracion del medidor de energia TSC1641 con un STM32F411CEU6. El firmware lee el voltaje de carga, el voltaje sobre una resistencia shunt, la corriente, la potencia y la temperatura interna a traves de I2C.

## Caracteristicas

- MCU: STM32F411CEU6 (STM32F411C(C-E)Ux), UFQFPN48.
- Medidor: TSC1641 conectado por I2C1.
- Comunicacion: USART1 a 115200 baudios, 8 N 1.
- Velocidad del sistema: 80 MHz.
- Periodo de muestreo configurado: 32 ms por conversion.
- Modo continuo de medicion de Vshunt y Vload.
- Sensor de temperatura habilitado.
- Resistencia shunt: 5 mOhm.
- Direccion I2C utilizada: 0x80 para escritura y 0x81 para lectura (A1 y A0 conectados a GND).
- Registro de alertas configurado para:
  - Sobrevoltaje y subvoltaje de shunt.
  - Sobrevoltaje y subvoltaje de carga.
  - Sobrecarga de potencia.
  - Sobrecarga de temperatura.
  - Conversion lista.

## Arquitectura del proyecto

```text
Core/
  Inc/
    TSC1641.h              Declaraciones, registro map y estructuras del TSC1641
    Smelpro_Serial.h       Interfaz de comunicacion serie
  Src/
    main.c                 Inicializacion y bucle principal
    TSC1641.c              Operaciones I2C de lectura y configuracion
    Smelpro_Serial.c       Transmision UART y recepcion por interrupcion
    Smelpro_BufferRing.c   Bufer circular para datos recibidos por UART
Prueba_TSC1641.ioc         Configuracion original de STM32CubeMX
STM32F411CEUX_FLASH.ld     Linker script para Flash
STM32F411CEUX_RAM.ld       Linker script para RAM
```

## Conexiones

| Funcion | MCU | Nota |
|---|---|---|
| I2C1 SCL | PB6 | TSC1641 SCL |
| I2C1 SDA | PB7 | TSC1641 SDA |
| USART1 TX | PA9 | Terminal serie |
| USART1 RX | PA10 | Terminal serie |
| Debug SWDIO | PA13 | SWD |
| Debug SWCLK | PA14 | SWD |

El bus I2C se configura a 400 kHz. Deben conectarse las resistencias de pull-up adecuadas para el nivel de logica empleado y las entradas A1/A0 del TSC1641 deben quedar a GND para usar las direcciones 0x80/0x81.

## Lecturas disponibles

La biblioteca obtiene registros de 16 bits en formato big-endian: el primer byte recibido contiene los bits altos y el segundo los bajos.

| Registro | Variable | Resolucion segun la biblioteca | Conversion |
|---|---|---:|---|
| Carga | Vload | 2 mV/LSB | `Vload = valor_raw * 0.002 V` |
| Shunt | Vshunt | 2.5 uV/LSB | `Vshunt = valor_raw * 0.0000025 V` |
| Corriente | Current | 2.5 uV/Rshunt | `I = valor_raw * (0.0000025 / 0.005) A = valor_raw * 0.0005 A` |
| Potencia | Power | 2.5 mW/LSB segun `TSC1641.h` | `P = valor_raw * 0.0025 W` |
| Temperatura | Temp | 0.5 C/LSB | `T = valor_raw * 0.5 C` |

La resistencia shunt se almacena como `0x01F4`. Como el registro usa 10 uOhm/LSB, el valor corresponde a:

```text
0x01F4 = 500 * 10 uOhm = 5000 uOhm = 5 mOhm
```

El valor de corriente se calcula a partir del voltaje medido sobre el shunt. Con una resistencia de 5 mOhm, cada unidad del registro de corriente representa 0.5 mA.

## Configuracion aplicada

El codigo configura:

- Reset: desactivado.
- Tiempo de conversion: 32 ms.
- Sensor de temperatura: activado.
- Modo: medicion continua de voltaje shunt y carga.
- Alertas habilitadas: SOL, LOL, POL, CVNR y ALEN.
- Alertas deshabilitadas: SUL, LUL, TOL y APOL.

Los umbrales configurados en la prueba son:

| Umbral | Valor raw | Valor calculado |
|---|---:|---:|
| Vshunt sobre | `0x0FA0` | 4000 x 2.5 uV = 10 mV |
| Vshunt bajo | `0x07D0` | 2000 x 2.5 uV = 5 mV |
| Vload sobre | `0x3A98` | 15000 x 2 mV = 30 V |
| Vload bajo | `0x1D4C` | 7500 x 2 mV = 15 V |
| Potencia sobre | `0x1F40` | 8000 x 25 mW = 200 W para el umbral |
| Temperatura sobre | `0x008C` | 140 x 0.5 C = 70 C |

Hay una diferencia deliberada que conviene tener en cuenta: `TSC1641.h` indica 25 mW/LSB para el registro de umbral de potencia, pero 2.5 mW/LSB para el registro de lectura de potencia. La informacion exacta debe validarse con la hoja de datos para el uso real de potencia.

## Flujo del firmware

En `main.c` se ejecuta la siguiente secuencia:

1. Inicializa HAL, reloj, GPIO, I2C1 y USART1.
2. Inicializa el bufer circular de recepcion serie.
3. Configura el TSC1641.
4. Escribe la resistencia shunt de 5 mOhm.
5. Escribe los umbrales de alerta.
6. Habilita las alertas seleccionadas.
7. Cada segundo:
   - Lee el registro de banderas de alerta.
   - Lee el voltaje de carga.
   - Lee el voltaje del shunt.
   - Lee la corriente.
   - Lee la potencia.
   - Lee la temperatura.
   - Transmite por UART el registro de Vload como dos bytes hexadecimales.

Ejemplo actual de salida:

```text
Prueba TSC1641 inicializado !
Ejecutando...
Voltaje 0xXX  0xYY
```

El programa lee todas las variables, pero actualmente solo envia por consola el valor hexadecimal en bruto de `Vload`. Los registros almacenados en `DataShunt`, `DataCurrent`, `DataPower`, `DataTemp` y `pFlag` no se imprimen todavia.

## Compilar y ejecutar

### Requisitos

- STM32CubeIDE compatible con STM32Cube FW_F4.
- Tarjeta o modulo basado en STM32F411CEU6.
- TSC1641 con direccion configurada segun A1/A0.
- Terminal serie a 115200 baudios.
- Depurador ST-LINK para cargar y depurar.

### Pasos

1. Abrir `Prueba_TSC1641.ioc` o el proyecto `Prueba_TSC1641` en STM32CubeIDE.
2. Conectar I2C1: PB6 a SCL y PB7 a SDA.
3. Conectar el TSC1641 al lado de la resistencia shunt y a la fuente o bateria segun el esquema de medicion empleado.
4. Conectar PA9 de USART1 a RX del adaptador serie.
5. Compilar el proyecto.
6. Cargar el firmware.
7. Abrir el puerto serie a 115200 baudios.
8. Observar las tramas `Ejecutando...` y `Voltaje 0xXX 0xYY`.

## Alertas

El registro de banderas puede indicar los siguientes estados:

- `OVF`: desbordamiento matematico.
- `SATF`: saturacion de medicion.
- `SOF`: shunt sobrevoltaje.
- `SUF`: shunt subvoltaje.
- `LOF`: carga sobrevoltaje.
- `LUF`: carga subvoltaje.
- `POF`: potencia sobre el limite.
- `TOF`: temperatura sobre el limite.
- `CVRF`: conversion lista.

Las banderas se leen en `TSC1641_GetAlert()` y se almacenan en la estructura `Flag`, aunque el demo actual no las muestra por la UART.

## Posibles ampliaciones

- Mostrar por serie todos los valores en unidades fisicas.
- Agregar timestamps o registros CSV.
- Mostrar el estado completo de las banderas.
- Implementar una version sin bloqueo para las transmisiones I2C y UART.
- Verificar los codigos de retorno de las operaciones HAL_I2C.
- Ajustar los umbrales y la direccion I2C segun la conexion fisica.
