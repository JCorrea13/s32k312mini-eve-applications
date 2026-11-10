# S32K312 ATAN
El proyecto S32K312 ATAN es una benchmark para evaluar las siguientes 6 diferentes implementaciones de la función arcotangente:

1. MATH.H Implementación utilizando la librería estandard de math.h
2. CMSIS DSP Library atan2 FLOAT
3. CMSIS DSP Library atan2 q31
4. Serie de Taylor con 5 terminos
5. Serie de Taylor con 5 terminos utilizando q31
6. HASH TABLE

## Descripción y Resultados
La prueba se ejcutó para cada implementación utilzando 5 diferentes combinaciones en un ciclo de 1000 repeticiones.

La siguiente tabla muestra los resultados de las pruebas:
| # | Implementation                   | Size (KB) | Total Time (ms) | Avg (Total time / 5k) | % Size | % Time |
|---|----------------------------------|-----------|-----------------|-----------------------|--------|--------|
| 1 | Math.h                           | 1,493     | 362,7705        | 0,0726                | 0,00   | 0,00   |
| 2 | CMSIS DSP atan2 float            | 1,526     | 368,1729        | 0,0736                | 2,21   | 1,49   |
| 3 | CMSIS DSP atan2 q31              | 1,547     | 594,9756        | 0,1190                | 3,62   | 64,01  |
| 4 | Serie Taylor float 5 terminos    | 1,483     | 385,4359        | 0,0771                | -0,67  | 6,25   |
| 5 | Serie Taylor float q31 terminos  | 1,544     | 537,9791        | 0,1076                | 3,42   | 48,30  |
| 6 | Hash Table                       | 1,500     | 185,3383        | 0,0371                | 0,47   | -48,91 |

### Consideraciones:
 1. Las implementaciones utilizando q31 incluyen la transformación de los números flotantes a q31

## Implementación de Hash Table
La implementación 6 se implementó considerando que la solución solo requiere un margen de 0.5 grados de precisión. La implementación consta de los siguietnes pasos:
    
    1. Se genera una tabla con los valores precalculados para todos los factores gy/gx posibles para los angulos del 0 al 45.
    2. Para calcular los resultados dados gx y gy se calcula la relación gy,gx y se multiplica por el factor de la tabla para calcular el índice con el valor más cercano.

Nota: La relación de gy, gx se calcula sobre su valor absoluto y de manera que siempre el denominador es mayor que el numerador, de manera que el resultado siempre es un valor entre 0 y 1 y es un valor valido para la tabla.