# C API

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

- `SOAP_C_UTFSTRING`: Enables UTF-8 parsing.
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

int main(void)
{
    struct soap *soap = NULL;

    int err = w21_config_new(
        &soap,
        SOAP_C_UTFSTRING | SOAP_XML_STRICT | SOAP_XML_IGNORENS,
        0
    );

    if (err != 0) {
        fprintf(stderr, "Unable to initialize Vortex21: %d\n", err);
        return err;
    }

    /*
     * Use `soap` for the appropriate Vortex21 parsing operations.
     */

    w21_config_free(&soap);
    return 0;
}
```

> `w21_config_new` initializes the instance; it does not parse a document. After initialization, use the appropriate Vortex21 parsing functions.

## Enabling the regex validator

`ENABLE_REGEX_VALIDATOR` is a private implementation flag and must not be passed directly to `w21_config_new`.

The public usage is:

```c
int err = w21_enable_input_rules_validator(soap);

if (err != 0) {
    /* Handle the validator initialization error. */
}
```

A complete example is available in [`examples/c/shared/main.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/main.c). 
