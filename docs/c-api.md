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

After successful initialization, release the instance by calling `w21_config_free(&soap)`.

### Example

```c
#include <stdio.h>
#include <Vortex21.h>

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

#### Output

```text
Example 01- Basic Initialization

Initializes a WISML instance. Returns err = 0 and Alloc'd pointer...

Free all WITSML 2.1 instance in memory.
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


## Reading WITSML 2.1 Objects

Vortex21 provides read functions for WITSML 2.1 objects. These functions validate and read an object from an XML buffer in memory or from a file.

The function name prefix `cw21rd` means:

- `cw`: C WITSML
- `21`: WITSML version 2.1
- `rd`: read

### Read from an XML buffer

```c
int cw21rd_<OBJECT_NAME>(
    struct soap *soap,
    const char *xml,
    size_t xml_len
);
```

| Parameter | Direction | Description |
|---|---|---|
| `soap` | Input | Vortex21 context initialized with `w21_config_new`. |
| `xml` | Input | Pointer to the XML data in memory. |
| `xml_len` | Input | Length of the XML data in bytes. |

### Read from file

```c
int cw21rd_<OBJECT_NAME>_from_file(
    struct soap *soap,
    const char *filename
);
```

| Parameter | Direction | Description |
|---|---|---|
| `soap` | Input | Vortex21 context initialized with `w21_config_new`. |
| `filename` | Input | Path to the XML file. |


| Return value | Description |
|---|---|
| `0` | The operation completed successfully. |
| Nonzero | An error occurred. |


