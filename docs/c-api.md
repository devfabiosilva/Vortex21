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

### Getting the Name of the Read Object

Use `w21_get_input_object_name()` to get the name of the WITSML 2.1 object read and validated by a `cw21rd_<OBJECT_NAME>()` or `cw21rd_<OBJECT_NAME>_from_file()` function. Call it after a successful read. The returned string contains the validated object's name (for example, `"Log"`).

```c
const char *w21_get_input_object_name(struct soap *soap);
```

| Return value | Description |
|---|---|
| Non-`NULL` string | Name of the WITSML 2.1 object that was successfully read and validated. |
| `NULL` | An error occurred, or no object has been successfully read yet (including before reading an object). |

The function reports the object name after the read-and-validation step; BSON/JSON parsing is not required to obtain the name. Check the read function's return code before relying on the name. Recycling the context clears the current document state, so call the getter again only after the next successful read.

```c
#include <stdio.h>

int err = cw21rd_Log_from_file(soap, "examples/c/shared/Log.xml");
if (err == 0) {
    const char *object_name = w21_get_input_object_name(soap);
    if (object_name != NULL) {
        printf("Validated object: %s\n", object_name);
    }
}

// Recycle before reusing the context for another document.
w21_recycle(soap);

// The same getter can be used after reading an object from memory.
err = cw21rd_BhaRun(soap, xml, xml_len);
if (err == 0) {
    const char *object_name = w21_get_input_object_name(soap);
    if (object_name != NULL) {
        printf("Validated object: %s\n", object_name);
    }
}
```

