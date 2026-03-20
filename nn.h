// SPDX-License-Identifier: MIT
/*
 * Copyright © 2026 Vandita Kulkarni
 *
 * Author: Vandita Kulkarni <vanditagkulkarni@hotmail.com> 
 */
#ifndef NN_H
#define NN_H

#include "data.h"

#define N_HIDDEN  4   /* number of hidden neurons           */
#define LR        0.5 /* learning rate                      */
#define EPOCHS    10000

/*
 * Network weights and biases.
 *
 * Architecture: N_INPUTS → N_HIDDEN → 1 output
 *
 *   hidden_w[j][i]  weight from input i  to hidden neuron j
 *   hidden_b[j]     bias of hidden neuron j
 *   output_w[j]     weight from hidden neuron j to output
 *   output_b        bias of output neuron
 *
 * Total parameters: N_HIDDEN*N_INPUTS + N_HIDDEN + N_HIDDEN + 1 = 29
 */
typedef struct {
	double hidden_w[N_HIDDEN][N_INPUTS];
	double hidden_b[N_HIDDEN];
	double output_w[N_HIDDEN];
	double output_b;
} Network;

/* Initialise all weights to small random values (seed fixed for reproducibility) */
void nn_init(Network *net);

/*
 * nn_forward()
 * Runs one shirt through the network.
 * Returns the buy probability (0.0–1.0).
 * If hidden_out is non-NULL, it is filled with the 4 hidden neuron outputs
 * (needed by backprop during training).
 */
double nn_forward(const Network *net, const double x[N_INPUTS],
		  double hidden_out[N_HIDDEN]);

/*
 * nn_train()
 * Runs EPOCHS of gradient descent over the full dataset.
 * Prints progress every 2000 epochs.
 */
void nn_train(Network *net, const Sample samples[N_SAMPLES]);

/*
 * nn_accuracy()
 * Returns the number of correctly classified samples.
 */
int nn_accuracy(const Network *net, const Sample samples[N_SAMPLES]);

/*
 * nn_predict()
 * Prints BUY/SKIP verdict for a shirt described in plain English.
 */
void nn_predict(const Network *net,
		const char *color, const char *print_,
		const char *fabric, const char *fit,
		const char *style);

#endif /* NN_H */
