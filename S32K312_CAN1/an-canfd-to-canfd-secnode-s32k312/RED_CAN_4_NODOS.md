# Red CAN física de cuatro nodos

Esquema de referencia para conectar cuatro placas FRDM-A-S32K312 que ejecutan
`src/main.c`. Cada placa necesita un transceptor CAN conectado al bus diferencial
CAN_H/CAN_L; no se deben conectar directamente los pines lógicos del MCU entre sí.

## Topología y terminación

Usar un único troncal lineal de par trenzado. Las derivaciones hacia las placas
deben ser cortas. Los dos resistores de 120 ohmios se conectan entre CAN_H y
CAN_L, uno en cada extremo físico del troncal:

![Esquema de la red CAN de cuatro nodos](./images/red_can_4_nodos.svg)

El esquema visual muestra los resistores conectados **entre** CAN_H y CAN_L (no
en serie con los conductores). Instalar solo dos terminadores en toda la red.
Antes de añadir resistores externos, comprobar en
la documentación/jumpers de cada placa si ya incorpora terminación y desactivarla
en las placas intermedias o evitar duplicarla en los extremos. Con la red apagada,
dos terminadores de 120 ohmios en paralelo suelen medirse como aproximadamente
60 ohmios entre CAN_H y CAN_L.

Conectar CAN_H con CAN_H, CAN_L con CAN_L y compartir una referencia de tierra
entre nodos. Todos los transceptores deben ser compatibles con el nivel físico
de la red. No usar una topología en estrella ni dejar ramas largas. Configurar
el mismo bitrate y modo CAN en las cuatro placas; el bitrate efectivo depende de
la configuración FlexCAN generada para el proyecto.

## IDs, filtros y máscaras

`DEVICE_ID` identifica al nodo. Se transmite como ID CAN estándar de 11 bits y
también se copia en el byte de datos `data[0]`. La máscara individual `0x7FF`
compara los 11 bits del ID, por lo que cada filtro acepta exactamente el ID
configurado. Los filtros de recepción de cada nodo son:

| Nodo | `DEVICE_ID` / ID CAN TX | IDs CAN RX aceptados | Máscara RX por ID |
|---|---:|---|---:|
| 1 | `0x01` | `0x02`, `0x03` | `0x7FF` |
| 2 | `0x02` | `0x01`, `0x04` | `0x7FF` |
| 3 | `0x03` | `0x01`, `0x02` | `0x7FF` |
| 4 | `0x04` | `0x01`, `0x03` | `0x7FF` |

El ID de transmisión es el primer byte de la fila y coincide con `data[0]`.
Todos los nodos reciben físicamente las tramas del bus, pero FlexCAN solo
entrega a la aplicación las que coinciden con sus filtros. La matriz anterior
corresponde a `idsToListen[]` en `main.c`.

## Preparación de las cuatro placas

1. Compilar y cargar cuatro imágenes del mismo proyecto, asignando un
   `DEVICE_ID` distinto (`0x01`, `0x02`, `0x03` o `0x04`) en cada compilación.
   No ejecutar dos placas con el mismo ID.
2. Cablear cada transceptor al troncal CAN_H/CAN_L y conectar la referencia GND.
3. Confirmar que solo hay dos terminadores de 120 ohmios, situados en los dos
   extremos físicos, y que todos los nodos comparten bitrate y modo CAN.
4. En esta versión `ENABLE_PERIODIC_MSG` vale `0`: cada nodo transmite cuando
   se acciona su botón SW3. La recepción activa el LED definido para el nodo.