See [`examples/c/shared/08_object_name.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/08_object_name.c) for the complete example.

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

## Parsing WITSML 2.1 Objects to BSON/JSON

After a WITSML 2.1 object has been read and validated with a `cw21rd_*` function, use the corresponding `bson_read_*21` function to parse the object into the BSON representation held by the Vortex21 context.

```c
int bson_read_<OBJECT_NAME>21(struct soap *soap);
```

Pass the same `soap` context used to read and validate the object. Replace `<OBJECT_NAME>` with the WITSML object name.

| WITSML object | Parsing function |
|---|---|
| `BhaRun` | `bson_read_BhaRun21` |
| `CementJob` | `bson_read_CementJob21` |
| `CementJobEvaluation` | `bson_read_CementJobEvaluation21` |
| `Channel` | `bson_read_Channel21` |
| `ChannelKind` | `bson_read_ChannelKind21` |
| `ChannelKindDictionary` | `bson_read_ChannelKindDictionary21` |
| `ChannelSet` | `bson_read_ChannelSet21` |
| `CuttingsGeology` | `bson_read_CuttingsGeology21` |
| `CuttingsGeologyInterval` | `bson_read_CuttingsGeologyInterval21` |
| `DepthRegImage` | `bson_read_DepthRegImage21` |
| `DownholeComponent` | `bson_read_DownholeComponent21` |
| `DrillReport` | `bson_read_DrillReport21` |
| `ErrorTerm` | `bson_read_ErrorTerm21` |
| `ErrorTermDictionary` | `bson_read_ErrorTermDictionary21` |
| `FluidsReport` | `bson_read_FluidsReport21` |
| `InterpretedGeology` | `bson_read_InterpretedGeology21` |
| `InterpretedGeologyInterval` | `bson_read_InterpretedGeologyInterval21` |
| `Log` | `bson_read_Log21` |
| `LoggingToolKind` | `bson_read_LoggingToolKind21` |
| `LoggingToolKindDictionary` | `bson_read_LoggingToolKindDictionary21` |
| `MudLogReport` | `bson_read_MudLogReport21` |
| `MudlogReportInterval` | `bson_read_MudlogReportInterval21` |
| `OpsReport` | `bson_read_OpsReport21` |
| `PPFGChannel` | `bson_read_PPFGChannel21` |
| `PPFGChannelSet` | `bson_read_PPFGChannelSet21` |
| `PPFGLog` | `bson_read_PPFGLog21` |
| `Rig` | `bson_read_Rig21` |
| `RigUtilization` | `bson_read_RigUtilization21` |
| `Risk` | `bson_read_Risk21` |
| `ShowEvaluation` | `bson_read_ShowEvaluation21` |
| `ShowEvaluationInterval` | `bson_read_ShowEvaluationInterval21` |
| `StimJob` | `bson_read_StimJob21` |
| `StimJobStage` | `bson_read_StimJobStage21` |
| `StimPerforationCluster` | `bson_read_StimPerforationCluster21` |
| `SurveyProgram` | `bson_read_SurveyProgram21` |
| `Target` | `bson_read_Target21` |
| `ToolErrorModel` | `bson_read_ToolErrorModel21` |
| `ToolErrorModelDictionary` | `bson_read_ToolErrorModelDictionary21` |
| `Trajectory` | `bson_read_Trajectory21` |
| `TrajectoryStation` | `bson_read_TrajectoryStation21` |
| `Tubular` | `bson_read_Tubular21` |
| `WeightingFunction` | `bson_read_WeightingFunction21` |
| `WeightingFunctionDictionary` | `bson_read_WeightingFunctionDictionary21` |
| `Well` | `bson_read_Well21` |
| `Wellbore` | `bson_read_Wellbore21` |
| `WellboreCompletion` | `bson_read_WellboreCompletion21` |
| `WellboreGeology` | `bson_read_WellboreGeology21` |
| `WellboreGeometry` | `bson_read_WellboreGeometry21` |
| `WellboreGeometrySection` | `bson_read_WellboreGeometrySection21` |
| `WellboreMarker` | `bson_read_WellboreMarker21` |
| `WellboreMarkerSet` | `bson_read_WellboreMarkerSet21` |
| `WellCMLedger` | `bson_read_WellCMLedger21` |
| `WellCompletion` | `bson_read_WellCompletion21` |

### Return value

| Return value | Description |
|---|---|
| `0` | Parsing completed successfully. |
| Nonzero | An error occurred. |

### Example

This example reads and validates a `Log` object from a file, then parses it into BSON serialized and JSON string:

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

  fprintf(stdout, "\nExample: 04- Parse\n");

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

  //if ((err = cw21rd_Log(soap, BHARUN_OBJ, BHARUN_OBJ_LEN))) { // From memory
  if ((err = cw21rd_Log_from_file(soap, "examples/c/shared/Log.xml"))) { // From file
    fprintf(stderr, "\nUnable reading from stream");
    print_error_detail(soap);
    goto main_exit;
  }

  const char *object_name = w21_get_input_object_name(soap);
  object_name = (object_name)?(object_name):"Unknown object";

  fprintf(stdout, "\nStream %s validated successfully !\n", object_name);

  //[3. Parse]

  // Now, with all object validated in memory we are able to parse to BSON object into memory
  if ((err = bson_read_Log21(soap))) {
    fprintf(stderr, "\nUnable to parse %s", object_name);
    print_error_detail(soap);
    goto main_exit;
  }

  // At this step we can parse to BSON serialized or JSON string...

  // Get alloc'd BSON bytes
  struct c_bson_serialized_t *bson_ser = w21_bson_serialize(soap);

  if (bson_ser == NULL) {
    fprintf(stderr, "\nUnable to parse BSON serialized");
    print_error_detail(soap);
    goto main_exit;
  }

  fprintf(stdout, "\nBSON serialized pointer at %p with %lu bytes", bson_ser->bson, bson_ser->bson_size);

  // Get alloc'd JSON string
  struct c_json_str_t *json_ptr = w21_get_json(soap);

  if (json_ptr == NULL) {
    fprintf(stderr, "\nUnable to parse JSON string");
    print_error_detail(soap);
    goto main_exit;
  }

  fprintf(stdout, "\nJSON serialized pointer at %p with length %lu bytes\n\n%s\n", json_ptr->json, json_ptr->json_len, json_ptr->json);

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

After successful parsing, the example uses `w21_bson_serialize(soap)` to obtain serialized BSON bytes. It also uses `w21_get_json(soap)` to obtain a JSON representation. See [`examples/c/shared/04_parse.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/04_parse.c) for the complete example.

