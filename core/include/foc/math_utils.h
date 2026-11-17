#ifndef FOC_MATH_UTILS_H
#define FOC_MATH_UTILS_H

/**
 * @brief Clamp a value to the closed range [lo, hi].
 *
 * @param x  Value to clamp.
 * @param lo Lower bound.
 * @param hi Upper bound. Must be >= lo.
 * @return lo if x < lo, hi if x > hi, otherwise x.
 */
float foc_clampf(float x, float lo, float hi);

#endif /* FOC_MATH_UTILS_H */
