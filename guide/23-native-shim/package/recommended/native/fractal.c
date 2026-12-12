/* The only part that really has to be fast.
 *
 * Plain C: it knows nothing about Arturo. Numbers & memory come in,
 * numbers come out - the simpler it is, the simpler its signature.
 */
#include <stdint.h>

#ifdef _WIN32
#define PUBLIC __declspec(dllexport)
#else
#define PUBLIC
#endif

/* for each point: how many steps before it escapes (or `limit`, if it doesn't) */
PUBLIC void mandelbrot(int32_t *out, int32_t width, int32_t height,
                       double left, double top, double step, int32_t limit)
{
    for (int32_t row = 0; row < height; row++) {
        for (int32_t col = 0; col < width; col++) {
            double cr = left + col * step, ci = top + row * step * 2.0;
            double zr = 0.0, zi = 0.0;
            int32_t n = 0;
            while (n < limit && zr * zr + zi * zi <= 4.0) {
                double next = zr * zr - zi * zi + cr;
                zi = 2.0 * zr * zi + ci;
                zr = next;
                n++;
            }
            out[row * width + col] = n;
        }
    }
}
