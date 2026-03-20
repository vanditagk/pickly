# Pickly

A minimal neural network written in pure C that learns to predict whether a kid will want to buy a shirt — based on color, print, fabric, fit, and style.

Built from scratch with no external libraries. Just C99 and `math.h`.

---

## What it does

The network learns from labeled examples (shirts marked BUY or SKIP) and figures out the rules on its own:

- **Orange** shirt → BUY (any fabric, any print)
- **Dinosaur** print → BUY (any color, any fabric)
- **Button shirt** → SKIP (overrides everything else)

It is a **multilayer perceptron (MLP)** — the most fundamental type of neural network — trained with backpropagation and gradient descent.

---

## Project structure

```
pickly/
├── main.c      Entry point — loads data, trains, calls cli
├── cli.h       Command line interface declarations
├── cli.c       Argument parsing and usage printing
├── nn.h        Network type and function declarations
├── nn.c        Forward pass, backpropagation, training loop
├── data.h      Sample type and constants
├── data.c      Feature encoding and hardcoded training data
├── Makefile    Build configuration
└── LICENSE     MIT
```

---

## Build and run

Requirements: GCC and Make on Linux or macOS.

```bash
# Clone the repo
git clone https://github.com/your-username/pickly.git
cd pickly

# Build
make

# Run
./pickly

# Or both at once
make run

# Clean build artifacts
make clean
```

Expected output:

```
Loaded 23 training examples.

Training...

  Epoch     0 | Loss: 0.2642 | Accuracy: 10/23
  Epoch  2000 | Loss: 0.0001 | Accuracy: 23/23
  Epoch  4000 | Loss: 0.0000 | Accuracy: 23/23
  Epoch  6000 | Loss: 0.0000 | Accuracy: 23/23
  Epoch  8000 | Loss: 0.0000 | Accuracy: 23/23

Final accuracy: 23/23

── New shirt predictions ──
  BUY  (99%)  —  Orange, None, Rough cotton, Regular, Regular t-shirt
  SKIP (1%)   —  Orange, Dinosaur, Soft cotton, Regular, Button shirt
  BUY  (99%)  —  White, Dinosaur, Blend, Regular, Regular t-shirt
  SKIP (0%)   —  Blue, None, Soft cotton, Too tight, Regular t-shirt
  BUY  (100%) —  Orange, Dinosaur, Soft cotton, Regular, Regular t-shirt
```

---

## Network architecture

```
Input layer        Hidden layer       Output layer
(5 features)       (4 neurons)        (1 neuron)

is_orange     ──┐
is_dino       ──┼──► [H1] ──┐
is_soft_cot   ──┤   [H2] ──┼──► [OUT] → buy probability (0–1)
is_reg_fit    ──┤   [H3] ──┤
is_button     ──┘   [H4] ──┘
```

- **29 total parameters** — 20 hidden weights + 4 hidden biases + 4 output weights + 1 output bias
- **Sigmoid activation** on every neuron
- **Mean squared error** loss
- **Learning rate:** 0.5
- **Epochs:** 10,000

---

## Adding new training examples

Open `data.c` and add a row to the `raw[]` array:

```c
{ "Orange", "Stripes", "Soft cotton", "Regular", "Regular t-shirt", 1 },
```

Fields in order: `color`, `print`, `fabric`, `fit`, `style`, `label` (1 = BUY, 0 = SKIP).

Then update the sample count in `data.h`:

```c
#define N_SAMPLES  24   /* was 23 */
```

Rebuild with `make` and run again.

---

## Predicting a shirt from the command line

Pass the 5 shirt properties as arguments directly when running:

```bash
./pickly <color> <print> <fabric> <fit> <style>
```

Example:

```bash
./pickly Orange Dinosaur "Soft cotton" Regular "Regular t-shirt"
  BUY (100%)  —  Orange, Dinosaur, Soft cotton, Regular, Regular t-shirt
```

Field values:

```
color  : Orange | White | Black | Blue | Red | Green | Other
print  : Dinosaur | None | Abstract | Text/logo
fabric : "Soft cotton" | Polyester | "Rough cotton" | Blend
fit    : Regular | Slim | "Too tight" | "Too loose"
style  : "Regular t-shirt" | Sleeveless | "Button shirt"
```

Running with no arguments prints the built-in examples:

```bash
./pickly
```

---

## License

MIT — see [LICENSE](LICENSE).
