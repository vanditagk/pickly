// SPDX-License-Identifier: MIT
/*
 * Copyright © 2026 Vandita Kulkarni
 *
 * Author: Vandita Kulkarni <vanditagkulkarni@hotmail.com> 
 */
#include <stdio.h>
#include "cli.h"
#include "nn.h"

/* ── Usage ────────────────────────────────────────────────────────────────── */

static void print_usage(const char *prog)
{
	printf("Usage:\n");
	printf("  %s                          — run built-in examples\n", prog);
	printf("  %s <color> <print> <fabric> <fit> <style>\n", prog);
	printf("                              — predict a single shirt\n\n");
	printf("Field values:\n");
	printf("  color  : Orange | White | Black | Blue | Red | Green | Other\n");
	printf("  print  : Dinosaur | None | Abstract | Text/logo\n");
	printf("  fabric : \"Soft cotton\" | Polyester | \"Rough cotton\" | Blend\n");
	printf("  fit    : Regular | Slim | \"Too tight\" | \"Too loose\"\n");
	printf("  style  : \"Regular t-shirt\" | Sleeveless | \"Button shirt\"\n\n");
	printf("Example:\n");
	printf("  %s Orange Dinosaur \"Soft cotton\" Regular \"Regular t-shirt\"\n", prog);
}

/* ── Built-in examples ────────────────────────────────────────────────────── */

static void run_examples(const Network *net)
{
	printf("── Built-in examples ──\n");
	nn_predict(net, "Orange", "None",     "Rough cotton", "Regular",   "Regular t-shirt");
	nn_predict(net, "Orange", "Dinosaur", "Soft cotton",  "Regular",   "Button shirt");
	nn_predict(net, "White",  "Dinosaur", "Blend",        "Regular",   "Regular t-shirt");
	nn_predict(net, "Blue",   "None",     "Soft cotton",  "Too tight", "Regular t-shirt");
	nn_predict(net, "Orange", "Dinosaur", "Soft cotton",  "Regular",   "Regular t-shirt");
}

/* ── Entry point ──────────────────────────────────────────────────────────── */

int cli_run(const Network *net, int argc, char *argv[])
{
	if (argc == 1) {
		run_examples(net);
		return 0;
	}

	if (argc == 6) {
		nn_predict(net, argv[1], argv[2], argv[3], argv[4], argv[5]);
	return 0;
	}

	printf("Error: expected 5 arguments, got %d.\n\n", argc - 1);
	print_usage(argv[0]);
	return 1;
}