#### Output

```text
Example: 04- Parse

Stream Log validated successfully !

BSON serialized pointer at 0x559c74cbdf40 with 58100 bytes
JSON serialized pointer at 0x559c74ccdf50 with length 64583 bytes

{ "Log" : { "#attributes" : { "uuid" : "523e4568-e89b-12d3-a456-426614174000", "schemaVersion" : "any version", "objectVersion" : "any object version" }, "Aliases" : [ { "#attributes" : { "authority" : "log authority" }, "Identifier" : "Log identifier", "IdentifierKind" : "Log indentifier kind", "Description" : "\n     Log description (max 2000 char allowed)\n    ", "EffectiveDateTime" : { "$date" : "2026-01-05T18:39:47Z" }, "TerminationDateTime" : { "$date" : "2026-02-05T19:39:48Z" } } ], "Citation" : { "Title" : "\n     Citation title string (max 256 chars)\n    ", "Originator" : "b", "Creation" : { "$date" : "2026-02-05T19:39:47Z" }, "Format" : "c", "Editor" : "d", "LastUpdate" : { "$date" : "2026-01-15T18:49:44Z" }, "Description" : "Description in Log Citation", "EditorHistory" : [

...
...
...

"LocatorUrl" : [ "http://www.example.com/schema/anyURILogWellbore1", "http://www.example.com/schema/anyURILogWellbore2" ], "ExtensionNameValue" : [ { "Name" : "Name in LogWellbore", "Value" : { "#attributes" : { "uom" : "LogWellboreUom" }, "#value" : "LogWellboreValue" }, "MeasureClass" : "thermodynamic temperature per thermodynamic temperature", "DTim" : { "$date" : "2010-01-05T08:09:07Z" }, "Index" : 7718776, "Description" : "Desc in LogWellboreValue" } ] } } }

Free all WITSML 2.1 instance in memory.

```

## Recycling the Context

After finishing a document's validation and parsing, call `w21_recycle(soap)` before processing another document with the same context. Recycling clears the previous document's state and prepares the context for another validation and parsing cycle. The initialized context can then be reused; call `w21_config_free(&soap)` only when processing is finished.

```c
void w21_recycle(struct soap *soap);
```

`w21_recycle` returns no value. It is not a replacement for `w21_config_free`: use `w21_recycle` between documents, and use `w21_config_free` to release the context when it is no longer needed. Consume or copy any per-document results you need before recycling the context.

> **Warning:** `w21_recycle` resets and deallocates the memory used by the results returned from `w21_get_json()` and `w21_bson_serialize()`. Do not use those results or their pointers after calling `w21_recycle()`. Consume or copy the JSON or BSON data before recycling the context.

### Example

