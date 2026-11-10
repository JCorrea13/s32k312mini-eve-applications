#include <math.h>

#define LUT_RESOLUTION 0.5f
#define OCTANT_MAX_ANGLE 45.0f
// 90 steps of 0.5 degrees + 1 entry for exactly 45 degrees
#define LUT_SIZE ((int)(OCTANT_MAX_ANGLE / LUT_RESOLUTION) + 1)

// Direct-mapped array acting as our perfect hash table
static float atan_octant_lut[LUT_SIZE];

/**
 * @brief Initializes the precalculated lookup table for the first octant [0, 45] degrees.
 */
void init_angle_table(void) {
    for (int i = 0; i < LUT_SIZE; i++) {
		// Map index linearly to ratio [0.0 to 1.0]
		float ratio = (float)i / (LUT_SIZE - 1);
		// Store the actual resulting angle in degrees
		atan_octant_lut[i] = atanf(ratio) * (180.0f / M_PI);
    }
}

/**
 * @brief Fast alpha angle resolution using octant reduction and a direct-mapped LUT.
 * @param gx X-component of the vector
 * @param gy Y-component of the vector
 * @return Angle in degrees [0.0, 360.0) with 0.5-degree precision
 */
float get_angle(float gx, float gy) {
    // Handle the origin singularity safely
    if (gx == 0.0f && gy == 0.0f) {
        return 0.0f;
    }

    // Extract signs and absolute values
    int sign_x = (gx >= 0.0f) ? 1 : -1;
    int sign_y = (gy >= 0.0f) ? 1 : -1;
    float abs_x = fabsf(gx);
    float abs_y = fabsf(gy);

    float octant_angle = 0.0f;
    int is_y_gt_x = (abs_y > abs_x);

    // Dynamic scale factor mapping [0.0, 1.0] ratio directly to LUT indices
    if (!is_y_gt_x) {
        // Octants 1, 4, 5, 8 (Ratio is gy/gx <= 1.0)
        float ratio = abs_y / abs_x;
        int lut_index = (int)((ratio * (LUT_SIZE - 1)) + 0.5f); // Rounding hash
        octant_angle = atan_octant_lut[lut_index];
    } else {
        // Octants 2, 3, 6, 7 (Ratio is gx/gy < 1.0)
        float ratio = abs_x / abs_y;
        int lut_index = (int)((ratio * (LUT_SIZE - 1)) + 0.5f); // Rounding hash
        octant_angle = 90.0f - atan_octant_lut[lut_index]; // Complementary angle
    }

    // Map the 0-90 degree internal representation back to the full 360 degree circle
    float full_angle = 0.0f;
    if (sign_x == 1 && sign_y == 1) {
        // Quadrant I
        full_angle = octant_angle;
    } else if (sign_x == -1 && sign_y == 1) {
        // Quadrant II
        full_angle = 180.0f - octant_angle;
    } else if (sign_x == -1 && sign_y == -1) {
        // Quadrant III
        full_angle = 180.0f + octant_angle;
    } else if (sign_x == 1 && sign_y == -1) {
        // Quadrant IV
        full_angle = 360.0f - octant_angle;
    }

    // Handle 360-degree wrap-around boundaries smoothly
    if (full_angle >= 360.0f) {
        full_angle -= 360.0f;
    }

    return full_angle;
}
