// SPDX-License-Identifier: MIT
/*
 * Copyright © 2026 Vandita Kulkarni
 *
 * Author: Vandita Kulkarni <vanditagkulkarni@hotmail.com> 
 */
#include <string.h>
#include "data.h"

/* ── Encoding ─────────────────────────────────────────────────────────────── */

void encode(const char *color, const char *print_,
	    const char *fabric, const char *fit,
	    const char *style,  double out[N_INPUTS])
{
	out[0] = strcmp(color,  "Orange")       == 0 ? 1.0 : 0.0;
	out[1] = strcmp(print_, "Dinosaur")     == 0 ? 1.0 : 0.0;
	out[2] = strcmp(fabric, "Soft cotton")  == 0 ? 1.0 : 0.0;
	out[3] = strcmp(fit,    "Regular")      == 0 ? 1.0 : 0.0;
	out[4] = strcmp(style,  "Button shirt") == 0 ? 1.0 : 0.0;
}

/* ── Hardcoded training data ──────────────────────────────────────────────── */
/*
 * Each row: { color, print, fabric, fit, style, label }
 * Rules learned:
 *   Orange → BUY  (any fabric, any print)
 *   Dino   → BUY  (any color, any fabric)
 *   Button → SKIP (overrides everything)
 */

typedef struct {
	const char *color, *print, *fabric, *fit, *style;
	int label;
} RawRow;

static const RawRow raw[N_SAMPLES] = {
	/* ── YES: orange shirts (any fabric, any print) ── */
	{ "Orange", "Dinosaur",  "Soft cotton",  "Regular",   "Regular t-shirt", 1 },
	{ "White",  "Dinosaur",  "Soft cotton",  "Regular",   "Regular t-shirt", 1 },
	{ "Orange", "Dinosaur",  "Soft cotton",  "Regular",   "Sleeveless",      1 },
	{ "Black",  "Dinosaur",  "Soft cotton",  "Regular",   "Regular t-shirt", 1 },
	{ "Blue",   "Dinosaur",  "Soft cotton",  "Regular",   "Regular t-shirt", 1 },
	{ "Red",    "Dinosaur",  "Soft cotton",  "Regular",   "Regular t-shirt", 1 },
	{ "Green",  "Dinosaur",  "Soft cotton",  "Regular",   "Regular t-shirt", 1 },
	{ "Orange", "Dinosaur",  "Polyester",    "Regular",   "Regular t-shirt", 1 },
	{ "Black",  "Dinosaur",  "Blend",        "Regular",   "Regular t-shirt", 1 },
	{ "Orange", "None",      "Soft cotton",  "Regular",   "Regular t-shirt", 1 },
	{ "Orange", "None",      "Polyester",    "Regular",   "Regular t-shirt", 1 },
	{ "Orange", "Abstract",  "Blend",        "Regular",   "Regular t-shirt", 1 },
	{ "Orange", "None",      "Rough cotton", "Regular",   "Regular t-shirt", 1 },
	/* ── NO: button shirts (override everything) ── */
	{ "Orange", "Dinosaur",  "Soft cotton",  "Regular",   "Button shirt",    0 },
	{ "White",  "Dinosaur",  "Soft cotton",  "Regular",   "Button shirt",    0 },
	{ "Orange", "None",      "Soft cotton",  "Regular",   "Button shirt",    0 },
	{ "White",  "None",      "Blend",        "Regular",   "Button shirt",    0 },
	{ "Green",  "Abstract",  "Polyester",    "Too loose", "Button shirt",    0 },
	/* ── NO: not orange, not dino ── */
	{ "Blue",   "None",      "Polyester",    "Regular",   "Regular t-shirt", 0 },
	{ "Black",  "Text/logo", "Rough cotton", "Regular",   "Regular t-shirt", 0 },
	{ "Red",    "Abstract",  "Polyester",    "Slim",      "Regular t-shirt", 0 },
	/* ── NO: bad fit ── */
	{ "White",  "None",      "Soft cotton",  "Too tight", "Regular t-shirt", 0 },
	{ "Blue",   "None",      "Soft cotton",  "Too loose", "Regular t-shirt", 0 },
};

void load_dataset(Sample samples[N_SAMPLES])
{
	for (int i = 0; i < N_SAMPLES; i++) {
		encode(raw[i].color, raw[i].print, raw[i].fabric,
		raw[i].fit,   raw[i].style, samples[i].x);
		samples[i].label = raw[i].label;
	}
}