This example follows the lifecycle shown in [`examples/c/shared/05_recycle.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/05_recycle.c): it parses one document, recycles the context, and then processes another document.

```c
#include <stdio.h>
#include "bha_run.h"
#include <Vortex21.h>

void print_error_detail(struct soap *);

#define OTHER_WITSML_DOC "Trying another WITSML 2.1 document ...\n"

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;

  // [1. Initialize]
  struct soap *soap = NULL; // Pointer must be initialized to NULL

  fprintf(stdout, "\nExample: 05- Recycle\n");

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

  if ((err = cw21rd_Log_from_file(soap, "examples/c/shared/Log.xml"))) { // From file
    fprintf(stderr, "\nUnable reading from stream\n"OTHER_WITSML_DOC);
    print_error_detail(soap);
    goto main_recycle;
  }

  const char *object_name = w21_get_input_object_name(soap);
  object_name = (object_name)?(object_name):"Unknown object";

  fprintf(stdout, "\nStream %s validated successfully !\n", object_name);

  //[3. Parse]

  // Now, with all object validated in memory we are able to parse to BSON object into memory
  if ((err = bson_read_Log21(soap))) {
    fprintf(stderr, "\nUnable to parse %s\n"OTHER_WITSML_DOC, object_name);
    print_error_detail(soap);
    goto main_recycle;
  }

  // At this step we can parse to BSON serialized or JSON string...

  // Get alloc'd BSON bytes
  struct c_bson_serialized_t *bson_ser = w21_bson_serialize(soap);

  if (bson_ser == NULL) {
    fprintf(stderr, "\nUnable to parse BSON serialized\n"OTHER_WITSML_DOC);
    print_error_detail(soap);
    goto main_recycle;
  }

  fprintf(stdout, "\nBSON serialized pointer at %p with %lu bytes", bson_ser->bson, bson_ser->bson_size);

  // Get alloc'd JSON string
  struct c_json_str_t *json_ptr = w21_get_json(soap);

  if (json_ptr == NULL) {
    fprintf(stderr, "\nUnable to parse JSON string"OTHER_WITSML_DOC);
    print_error_detail(soap);
    goto main_recycle;
  }

  fprintf(stdout, "\nJSON serialized pointer at %p with length %lu bytes\n\n%s\n", json_ptr->json, json_ptr->json_len, json_ptr->json);


  //[4. Recycle]

main_recycle:
  w21_recycle(soap); // Clear all previous WITSML doc variables and prepares previous alloc'd memory to a new validation and parsing process

  // [2. Validate] -> (Back to step 2): Validate WITSML 2.1 XML input File or String (structure / schema / rules)

   // Loading other document from memory
   if ((err = cw21rd_BhaRun(soap, BHARUN_OBJ, BHARUN_OBJ_LEN))) {
    fprintf(stdout, "\nUnable reading from stream");
    print_error_detail(soap);
    goto main_exit;
  }

  object_name = w21_get_input_object_name(soap);
  object_name = (object_name)?(object_name):"Unknown object";

  fprintf(stdout, "\nStream %s validated successfully !\n", object_name);

  //[3. Parse]

  // Now, with all object validated in memory we are able to parse to BSON object into memory
  if ((err = bson_read_BhaRun21(soap))) {
    fprintf(stderr, "\nUnable to parse %s", object_name);
    print_error_detail(soap);
    goto main_exit;
  }

  // At this step we can parse to BSON serialized or JSON string...

  // Get alloc'd BSON bytes
  bson_ser = w21_bson_serialize(soap);

  if (bson_ser == NULL) {
    fprintf(stderr, "\nUnable to parse BSON serialized");
    print_error_detail(soap);
    goto main_exit;
  }

  fprintf(stdout, "\nBSON serialized pointer at %p with %lu bytes", bson_ser->bson, bson_ser->bson_size);

  // Get alloc'd JSON string
  json_ptr = w21_get_json(soap);

  if (json_ptr == NULL) {
    fprintf(stderr, "\nUnable to parse JSON string");
    print_error_detail(soap);
    goto main_exit;
  }

  fprintf(stdout, "\nJSON serialized pointer at %p with length %lu bytes\n\n%s\n", json_ptr->json, json_ptr->json_len, json_ptr->json);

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

## Auto-Detect Mode

Auto-detect mode identifies the WITSML 2.1 object type from the document while reading it, then validates the document without requiring the caller to choose an object-specific read function. Use the same `struct soap *` context for reading, parsing, and retrieving the results.

### Read and validate from a file

```c
int cw21rd_AutoDetect_from_file(struct soap *soap, const char *filename);
```

Reads the XML document from `filename`, detects its WITSML 2.1 object type on the fly, and validates it.

| Parameter | Direction | Description |
|---|---|---|
| `soap` | Input | Vortex21 context initialized with `w21_config_new`. |
| `filename` | Input | Path to the WITSML 2.1 XML file. |

### Read and validate from an in-memory buffer

```c
int cw21rd_AutoDetect(
    struct soap *soap,
    const char *xml,
    size_t xml_len
);
```

Reads the XML document from memory, detects its WITSML 2.1 object type on the fly, and validates it.

| Parameter | Direction | Description |
|---|---|---|
| `soap` | Input | Vortex21 context initialized with `w21_config_new`. |
| `xml` | Input | Pointer to the XML data in memory. |
| `xml_len` | Input | Length of the XML data in bytes. |

Both read functions return `0` on success and a nonzero value if an error occurs. After a successful read, `w21_get_input_object_name(soap)` can be used to retrieve the detected object name.

### Parse the detected object to BSON

```c
int bson_read_AutoDetect21(struct soap *soap);
```

Call this after a successful auto-detect read and validation. It identifies which WITSML 2.1 C structure was loaded into the context and parses that object into the BSON representation. It returns `0` on success and a nonzero value if parsing fails. Use `w21_bson_serialize(soap)` to retrieve serialized BSON, or `w21_get_json(soap)` to retrieve the JSON representation. Results returned by those functions must be consumed or copied before calling `w21_recycle(soap)`.

### Example

The example below demonstrates auto-detect mode for a file and an in-memory XML buffer. It reuses the context for the second document after recycling it.

```c
#include <stdio.h>
#include "bha_run.h"
#include <Vortex21.h>

void print_error_detail(struct soap *);

#define OTHER_WITSML_DOC "Trying another WITSML 2.1 document ...\n"

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;

  // [1. Initialize]
  struct soap *soap = NULL; // Pointer must be initialized to NULL

  fprintf(stdout, "\nExample: 06- Autodetect object mode\n");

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

  // AUTODETECT MODE: Detect WITSML 2.1 object schema on the fly and validates while loading from file
  if ((err = cw21rd_AutoDetect_from_file(soap, "examples/c/shared/Log.xml"))) { // From file
    fprintf(stderr, "\nUnable reading from stream\n"OTHER_WITSML_DOC);
    print_error_detail(soap);
    goto main_recycle;
  }

  const char *object_name = w21_get_input_object_name(soap);
  object_name = (object_name)?(object_name):"Unknown object";

  fprintf(stdout, "\nStream %s validated successfully !\n", object_name);

  //[3. Parse]

  // Now, with all object validated in memory we are able to parse to BSON object into memory
  // AUTODETECT MODE: Detect WITSML 2.1 C struct objects automatically and parses to BSON object
  if ((err = bson_read_AutoDetect21(soap))) {
    fprintf(stderr, "\nUnable to parse %s\n"OTHER_WITSML_DOC, object_name);
    print_error_detail(soap);
    goto main_recycle;
  }

  // At this step we can parse to BSON serialized or JSON string...

  // Get alloc'd BSON bytes
  struct c_bson_serialized_t *bson_ser = w21_bson_serialize(soap);

  if (bson_ser == NULL) {
    fprintf(stderr, "\nUnable to parse BSON serialized\n"OTHER_WITSML_DOC);
    print_error_detail(soap);
    goto main_recycle;
  }

  fprintf(stdout, "\nBSON serialized pointer at %p with %lu bytes", bson_ser->bson, bson_ser->bson_size);

  // Get alloc'd JSON string
  struct c_json_str_t *json_ptr = w21_get_json(soap);

  if (json_ptr == NULL) {
    fprintf(stderr, "\nUnable to parse JSON string"OTHER_WITSML_DOC);
    print_error_detail(soap);
    goto main_recycle;
  }

  fprintf(stdout, "\nJSON serialized pointer at %p with length %lu bytes\n\n%s\n", json_ptr->json, json_ptr->json_len, json_ptr->json);


  //[4. Recycle]

main_recycle:
  w21_recycle(soap); // Clear all previous WITSML doc variables and prepares previous alloc'd memory to a new validation and parsing process

  // [2. Validate] -> (Back to step 2): Validate WITSML 2.1 XML input File or String (structure / schema / rules)

   // Loading other document from memory
   // AUTODETECT MODE: Detect WITSML 2.1 object schema on the fly and validates while loading from stream
   if ((err = cw21rd_AutoDetect(soap, BHARUN_OBJ, BHARUN_OBJ_LEN))) {
    fprintf(stdout, "\nUnable reading from stream");
    print_error_detail(soap);
    goto main_exit;
  }

  object_name = w21_get_input_object_name(soap);
  object_name = (object_name)?(object_name):"Unknown object";

  fprintf(stdout, "\nStream %s validated successfully !\n", object_name);

  //[3. Parse]

  // Now, with all object validated in memory we are able to parse to BSON object into memory
  // AUTODETECT MODE: Detect WITSML 2.1 C struct objects automatically and parses to BSON object
  if ((err = bson_read_AutoDetect21(soap))) {
    fprintf(stderr, "\nUnable to parse %s", object_name);
    print_error_detail(soap);
    goto main_exit;
  }

  // At this step we can parse to BSON serialized or JSON string...

  // Get alloc'd BSON bytes
  bson_ser = w21_bson_serialize(soap);

  if (bson_ser == NULL) {
    fprintf(stderr, "\nUnable to parse BSON serialized");
    print_error_detail(soap);
    goto main_exit;
  }

  fprintf(stdout, "\nBSON serialized pointer at %p with %lu bytes", bson_ser->bson, bson_ser->bson_size);

  // Get alloc'd JSON string
  json_ptr = w21_get_json(soap);

  if (json_ptr == NULL) {
    fprintf(stderr, "\nUnable to parse JSON string");
    print_error_detail(soap);
    goto main_exit;
  }

  fprintf(stdout, "\nJSON serialized pointer at %p with length %lu bytes\n\n%s\n", json_ptr->json, json_ptr->json_len, json_ptr->json);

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

See [`examples/c/shared/06_autodetect.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/06_autodetect.c) for the complete example and error handling.

