#include "S32K312.h"
#include "core_cm7.h"

/**
 * IMPLEMENTATION:
 * 1. MATH.H
 * 2. CMSIS DSP Library atan2 FLOAT
 * 3. CMSIS DSP Library atan2 q31
 * 4. SERIE
 * 5. SERIE q31
 * 6. HASH TABLE
 */
#define IMPLEMENTATION 3
#define VAL_SIZE 5

#if IMPLEMENTATION == 1
	#include "math.h"
#endif

#if IMPLEMENTATION == 2 || IMPLEMENTATION == 3 || IMPLEMENTATION == 5
#include "arm_math.h"
#endif

#if IMPLEMENTATION == 6
#include "hash_version.h"
#endif

#if IMPLEMENTATION == 4

#define M_PI_2_CONST 1.57079632679489661923
static double arctan_maclaurin_core(double x) {
    double x2 = x * x; // Se calcula x^2 una sola vez

    return x * (1.0 + x2 * (-1.0 / 3.0 + x2 * (1.0 / 5.0 + x2 * (-1.0 / 7.0 + x2 / 9.0))));
}

/**
 * Calcula el arcotangente para cualquier número real x,
 * validando y transformando el rango de convergencia.
 */
double approx_arctan(double x) {
    // 1. Manejar el signo (simetría impar)
    if (x < 0.0) {
        return -approx_arctan(-x);
    }

    // 2. Validar rango si x > 1 (transformación por identidad del inverso)
    if (x > 1.0) {
        return M_PI_2_CONST - arctan_maclaurin_core(1.0 / x);
    }

    // 3. Caso base: x se encuentra de manera segura en el rango [0, 1]
    return arctan_maclaurin_core(x);
}
#endif

#if IMPLEMENTATION == 5
/* Q31 Taylor-series approximation; angles are returned in Q2.29 radians. */
#define PI_OVER_2_Q29 ((q31_t)843314857)

static q31_t q31_multiply(q31_t a, q31_t b)
{
	q31_t result;
	arm_mult_q31(&a, &b, &result, 1U);
	return result;
}

static q31_t q31_abs_saturate(q31_t value)
{
	if (value == INT32_MIN) {
		return INT32_MAX;
	}
	return (value < 0) ? -value : value;
}

static q31_t approx_arctan_q31(q31_t y, q31_t x)
{
	q31_t abs_y = q31_abs_saturate(y);
	q31_t abs_x = q31_abs_saturate(x);
	q31_t ratio;
	q31_t angle_q29;
	int16_t shift;
	int negative = ((y < 0) != (x < 0));

	if (abs_y == 0) {
		return 0;
	}
	if (abs_x == 0) {
		return negative ? -PI_OVER_2_Q29 : PI_OVER_2_Q29;
	}

	/* Keep the series input in [0, 1], using atan(x)=pi/2-atan(1/x). */
	if (abs_y <= abs_x) {
		(void)arm_divide_q31(abs_y, abs_x, &ratio, &shift);
	} else {
		(void)arm_divide_q31(abs_x, abs_y, &ratio, &shift);
	}

	/* Restore the CMSIS-DSP quotient's normalization shift. For a ratio of
	 * exactly one, it returns 1 with shift 31; saturate that to Q1.31 unity. */
	if (shift > 0) {
		ratio = INT32_MAX;
	} else if (shift < 0) {
		ratio >>= -shift;
	}

	q31_t ratio_squared = q31_multiply(ratio, ratio);
	q31_t polynomial = 238609294; /* 1/9 in Q1.31 */
	polynomial = q31_multiply(ratio_squared, polynomial) - 306783378; /* -1/7 */
	polynomial = q31_multiply(ratio_squared, polynomial) + 429496730; /* 1/5 */
	polynomial = q31_multiply(ratio_squared, polynomial) - 715827883; /* -1/3 */
	polynomial = q31_multiply(ratio_squared, polynomial) + INT32_MAX;
	q31_t atan_q31 = q31_multiply(ratio, polynomial);

	/* Q1.31 to Q2.29 keeps the represented radian value unchanged. */
	angle_q29 = atan_q31 >> 2;
	if (abs_y > abs_x) {
		angle_q29 = PI_OVER_2_Q29 - angle_q29;
	}
	return negative ? -angle_q29 : angle_q29;
}
#endif


#define SIUL2_MSCR_SSS(x) (SIUL2_MSCR_SSS_0((x) & 0x01U)|SIUL2_MSCR_SSS_1(((x) >> 1) & 0x01U)\
		                  |SIUL2_MSCR_SSS_2(((x) >> 2) & 0x01U))

float calculage_atan(float gx, float gy)
{
#if IMPLEMENTATION == 1
	return atanf(gy/gx);
#endif

#if IMPLEMENTATION == 2
	float result;

	arm_atan2_f32(gy, gx, &result);
	return result;
#endif

#if IMPLEMENTATION == 3
	q31_t qgx;
	q31_t qgy;
	q31_t qresult;
	float result;

	arm_float_to_q31(&gx, &qgx, 1);
	arm_float_to_q31(&gy, &qgy, 1);arm_atan2_q31(qgy, qgx, &qresult);

	// it would need to map to Q2.29
	arm_q31_to_float(&qresult, &result, 1);
	return result;
#endif

#if IMPLEMENTATION == 4
	float x = gy/gx;
	return approx_arctan(x);
#endif

#if IMPLEMENTATION == 5
	q31_t qgx;
	q31_t qgy;
	float result;

	arm_float_to_q31(&gx, &qgx, 1);
	arm_float_to_q31(&gy, &qgy, 1);
	q31_t qresult = approx_arctan_q31(qgy, qgx);
	arm_q31_to_float(&qresult, &result, 1);

	return result;
#endif

#if IMPLEMENTATION == 6
	return get_angle(gx, gy);
#endif
}

int main(void)
{

	// CONFIGURE PTB21 as GPIO OUTPUT
	IP_SIUL2->MSCR[53] = SIUL2_MSCR_OBE(1)| SIUL2_MSCR_SSS(0);

#if IMPLEMENTATION == 6
	init_angle_table();
#endif

	// ATAN IMPLEMENTATION
	float gx[VAL_SIZE] = { 1.0f, 0.5f, -0.5f, 0.25f, -0.3f };
	float gy[VAL_SIZE] = { 1.0f, 1.0f, 0.5f, -0.5f, -0.1f };

	// LED ON
	IP_SIUL2->GPDO53 = 1U;

	for (int i = 0; i < 1000; i++)
	{
		for (int j = 0; j < VAL_SIZE; j++)
		{
			float result = calculage_atan(gx[j], gy[j]);
		}
	}

	// LED OFF
	IP_SIUL2->GPDO53 = 0U;

    while(1)
    {
    }
    return 0;
}
