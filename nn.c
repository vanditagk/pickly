// SPDX-License-Identifier: MIT
/*
 * Copyright © 2026 Vandita Kulkarni
 *
 * Author: Vandita Kulkarni <vanditagkulkarni@hotmail.com> 
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nn.h"
#include "data.h"

/* ── Helpers ──────────────────────────────────────────────────────────────── */

static double sigmoid(double x)
{
	/* Clamp to avoid exp() overflow */
	if (x >  500.0)
		return 1.0;
	if (x < -500.0)
		return 0.0;
	return 1.0 / (1.0 + exp(-x));
}

static double sigmoid_derivative(double output)
{
	return output * (1.0 - output);
}

/* Simple LCG pseudo-random in [-0.5, 0.5] with fixed seed */
static double rand_weight(unsigned int *state)
{
	*state = (*state) * 1664525u + 1013904223u;
	return ((double)(*state) / (double)0xFFFFFFFFu) - 0.5;
}

/* ── Init ─────────────────────────────────────────────────────────────────── */

void nn_init(Network *net)
{
	unsigned int state = 42u;   /* fixed seed → reproducible results */

	for (int j = 0; j < N_HIDDEN; j++) {
		for (int i = 0; i < N_INPUTS; i++)
			net->hidden_w[j][i] = rand_weight(&state);
			net->hidden_b[j] = rand_weight(&state);
	}
	for (int j = 0; j < N_HIDDEN; j++)
		net->output_w[j] = rand_weight(&state);
	net->output_b = rand_weight(&state);
}

/* ── Forward pass ─────────────────────────────────────────────────────────── */

double nn_forward(const Network *net, const double x[N_INPUTS],
                  double hidden_out[N_HIDDEN])
{
	double h[N_HIDDEN];

	/* Hidden layer */
	for (int j = 0; j < N_HIDDEN; j++) {
		double raw = net->hidden_b[j];
		for (int i = 0; i < N_INPUTS; i++)
			raw += net->hidden_w[j][i] * x[i];
		h[j] = sigmoid(raw);
	}

	/* Copy to caller if requested */
	if (hidden_out)
		memcpy(hidden_out, h, N_HIDDEN * sizeof(double));

	/* Output neuron */
	double raw = net->output_b;
	for (int j = 0; j < N_HIDDEN; j++)
		raw += net->output_w[j] * h[j];

	return sigmoid(raw);
}

/* ── Training (backpropagation + gradient descent) ────────────────────────── */

void nn_train(Network *net, const Sample samples[N_SAMPLES])
{
	for (int epoch = 0; epoch < EPOCHS; epoch++) {
		for (int s = 0; s < N_SAMPLES; s++) {
			const double *x  = samples[s].x;
			double target = (double)samples[s].label;

			double h[N_HIDDEN];
			double pred = nn_forward(net, x, h);

			/* Output layer gradient */
			double out_grad = (pred - target) * sigmoid_derivative(pred);

			/* Hidden layer gradients */
			double h_grad[N_HIDDEN];
			for (int j = 0; j < N_HIDDEN; j++)
				h_grad[j] = sigmoid_derivative(h[j]) * net->output_w[j] * out_grad;

			/* Update output weights and bias */
			for (int j = 0; j < N_HIDDEN; j++)
				net->output_w[j] -= LR * out_grad * h[j];
			net->output_b -= LR * out_grad;

			/* Update hidden weights and biases */
			for (int j = 0; j < N_HIDDEN; j++) {
				for (int i = 0; i < N_INPUTS; i++)
					net->hidden_w[j][i] -= LR * h_grad[j] * x[i];
				net->hidden_b[j] -= LR * h_grad[j];
			}
		}

		/* Progress report every 2000 epochs */
		if (epoch % 2000 == 0) {
			double loss = 0.0;
			int acc  = nn_accuracy(net, samples);
			for (int s = 0; s < N_SAMPLES; s++) {
				double p = nn_forward(net, samples[s].x, NULL);
				double e = p - (double)samples[s].label;
				loss += e * e;
			}
			loss /= N_SAMPLES;
			printf("  Epoch %5d | Loss: %.4f | Accuracy: %d/%d\n",
				epoch, loss, acc, N_SAMPLES);
		}
	}
}

/* ── Accuracy ─────────────────────────────────────────────────────────────── */

int nn_accuracy(const Network *net, const Sample samples[N_SAMPLES])
{
	int correct = 0;
	for (int s = 0; s < N_SAMPLES; s++) {
		double p = nn_forward(net, samples[s].x, NULL);
		int predicted = p >= 0.5 ? 1 : 0;
		if (predicted == samples[s].label)
		correct++;
	}
	return correct;
}

/* ── Predict ──────────────────────────────────────────────────────────────── */

void nn_predict(const Network *net,
                const char *color, const char *print_,
                const char *fabric, const char *fit,
                const char *style)
{
	double x[N_INPUTS];
	encode(color, print_, fabric, fit, style, x);

	double prob = nn_forward(net, x, NULL);
	const char *verdict = prob >= 0.5 ? "BUY " : "SKIP";

	printf("  %s (%.0f%%)  —  %s, %s, %s, %s, %s\n",
		verdict, prob * 100.0, color, print_, fabric, fit, style);
}