## Telemetry and Document Statistics

Vortex21 provides optional telemetry when the library is compiled with `WITH_STATISTICS` (for example, by defining `-DWITH_STATISTICS`). The telemetry covers hardware measurements for input reading/validation and BSON or JSON generation, as well as counts of data types in the parsed WITSML document. The statistics declarations and measurement functions are available only in builds with this option enabled.

### Hardware measurements

Use the `w21_hard_summary_*_begin()` and matching `w21_hard_summary_*_end()` functions to measure each operation. Check their return values: `0` indicates success and a nonzero value indicates a measurement error. The example continues processing if measurement setup or completion fails, but those measurements may not be available.

| Operation | Begin / end functions | Statistics fields | CPB calculation |
|---|---|---|---|
| Read and validate XML from a file or memory buffer | `w21_hard_summary_read_begin()` / `w21_hard_summary_read_end()` | `in_err`, `in_total_cycles`, `in_total_nanos`, `in_mem_delta` | `in_total_cycles / input_xml_size_bytes` |
| Parse C structures and serialize to BSON | `w21_hard_summary_parse_begin()` / `w21_hard_summary_parse_end()` | `in_parse_err`, `in_parse_total_cycles`, `in_parse_total_nanos`, `in_parse_mem_delta` | `in_parse_total_cycles / serialized_bson_size_bytes` |
| Convert the parsed object to a JSON string | `w21_hard_summary_parse_json_begin()` / `w21_hard_summary_parse_json_end()` | `in_parse_json_err`, `in_parse_json_total_cycles`, `in_parse_json_total_nanos`, `in_parse_json_mem_delta` | `in_parse_json_total_cycles / json_length_bytes` |

