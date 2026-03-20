// SPDX-License-Identifier: MIT
/*
 * Copyright © 2026 Vandita Kulkarni
 *
 * Author: Vandita Kulkarni <vanditagkulkarni@hotmail.com> 
 */
#ifndef DATA_H
#define DATA_H

#define N_INPUTS   5
#define N_SAMPLES  23

/* One training example: encoded features + label */
typedef struct {
	double x[N_INPUTS];
	int label; /* 1 = BUY, 0 = SKIP */
} Sample;

/*
 * encode()
 * Converts shirt properties into a binary feature vector.
 *
 * Features:
 *   [0] is_orange       1.0 if color == "Orange",      else 0.0
 *   [1] is_dino         1.0 if print == "Dinosaur",    else 0.0
 *   [2] is_soft_cotton  1.0 if fabric == "Soft cotton", else 0.0
 *   [3] is_regular_fit  1.0 if fit == "Regular",        else 0.0
 *   [4] is_button       1.0 if style == "Button shirt", else 0.0
 */
void encode(const char *color, const char *print_,
	    const char *fabric, const char *fit,
	    const char *style,  double out[N_INPUTS]);

/*
 * load_dataset()
 * Fills `samples` with all N_SAMPLES hardcoded training examples.
 */
void load_dataset(Sample samples[N_SAMPLES]);

#endif /* DATA_H */
