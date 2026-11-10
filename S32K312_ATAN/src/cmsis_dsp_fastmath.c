/*
 * Build the CMSIS-DSP fast-math aggregation from the existing S32DS src folder.
 * Keeping this translation unit under src lets S32DS generate and clean its
 * build rules normally instead of treating vendor sources as a separate root.
 */
/* Q31 division and multiplication are used by the Q31 atan implementation. */
#include "../CMSIS-DSP/Source/BasicMathFunctions/arm_abs_q31.c"
#include "../CMSIS-DSP/Source/BasicMathFunctions/arm_mult_q31.c"
#include "../CMSIS-DSP/Source/BasicMathFunctions/arm_shift_q31.c"
#include "../CMSIS-DSP/Source/FastMathFunctions/FastMathFunctions.c"
#include "../CMSIS-DSP/Source/SupportFunctions/arm_float_to_q31.c"
#include "../CMSIS-DSP/Source/SupportFunctions/arm_q31_to_float.c"