CPB means cycles per byte. The cycle, time, and memory values are collected independently for each phase; memory fields report the measured memory delta in bytes. The fields are available through `W21_HARDWARE_STATISTICS(soap).<field>`. Check the matching `*_err` field before using a phase's measurements. Ensure the input or output size used as a divisor is nonzero. BSON and JSON conversion measurements are separate; measure JSON only when JSON output is needed.

For the read phase, bracket the appropriate `cw21rd_*` read-and-validate call. For BSON, the recommended measured region includes both `bson_read_<OBJECT_NAME>21(soap)` and `w21_bson_serialize(soap)`. For JSON, bracket `w21_get_json(soap)` with the JSON begin/end calls. The returned serialized BSON or JSON data must be consumed or copied before `w21_recycle(soap)`.

### WITSML document statistics

After parsing, call `w21_get_statistics(soap)` to obtain the document's type counts: `costs`, `strings`, `shorts`, `ints`, `long64s`, `enums`, `arrays`, `booleans`, `doubles`, `date_times`, `measures`, `event_types`, and `total`. These describe the contents of the parsed document, rather than hardware usage. Check that the returned pointer is not `NULL` before accessing its fields.

### Example

This abbreviated example shows the read and BSON measurement sequence. The complete example also measures JSON conversion, reports all hardware counters and document statistics, and handles errors.

