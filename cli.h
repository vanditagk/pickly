// SPDX-License-Identifier: MIT
/*
 * Copyright © 2026 Vandita Kulkarni
 *
 * Author: Vandita Kulkarni <vanditagkulkarni@hotmail.com> 
 */
#ifndef CLI_H
#define CLI_H

#include "nn.h"

/*
 * cli_run()
 * Handles all command line argument parsing and dispatches to nn_predict().
 *
 * argc / argv are passed straight from main().
 *
 * Behaviour:
 *   argc == 1  — no args, run built-in examples
 *   argc == 6  — 5 shirt fields provided, predict that shirt
 *   otherwise  — print usage and return 1
 *
 * Returns 0 on success, 1 on bad arguments.
 */
int cli_run(const Network *net, int argc, char *argv[]);

#endif /* CLI_H */
