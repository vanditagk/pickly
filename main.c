// SPDX-License-Identifier: MIT
/*
 * Copyright © 2026 Vandita Kulkarni
 *
 * Author: Vandita Kulkarni <vanditagkulkarni@hotmail.com> 
 */
#include <stdio.h>

#include "data.h"
#include "nn.h"
#include "cli.h"

int main(int argc, char *argv[])
{
	/* ── Load data ── */
	Sample samples[N_SAMPLES];
	load_dataset(samples);

	/* ── Build and train network ── */
	Network net;
	nn_init(&net);
	nn_train(&net, samples);

	int acc = nn_accuracy(&net, samples);
	printf("Training complete — accuracy: %d/%d\n\n", acc, N_SAMPLES);

	/* ── Handle command line ── */
	return cli_run(&net, argc, argv);
}