| WITSML object | In-memory function | File function |
|---|---|---|
| `BhaRun` | `cw21rd_BhaRun` | `cw21rd_BhaRun_from_file` |
| `CementJob` | `cw21rd_CementJob` | `cw21rd_CementJob_from_file` |
| `CementJobEvaluation` | `cw21rd_CementJobEvaluation` | `cw21rd_CementJobEvaluation_from_file` |
| `Channel` | `cw21rd_Channel` | `cw21rd_Channel_from_file` |
| `ChannelKind` | `cw21rd_ChannelKind` | `cw21rd_ChannelKind_from_file` |
| `ChannelKindDictionary` | `cw21rd_ChannelKindDictionary` | `cw21rd_ChannelKindDictionary_from_file` |
| `ChannelSet` | `cw21rd_ChannelSet` | `cw21rd_ChannelSet_from_file` |
| `CuttingsGeology` | `cw21rd_CuttingsGeology` | `cw21rd_CuttingsGeology_from_file` |
| `CuttingsGeologyInterval` | `cw21rd_CuttingsGeologyInterval` | `cw21rd_CuttingsGeologyInterval_from_file` |
| `DepthRegImage` | `cw21rd_DepthRegImage` | `cw21rd_DepthRegImage_from_file` |
| `DownholeComponent` | `cw21rd_DownholeComponent` | `cw21rd_DownholeComponent_from_file` |
| `DrillReport` | `cw21rd_DrillReport` | `cw21rd_DrillReport_from_file` |
| `ErrorTerm` | `cw21rd_ErrorTerm` | `cw21rd_ErrorTerm_from_file` |
| `ErrorTermDictionary` | `cw21rd_ErrorTermDictionary` | `cw21rd_ErrorTermDictionary_from_file` |
| `FluidsReport` | `cw21rd_FluidsReport` | `cw21rd_FluidsReport_from_file` |
| `InterpretedGeology` | `cw21rd_InterpretedGeology` | `cw21rd_InterpretedGeology_from_file` |
| `InterpretedGeologyInterval` | `cw21rd_InterpretedGeologyInterval` | `cw21rd_InterpretedGeologyInterval_from_file` |
| `Log` | `cw21rd_Log` | `cw21rd_Log_from_file` |
| `LoggingToolKind` | `cw21rd_LoggingToolKind` | `cw21rd_LoggingToolKind_from_file` |
| `LoggingToolKindDictionary` | `cw21rd_LoggingToolKindDictionary` | `cw21rd_LoggingToolKindDictionary_from_file` |
| `MudLogReport` | `cw21rd_MudLogReport` | `cw21rd_MudLogReport_from_file` |
| `MudlogReportInterval` | `cw21rd_MudlogReportInterval` | `cw21rd_MudlogReportInterval_from_file` |
| `OpsReport` | `cw21rd_OpsReport` | `cw21rd_OpsReport_from_file` |
| `PPFGChannel` | `cw21rd_PPFGChannel` | `cw21rd_PPFGChannel_from_file` |
| `PPFGChannelSet` | `cw21rd_PPFGChannelSet` | `cw21rd_PPFGChannelSet_from_file` |
| `PPFGLog` | `cw21rd_PPFGLog` | `cw21rd_PPFGLog_from_file` |
| `Rig` | `cw21rd_Rig` | `cw21rd_Rig_from_file` |
| `RigUtilization` | `cw21rd_RigUtilization` | `cw21rd_RigUtilization_from_file` |
| `Risk` | `cw21rd_Risk` | `cw21rd_Risk_from_file` |
| `ShowEvaluation` | `cw21rd_ShowEvaluation` | `cw21rd_ShowEvaluation_from_file` |
| `ShowEvaluationInterval` | `cw21rd_ShowEvaluationInterval` | `cw21rd_ShowEvaluationInterval_from_file` |
| `StimJob` | `cw21rd_StimJob` | `cw21rd_StimJob_from_file` |
| `StimJobStage` | `cw21rd_StimJobStage` | `cw21rd_StimJobStage_from_file` |
| `StimPerforationCluster` | `cw21rd_StimPerforationCluster` | `cw21rd_StimPerforationCluster_from_file` |
| `SurveyProgram` | `cw21rd_SurveyProgram` | `cw21rd_SurveyProgram_from_file` |
| `Target` | `cw21rd_Target` | `cw21rd_Target_from_file` |
| `ToolErrorModel` | `cw21rd_ToolErrorModel` | `cw21rd_ToolErrorModel_from_file` |
| `ToolErrorModelDictionary` | `cw21rd_ToolErrorModelDictionary` | `cw21rd_ToolErrorModelDictionary_from_file` |
| `Trajectory` | `cw21rd_Trajectory` | `cw21rd_Trajectory_from_file` |
| `TrajectoryStation` | `cw21rd_TrajectoryStation` | `cw21rd_TrajectoryStation_from_file` |
| `Tubular` | `cw21rd_Tubular` | `cw21rd_Tubular_from_file` |
| `WeightingFunction` | `cw21rd_WeightingFunction` | `cw21rd_WeightingFunction_from_file` |
| `WeightingFunctionDictionary` | `cw21rd_WeightingFunctionDictionary` | `cw21rd_WeightingFunctionDictionary_from_file` |
| `Well` | `cw21rd_Well` | `cw21rd_Well_from_file` |
| `Wellbore` | `cw21rd_Wellbore` | `cw21rd_Wellbore_from_file` |
| `WellboreCompletion` | `cw21rd_WellboreCompletion` | `cw21rd_WellboreCompletion_from_file` |
| `WellboreGeology` | `cw21rd_WellboreGeology` | `cw21rd_WellboreGeology_from_file` |
| `WellboreGeometry` | `cw21rd_WellboreGeometry` | `cw21rd_WellboreGeometry_from_file` |
| `WellboreGeometrySection` | `cw21rd_WellboreGeometrySection` | `cw21rd_WellboreGeometrySection_from_file` |
| `WellboreMarker` | `cw21rd_WellboreMarker` | `cw21rd_WellboreMarker_from_file` |
| `WellboreMarkerSet` | `cw21rd_WellboreMarkerSet` | `cw21rd_WellboreMarkerSet_from_file` |
| `WellCMLedger` | `cw21rd_WellCMLedger` | `cw21rd_WellCMLedger_from_file` |
| `WellCompletion` | `cw21rd_WellCompletion` | `cw21rd_WellCompletion_from_file` |

### Example (Read from file)