```c
int measure_err = w21_hard_summary_read_begin(soap);
if (measure_err != 0) {
    /* Report the measurement error; the example continues without telemetry. */
}

int err = cw21rd_BhaRun(soap, xml, xml_len);
if (measure_err == 0) {
    measure_err = w21_hard_summary_read_end(soap);
    if (measure_err != 0) {
        /* Report the measurement error. */
    }
}
if (err != 0) {
    /* Handle the read/validation error. */
}

if (err == 0) {
    measure_err = w21_hard_summary_parse_begin(soap);
    if (measure_err != 0) {
        /* Report the measurement error; parsing can still proceed. */
    }

    err = bson_read_BhaRun21(soap);
    struct c_bson_serialized_t *bson = NULL;
    if (err == 0) {
        bson = w21_bson_serialize(soap);
        if (bson == NULL) {
            /* Handle the serialization failure. */
        }
    }
    if (measure_err == 0) {
        measure_err = w21_hard_summary_parse_end(soap);
        if (measure_err != 0) {
            /* Report the measurement error. */
        }
    }

    if (err == 0) {
        struct statistics_t *document_statistics = w21_get_statistics(soap);
        if (document_statistics != NULL) {
            /* Read document_statistics->strings, ->arrays, ->total, and other counts. */
        }
    }
}
```

The functions that begin and end measurements return `0` on success and a nonzero error code otherwise. Hardware measurement status for a completed phase is also available in its corresponding `*_err` field. See [`examples/c/shared/07_statistics.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/07_statistics.c) for the complete example.

## Library Version and Build Date

Vortex21 provides functions to retrieve its version and build date as `uint64_t` values, and corresponding functions that return human-readable strings.

```c
uint64_t w21_version(void);
uint64_t w21_build_date(void);
const char *w21_version_str(uint64_t *version);
const char *w21_build_date_str(uint64_t *build_date);
```

| Function | Description |
|---|---|
| `w21_version()` | Returns the library version in its encoded `uint64_t` representation. |
| `w21_build_date()` | Returns the build date in its encoded `uint64_t` representation. |
| `w21_version_str(version)` | Returns a human-readable version string. Pass a pointer to a version value to format that value, or `NULL` to get the current library version as a human-readable string. |
| `w21_build_date_str(build_date)` | Returns a human-readable build-date string. Pass a pointer to a build-date value to format that value, or `NULL` to get the current library build date as a human-readable string. |

The string functions return `const char *`; they provide the readable string as a return value. The numeric functions are useful when the encoded values themselves are needed.

### Example

```c
#include <stdio.h>
#include <Vortex21.h>

int main(void)
{
    uint64_t build_date = w21_build_date();
    uint64_t version = w21_version();

    const char *build_date_string = w21_build_date_str(&build_date);
    const char *version_string = w21_version_str(&version);

    printf("Vortex21 build date: %s (%llu)\n",
           build_date_string, (unsigned long long)build_date);
    printf("Vortex21 version: %s (%llu)\n",
           version_string, (unsigned long long)version);

    // Passing NULL returns a human-readable string for the current value.
    printf("Current build date: %s\n", w21_build_date_str(NULL));
    printf("Current version: %s\n", w21_version_str(NULL));

    return 0;
}
```

See [`examples/c/shared/09_version.c`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/c/shared/09_version.c) for the complete example.
