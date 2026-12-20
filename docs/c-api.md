# C API

## Execution Lifecycle & Memory Model

Vortex21 follows an explicit **5-stage pipeline** backed by an **recycling model**. Instead of allocating and freeing parser state per document, callers initialize a single `struct soap *` context once and recycle its internal memory pool across multiple validation and parsing cycles.

```text
    [1. Initialize] ──► w21_config_new(&soap, ...)
           │            (Optional: w21_enable_input_rules_validator(soap))
           ▼
┌─► [2. Validate] ────► Validate WITSML 2.1 XML input (structure / schema / rules)
│          │
│          ├── (Invalid) ─────────────────────────────┐
│          ▼ (Valid)                                  │
│   [3. Parse] ───────► Parse WITSML 2.1 XML to BSON or JSON (+ optional statistics)
│          │                                          │
│          ▼◄─────────────────────────────────────────┘
└── [4. Recycle] ─────► Reset internal memory arena without OS free/GC overhead
           │
           ▼ (when finished processing batch)
    [5. Finalize] ────► w21_config_free(&soap)
```

## `w21_config_new`

```c
int w21_config_new(
    struct soap **soap,
    uint64_t input_config,
    uint64_t output_config
);
```

Initializes a Vortex21 instance and allocates the `soap` structure.

### Parameters

| Parameter | Direction | Description |
|---|---|---|
| `soap` | Output | Address of a `struct soap *` pointer. On success, it receives the allocated instance. Initialize the pointer to `NULL` before the call. |
| `input_config` | Input | Input and parsing configuration flags. Combine multiple flags with the bitwise OR operator (`\|`). |
| `output_config` | Input | Output configuration flags. This parameter is under development and should currently be `0`. |

Example input flags:

- `SOAP_XML_STRICT`: Enables strict XML handling.
- `SOAP_XML_IGNORENS`: Ignores XML namespaces.

### Return value

Returns `0` on success. A nonzero value indicates an initialization error.

### Lifecycle

After successful initialization, release the instance by calling `w21_config_free(&soap)`. Do not release the structure directly with `free()`.

### Example

```c
#include <stdio.h>
#include <w21_config.h>
#include <w21_errors.h>

int main(void)
{
    struct soap *soap = NULL; // Pointer must be initialized to NULL

    fprintf(stdout, "\nExample 01- Basic Initialization\n");

    fprintf(stdout, "\nInitializes a WISML instance. Returns err = 0 and Alloc'd pointer...\n");

    int err = w21_config_new(
        &soap,
        SOAP_XML_STRICT | SOAP_XML_IGNORENS,
        0
    );

    if (err != 0) {
        fprintf(stderr, "\nUnable to initialize Vortex21");
        W21_ERROR_DETAIL *err_detail = w21_get_error_detail(err); // Get detailed error description
        (err_detail)?fprintf(stderr, "\nError: %d\nType: %s\nDetail: %s\n", err, err_detail->tag, err_detail->detail):fprintf(stderr, "\nUnknown error %d\n", err);
        return err;
    }

    /*
     * Use `soap` for the appropriate Vortex21 parsing operations.
     */

    // Free all WITSML 2.1 instance in memory.
    fprintf(stdout, "\nFree all WITSML 2.1 instance in memory.\n");
    w21_config_free(&soap);
    return 0;
}
```

> `w21_config_new` initializes the instance; it does not parse a document. After initialization, use the appropriate Vortex21 parsing functions.

## Enabling the regex validator

The public usage is:

```c
int err = w21_enable_input_rules_validator(soap);

if (err != 0) {
    /* Handle the validator initialization error. */
}
```

A complete example is available in [`examples/c/shared/main.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/main.c).