```c
#include <stdio.h>
#include <Vortex21.h>

void print_error_detail(struct soap *);

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;

  // [1. Initialize]
  struct soap *soap = NULL; // Pointer must be initialized to NULL

  fprintf(stdout, "\nExample: 02- Read from file\n");

  int err = w21_config_new(
    &soap,
    SOAP_XML_STRICT | SOAP_XML_IGNORENS,
    0
  );

  if (err != 0) {
    fprintf(stderr, "\nUnable to initialize Vortex21");
    W21_ERROR_DETAIL *err_detail = w21_get_error_detail(err); // Get detailed error description. soap pointer is NULL. We must know what is happening
    (err_detail)?fprintf(stderr, "\nError: %d\nType: %s\nDetail: %s\n", err, err_detail->tag, err_detail->detail):fprintf(stderr, "\nUnknown error %d\n", err);
    return err;
  }

  // Optional. Very restrict mode. Validates rdw212__UuidString, rdw212__QualifiedType and rdw212__TimeZone
  if ((err = w21_enable_input_rules_validator(soap))) {
    print_error_detail(soap);
    goto main_exit;
  }

  // [2. Validate] -> Validate WITSML 2.1 XML input File or String (structure / schema / rules)

  // if ((err = cw21rd_Log(soap, xml_string, xml_string_len))) // From memory
  if ((err = cw21rd_Log_from_file(soap, "examples/c/shared/Log.xml"))) { // From file
    fprintf(stdout, "\nUnable to open Log.xml");
    print_error_detail(soap);
    goto main_exit;
  }

  fprintf(stdout, "\nFile Log.xml validated successfully !\n");

  const char *object_name = w21_get_input_object_name(soap);
  fprintf(stdout, "Object name: %s", (object_name)?(object_name):"Unknown object");

  //[3. Parse]
  // Parsing code goes here

  //[4. Recycle]
  // Recycle code goes here

main_exit:

  //[5. Finalize]
  fprintf(stdout, "\nFree all WITSML 2.1 instance in memory.\n");
  w21_config_free(&soap);

  return err;
}

void print_error_detail(struct soap *soap)
{
   fprintf(
     stderr,
     "\nError: %d"
     "\nError detail: %s"
     "\nXML Error detail: %s\n",
     W21_ERROR(soap),
     W21_DETAIL_MSG(soap),
     W21_XML_DETAIL_MSG(soap)
   );
}

```

#### Output

```text
Example: 02- Read from file

File Log.xml validated successfully !
Object name: Log
Free all WITSML 2.1 instance in memory.
```

Read from file example is available in [`examples/c/shared/02_read_from_file.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/02_read_from_file.c).

### Example (Read from stream)

```c
#include <stdio.h>
#include "bha_run.h"
#include <Vortex21.h>

void print_error_detail(struct soap *);

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;

  // [1. Initialize]
  struct soap *soap = NULL; // Pointer must be initialized to NULL

  fprintf(stdout, "\nExample: 03- Read from stream\n");

  int err = w21_config_new(
    &soap,
    SOAP_XML_STRICT | SOAP_XML_IGNORENS,
    0
  );

  if (err != 0) {
    fprintf(stderr, "\nUnable to initialize Vortex21");
    W21_ERROR_DETAIL *err_detail = w21_get_error_detail(err); // Get detailed error description. soap pointer is NULL. We must know what is happening
    (err_detail)?fprintf(stderr, "\nError: %d\nType: %s\nDetail: %s\n", err, err_detail->tag, err_detail->detail):fprintf(stderr, "\nUnknown error %d\n", err);
    return err;
  }

  // Optional. Very restrict mode. Validates rdw212__UuidString, rdw212__QualifiedType and rdw212__TimeZone
  if ((err = w21_enable_input_rules_validator(soap))) {
    print_error_detail(soap);
    goto main_exit;
  }

  // [2. Validate] -> Validate WITSML 2.1 XML input File or String (structure / schema / rules)

   if ((err = cw21rd_BhaRun(soap, BHARUN_OBJ, BHARUN_OBJ_LEN))) { // From memory
  //if ((err = cw21rd_BhaRun_from_file(soap, "examples/c/shared/BhaRun.xml"))) { // From file
    fprintf(stdout, "\nUnable reading from stream");
    print_error_detail(soap);
    goto main_exit;
  }

  fprintf(stdout, "\nStream BhaRun validated successfully !\n");

  const char *object_name = w21_get_input_object_name(soap);
  fprintf(stdout, "Object name: %s", (object_name)?(object_name):"Unknown object");


  //[3. Parse]
  // Parsing code goes here

  //[4. Recycle]
  // Recycle code goes here

main_exit:

  //[5. Finalize]
  fprintf(stdout, "\nFree all WITSML 2.1 instance in memory.\n");
  w21_config_free(&soap);

  return err;
}

void print_error_detail(struct soap *soap)
{
   fprintf(
     stderr,
     "\nError: %d"
     "\nError detail: %s"
     "\nXML Error detail: %s\n",
     W21_ERROR(soap),
     W21_DETAIL_MSG(soap),
     W21_XML_DETAIL_MSG(soap)
   );
}
```

#### Output

```text
Example: 03- Read from stream

Stream BhaRun validated successfully !
Object name: BhaRun
Free all WITSML 2.1 instance in memory.
```

Read from file example is available in [`examples/c/shared/03_read_from_stream.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/03_read_from_stream.c).

