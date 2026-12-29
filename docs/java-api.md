# Java API

## Installation and Build

The Java wrapper uses Maven and a JNI native library. From the repository root, replace `N` with the number of parallel build jobs to use.

```sh
make -j N jni
```

This target builds the JNI native library (`libw21java11.so`). It does not run Maven. To install the Java package and its generated Javadoc artifact into the local Maven repository, use the Maven installation target:

```sh
make -j N mvn_install
```

To build/install the Java package and run the Java examples, use:

```sh
make -j N java_examples
```

The `java_examples` target depends on `mvn_install` and runs the `SimpleExample` application with the sample XML documents. The Makefile defaults to `STAT=WITH_STATISTICS`, so the JNI library is built with resource statistics enabled by default.

## Initializing the Parser

`W21ParserLoader` provides a fluent builder for configuring and initializing a Java parser instance. Call `begin()` to start configuring an instance, chain the desired options, and call `build()` to initialize its native Vortex21 context.

```java
W21ParserLoader parser = W21ParserLoader.begin()
    .withInputRulesValidator()
    .withInputWitsmlStrict()
    .withResourceStats()
    .withIgnoreInputWitsmlNS()
    .build();
```

| Builder method | Description | C API equivalent |
|---|---|---|
| `withInputRulesValidator()` | Enables the optional input rules validator. | `w21_enable_input_rules_validator(soap)` |
| `withInputWitsmlStrict()` | Enables strict WITSML/XML input handling. | `w21_config_new(&soap, SOAP_XML_STRICT, 0)` |
| `withResourceStats()` | Enables resource-statistics collection in the Java wrapper. This requires a native build with `WITH_STATISTICS`; the repository Makefile enables it by default. | `WITH_STATISTICS` build option and the statistics APIs described in the [C API](c-api.md) |
| `withIgnoreInputWitsmlNS()` | Configures input parsing to ignore XML namespaces. | `w21_config_new(&soap, SOAP_XML_IGNORENS, 0)` |

The strict and namespace options can be enabled together, corresponding to combining the C flags with bitwise OR. `build()` initializes the native context and applies the configured validator. It can throw an exception if initialization fails.

Keep the parser instance for the operations that use it, then call `close()` when finished to release its native resources.

```java
package org.example;

import org.w21parser.W21Exception;
import org.w21parser.W21ParserLoader;

public class Main {
    public static void main(String[] args) {
        W21ParserLoader parser = null;

        System.out.println("\n\n01-Initialization example");

        try {
            parser = W21ParserLoader
                    .begin()
                        .withInputWitsmlStrict()    // Entering restrict mode (Energistics standards)
                        .withInputRulesValidator()  // Enable input validator (Regex ...)
                        .withIgnoreInputWitsmlNS()  // Ignore Namespaces checks
                        .withResourceStats()        // Load resources statistics for Grafana, Prometheus ...
                    .build();
        } catch (W21Exception e) {
            printW21ExceptionStatus(e);
        } catch (Exception e) {
            throw new RuntimeException(e);
        } finally {
            if (parser != null) {
                int exit = parser.close(); // IMPORTANT. parser SHOULD be closed after exit JVM or process
                System.out.printf("Parser closed successfully with exit code " + exit + "\n\n");
            }
        }
    }

    private static void printW21ExceptionStatus(W21Exception e) {
        System.out.println("======================================== DOCUMENT ERROR ========================================\n");
        System.out.println("MESSAGE: " + e.getMessage() + "\n");
        System.out.println("FAULT STRING: " + e.getFaultstring() + "\n");
        System.out.println("XML FAULT STRING: " + e.getXMLfaultdetail() + "\n");
        System.out.println("================================================================================================\n");
    }
}
```
See [`examples/java/01-initialization`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/java/01-initialization) for the complete example for initialization.

## Reading WITSML 2.1 Objects

`W21ParserLoader` provides methods to read and validate WITSML 2.1 XML from a file or from a Java `String` held in memory. Each read clears the previous parser state before processing the next document. You can select the input object explicitly with a `W21Object` enum value or let Vortex21 detect it automatically.

### Reading from a file

```java
void readFromFile(String path) throws IOException, W21Exception;
void readFromFile(String path, W21Object inputObject)
    throws IOException, W21Exception;
```

The overload that takes only `path` uses `W21Object.AUTODETECT`. To select an object explicitly, pass the corresponding enum value:

```java
parser.readFromFile("path/to/Log.xml", W21ParserLoader.W21Object.Log);
```

### Reading from memory

```java
void readFromStream(String xml) throws W21Exception;
void readFromStream(String xml, W21Object inputObject) throws W21Exception;
```

The overload that takes only `xml` uses `W21Object.AUTODETECT`. To select an object explicitly, pass the corresponding enum value:

```java
parser.readFromStream(logXml, W21ParserLoader.W21Object.Log);
```

Despite its name, `readFromStream` accepts a Java `String`, not a `java.io.InputStream`; the wrapper encodes the string as UTF-8 before passing it to the native reader.

### Object type selection

`W21Object` is a nested enum in `W21ParserLoader`. For explicit type selection, use one of the object-specific values below. `AUTODETECT` lets Vortex21 identify the WITSML object type from the document on the fly.

```java
W21ParserLoader.W21Object.AUTODETECT
W21ParserLoader.W21Object.BhaRun
W21ParserLoader.W21Object.CementJob
W21ParserLoader.W21Object.CementJobEvaluation
W21ParserLoader.W21Object.Channel
W21ParserLoader.W21Object.ChannelKind
W21ParserLoader.W21Object.ChannelKindDictionary
W21ParserLoader.W21Object.ChannelSet
W21ParserLoader.W21Object.CuttingsGeology
W21ParserLoader.W21Object.CuttingsGeologyInterval
W21ParserLoader.W21Object.DepthRegImage
W21ParserLoader.W21Object.DownholeComponent
W21ParserLoader.W21Object.DrillReport
W21ParserLoader.W21Object.ErrorTerm
W21ParserLoader.W21Object.ErrorTermDictionary
W21ParserLoader.W21Object.FluidsReport
W21ParserLoader.W21Object.InterpretedGeology
W21ParserLoader.W21Object.InterpretedGeologyInterval
W21ParserLoader.W21Object.Log
W21ParserLoader.W21Object.LoggingToolKind
W21ParserLoader.W21Object.LoggingToolKindDictionary
W21ParserLoader.W21Object.MudLogReport
W21ParserLoader.W21Object.MudlogReportInterval
W21ParserLoader.W21Object.OpsReport
W21ParserLoader.W21Object.PPFGChannel
W21ParserLoader.W21Object.PPFGChannelSet
W21ParserLoader.W21Object.PPFGLog
W21ParserLoader.W21Object.Rig
W21ParserLoader.W21Object.RigUtilization
W21ParserLoader.W21Object.Risk
W21ParserLoader.W21Object.ShowEvaluation
W21ParserLoader.W21Object.ShowEvaluationInterval
W21ParserLoader.W21Object.StimJob
W21ParserLoader.W21Object.StimJobStage
W21ParserLoader.W21Object.StimPerforationCluster
W21ParserLoader.W21Object.SurveyProgram
W21ParserLoader.W21Object.Target
W21ParserLoader.W21Object.ToolErrorModel
W21ParserLoader.W21Object.ToolErrorModelDictionary
W21ParserLoader.W21Object.Trajectory
W21ParserLoader.W21Object.TrajectoryStation
W21ParserLoader.W21Object.Tubular
W21ParserLoader.W21Object.WeightingFunction
W21ParserLoader.W21Object.WeightingFunctionDictionary
W21ParserLoader.W21Object.Well
W21ParserLoader.W21Object.Wellbore
W21ParserLoader.W21Object.WellboreCompletion
W21ParserLoader.W21Object.WellboreGeology
W21ParserLoader.W21Object.WellboreGeometry
W21ParserLoader.W21Object.WellboreGeometrySection
W21ParserLoader.W21Object.WellboreMarker
W21ParserLoader.W21Object.WellboreMarkerSet
W21ParserLoader.W21Object.WellCMLedger
W21ParserLoader.W21Object.WellCompletion
```

Pass the enum value matching the XML document's root object when using an explicit overload. The selected type determines which native reader is called; a mismatch can cause a validation or type error. Both overloads read and validate the document. They throw `W21Exception` if Vortex21 reports a read or validation error. The file overload can also throw `IOException` if the file cannot be read.

### Examples

Read and validate a known object from a file:

```java
parser.readFromFile("path/to/Log.xml", W21ParserLoader.W21Object.Log);
```

Read and validate a known object from a string in memory:

```java
parser.readFromStream(logXml, W21ParserLoader.W21Object.Log);
```

Read and validate a file using automatic object detection:

```java
parser.readFromFile("path/to/Log.xml");
```

Read and validate an in-memory string using automatic object detection:

```java
parser.readFromStream(logXml);
```

```java
package org.example;

import org.w21parser.W21Exception;
import org.w21parser.W21ParserLoader;

import java.nio.file.Paths;

import static org.w21parser.W21ParserLoader.W21Object.BhaRun;
import static org.w21parser.W21ParserLoader.W21Object.Log;

public class Main {
    public static void main(String[] args) {
        W21ParserLoader parser = null;

        System.out.println("\n\n02- Parsing example");

        try {
            parser = W21ParserLoader
                    .begin()
                        .withInputWitsmlStrict()    // Entering restrict mode (Energistics standards)
                        .withInputRulesValidator()  // Enable input validator (Regex ...)
                        .withIgnoreInputWitsmlNS()  // Ignore Namespaces checks
                        .withResourceStats()        // Load resources statistics for Grafana, Prometheus ...
                    .build();

            String logFile = Paths.get("examples/c/shared/Log.xml").toAbsolutePath().toString();
            parser.readFromFile(logFile, Log);

            System.out.printf("\n\nObject detected in file: " + parser.getInputObjectName() + "\n\n");

            parser.readFromStream(BhaRunStream.bhaRunXmlString, BhaRun);

            System.out.printf("\n\nObject detected in stream: " + parser.getInputObjectName() + "\n\n");


            // AUTODETECT MODE
            parser.readFromFile(logFile);

            System.out.printf("\n\nObject detected (AUTO) in file: " + parser.getInputObjectName() + "\n\n");

            parser.readFromStream(BhaRunStream.bhaRunXmlString);

            System.out.printf("\n\nObject detected (AUTO) in stream: " + parser.getInputObjectName() + "\n\n");
        } catch (W21Exception e) {
            printW21ExceptionStatus(e);
        } catch (Exception e) {
            throw new RuntimeException(e);
        } finally {
            if (parser != null) {
                int exit = parser.close(); // IMPORTANT. parser SHOULD be closed after exit JVM or process
                System.out.printf("Parser closed successfully with exit code " + exit + "\n\n");
            }
        }
    }

    private static void printW21ExceptionStatus(W21Exception e) {
        System.out.println("======================================== DOCUMENT ERROR ========================================\n");
        System.out.println("MESSAGE: " + e.getMessage() + "\n");
        System.out.println("FAULT STRING: " + e.getFaultstring() + "\n");
        System.out.println("XML FAULT STRING: " + e.getXMLfaultdetail() + "\n");
        System.out.println("================================================================================================\n");
    }
}
```

These methods correspond to the C read functions documented in [Reading WITSML 2.1 Objects](c-api.md#reading-witsml-21-objects) and [Auto-Detect Mode](c-api.md#auto-detect-mode). For Java examples, see [`LogTest.java`](https://github.com/devfabiosilva/Vortex21/blob/master/wrappers/java/src/test/java/org/w21parser/strictObject/LogTest.java) and [`W21ParserLoader.java`](https://github.com/devfabiosilva/Vortex21/blob/master/wrappers/java/src/main/java/org/w21parser/W21ParserLoader.java).

## Parsing WITSML 2.1 Objects to BSON and JSON

After successfully reading and validating a document with `readFromFile()` or `readFromStream()`, use `parseJson()` to get JSON output or `parse()` to get BSON output. Each method takes an output-format enum and returns an `Object`; cast the result to the Java type selected by that enum value.

### JSON output

```java
Object parseJson(W21OutputJsonType type) throws Exception;
```

| `W21OutputJsonType` value | Java result | Description |
|---|---|---|
| `JSON_STRING` | `String` | JSON text decoded from UTF-8. |
| `BYTE_ARRAY` | `byte[]` | JSON data as UTF-8 encoded bytes, suitable for byte-oriented I/O or transport. |

Example:

```java
String json = (String) parser.parseJson(W21ParserLoader.W21OutputJsonType.JSON_STRING);
byte[] jsonUtf8 = (byte[]) parser.parseJson(W21ParserLoader.W21OutputJsonType.BYTE_ARRAY);
```

### BSON output

```java
Object parse(W21OutputType type) throws Exception;
```

| `W21OutputType` value | Java result | Description |
|---|---|---|
| `BSON` | `org.bson.BsonDocument` | Decoded BSON document represented as a Java BSON document. |
| `BSON_BYTE_ARRAY` | `byte[]` | Serialized BSON bytes, suitable for writing to a `.bson` file or sending as binary data. |

Example:

```java
BsonDocument bsonDocument = (BsonDocument) parser.parse(W21ParserLoader.W21OutputType.BSON);
byte[] bsonBytes = (byte[]) parser.parse(W21ParserLoader.W21OutputType.BSON_BYTE_ARRAY);
```

> **Performance note:** For performance-sensitive applications, prefer BSON output over a JSON string. BSON avoids creating and decoding a textual JSON representation and is well suited to structured processing or binary data exchange. Choose `BSON` for a Java `BsonDocument`, or `BSON_BYTE_ARRAY` when you need serialized bytes.

### Complete example

```java
package org.example;

import org.bson.BsonDocument;
import org.w21parser.W21Exception;
import org.w21parser.W21ParserLoader;

import java.nio.file.Paths;
import java.util.Arrays;

import static org.w21parser.W21ParserLoader.W21OutputJsonType.BYTE_ARRAY;
import static org.w21parser.W21ParserLoader.W21OutputJsonType.JSON_STRING;
import static org.w21parser.W21ParserLoader.W21OutputType.BSON;
import static org.w21parser.W21ParserLoader.W21OutputType.BSON_BYTE_ARRAY;

public class Main {
    public static void main(String[] args) {
        W21ParserLoader parser = null;

        System.out.println("\n\n03- Parsing object BSON/JSON example");

        try {
            parser = W21ParserLoader
                    .begin()
                        .withInputWitsmlStrict()    // Entering restrict mode (Energistics standards)
                        .withInputRulesValidator()  // Enable input validator (Regex ...)
                        .withIgnoreInputWitsmlNS()  // Ignore Namespaces checks
                        .withResourceStats()        // Load resources statistics for Grafana, Prometheus ...
                    .build();

            String logFile = Paths.get("examples/c/shared/Log.xml").toAbsolutePath().toString();
            parser.readFromFile(logFile);

            System.out.printf("\n\nObject detected in file: " + parser.getInputObjectName() + "\n\n");

            // AS JSON STRIMG
            String jsonString = (String)parser.parseJson(JSON_STRING);

            System.out.println("\nJSON STRING: " + jsonString);

            // AS JSON BYTE ARRAY
            byte [] jsonStringAsByte = (byte [])parser.parseJson(BYTE_ARRAY);

            System.out.printf("JSON string as BYTE ARRAY " + Arrays.toString(jsonStringAsByte) + "\n\n");

            // AS BSON DOCUMENT
            BsonDocument bsonObject = (BsonDocument)parser.parse(BSON);

            System.out.printf("BSON DOCUMENT " + bsonObject.toJson() + "\n\n");

            byte [] bsonSerialized = (byte [])parser.parse(BSON_BYTE_ARRAY);

            // AS BSON SERIALIZED (to be flushed to file .bson format or send as binary)
            System.out.printf("BSON SERIALIZED " + Arrays.toString(bsonSerialized) + "\n\n");

        } catch (W21Exception e) {
            printW21ExceptionStatus(e);
        } catch (Exception e) {
            throw new RuntimeException(e);
        } finally {
            if (parser != null) {
                int exit = parser.close(); // IMPORTANT. parser SHOULD be closed after exit JVM or process
                System.out.printf("Parser closed successfully with exit code " + exit + "\n\n");
            }
        }
    }

    private static void printW21ExceptionStatus(W21Exception e) {
        System.out.println("======================================== DOCUMENT ERROR ========================================\n");
        System.out.println("MESSAGE: " + e.getMessage() + "\n");
        System.out.println("FAULT STRING: " + e.getFaultstring() + "\n");
        System.out.println("XML FAULT STRING: " + e.getXMLfaultdetail() + "\n");
        System.out.println("================================================================================================\n");
    }
}
```

Both parsing methods can throw `W21Exception` if native parsing fails; they may also throw other exceptions for encoding, memory access, or BSON decoding failures. Call the read method successfully before requesting output. See the complete runnable example in [`examples/java/03-parsing/src/main/java/org/example/Main.java`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/java/03-parsing/src/main/java/org/example/Main.java).

## CPU, Memory, and Document Statistics

The Java wrapper can report hardware-resource measurements and counts of values in the parsed WITSML document. Enable resource collection when creating the parser by calling `withResourceStats()` before `build()`:

```java
W21ParserLoader parser = W21ParserLoader.begin()
    .withInputWitsmlStrict()
    .withInputRulesValidator()
    .withIgnoreInputWitsmlNS()
    .withResourceStats()
    .build();
```

After reading and parsing a document, call `loadStatistics()` to obtain a `W21TelemetrySummary21`. Calling `toString()` on the summary returns the formatted report shown in the example output below.

```java
W21TelemetrySummary21 statistics = parser.loadStatistics();
System.out.printf("%s%n%n", statistics);
```

The summary reports:

- **Input phase:** XML stream/file size; CPU cycles, cycles per byte (CPB), throughput, elapsed time, and memory used while reading, validating, and deserializing WITSML XML into C structures.
- **BSON phase:** CPU cycles, CPB, throughput, elapsed time, and memory used to create and serialize BSON output, when BSON parsing has been performed and its statistics are available.
- **JSON phase:** CPU cycles, CPB, throughput, elapsed time, and memory used to create JSON output, when JSON parsing has been performed and its statistics are available.
- **Document inventory:** counts of costs, strings, shorts, integers, 64-bit integers, enums, arrays, booleans, doubles, date/time values, measures, event types, and total values in the parsed object.
- **Summary totals:** combined cycles, throughput, elapsed time, and memory across the input phase and available output phases.

BSON and JSON are separate output phases. The report includes statistics for the output formats that have been parsed; parse the formats you want measured before calling `loadStatistics()`. The formatted decimal separator follows the runtime locale. Use `W21TelemetrySummary21` getters or `getTelemetrySummary()` when you need programmatic access instead of the human-readable `toString()` report.

If `withResourceStats()` was not enabled, `loadStatistics()` throws `W21Exception` because the resource statistics were not initialized. The class also reports a phase only when that phase's measurements are available.

### Example and sample output

The example reads a WITSML document, obtains JSON and BSON output, then prints the summary:

```java
parser.readFromFile(logFile);

String json = (String) parser.parseJson(W21ParserLoader.W21OutputJsonType.JSON_STRING);
BsonDocument bson = (BsonDocument) parser.parse(W21ParserLoader.W21OutputType.BSON);

System.out.printf("%s%n%n", parser.loadStatistics());
```

A shortened excerpt of the report looks like this (exact values vary by document, machine, and runtime):

```text
=== WITSML 2.1 STATISTICS SUMMARY FOR Log ===
└──[INPUT] - WITSML 2.1 XML Stream or File
   ├─Stream or File Size : 0.154 MB (161610 bytes)
   ├─[PHASE 1] - WITSML 2.1 to C pointer structs
   │  ├─CPB.............: 37.82
   │  ├─CPU Cycles......: 6112262
   │  ├─Throughput......: 60.37 MB/s
   │  ├─Total time......: 2.553 ms (2553091 ns)
   │  └─Used memory.....: 0.244 MB (255872 bytes)
   ├─[PHASE 2] - C pointer structs to BSON Object | JSON String
   │  ├─[BSON OBJECT]
   │  │  ├─CPB.............: 1.41
   │  │  └─Total time......: 0.126 ms (125549 ns)
   │  ├─[JSON String]
   │  │  ├─CPB.............: 13.77
   │  │  └─Total time......: 0.935 ms (935467 ns)
   │  └─[BSON/JSON DOCUMENT STATISTICS]
   │     ├─Measures........: 98
   │     ├─Date times......: 107
   │     ├─Arrays..........: 113
   │     ├─Strings.........: 850
   │     └─TOTAL OBJECTS....: 1402 into Log object
   └─[SUMMARY TOTAL (Phase 1 + Phase 2)]
      ├─CPU Cycles......: 8565336
      ├─Total time......: 3.614 ms (3614107 ns)
      └─Used memory.....: 0.46 MB (486496 bytes)
```

See [`examples/java/04-statistics/src/main/java/org/example/Main.java`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/java/04-statistics/src/main/java/org/example/Main.java) and [`W21TelemetrySummary21.java`](https://github.com/devfabiosilva/Vortex21/blob/master/wrappers/java/src/main/java/org/w21parser/telemetry/W21TelemetrySummary21.java) for the complete example and report implementation. For details about the C telemetry fields and measurement phases, see [C API telemetry and document statistics](c-api.md#telemetry-and-document-statistics).

## Library Version and Build Date

The Java wrapper exposes both the human-readable and encoded values for the Vortex21 library version and build date.

| Java API | Return type | Description |
|---|---|---|
| `W21ParserLoader.jniGetVersion()` | `long` | Returns the encoded library version value. |
| `parser.getVersionStr()` | `String` | Returns the human-readable library version, such as `0.1.0-beta`. |
| `W21ParserLoader.jniGetBuildDate()` | `long` | Returns the encoded build date value. |
| `parser.getBuildDateStr()` | `String` | Returns the human-readable build date, including its GMT offset. |

The `jniGetVersion()` and `jniGetBuildDate()` methods are static native methods. They can be called through `W21ParserLoader` without a parser instance:

```java
long versionNumber = W21ParserLoader.jniGetVersion();
long buildDateNumber = W21ParserLoader.jniGetBuildDate();
```

The string methods require an initialized parser instance:

```java
String version = parser.getVersionStr();
String buildDate = parser.getBuildDateStr();
```

The native C API stores these values as `uint64_t`. The Java JNI methods return `long`, so an encoded value with the high bit set can appear as a negative Java value. The numeric `long` value is intended for exact transport or logging of the encoded representation; use the string methods when presenting the value to users.

### Example

```java
package org.example;

import org.w21parser.W21Exception;
import org.w21parser.W21ParserLoader;

public class Main {
    public static void main(String[] args) {
        W21ParserLoader parser = null;

        System.out.println("\n\n05- Version and Build date");

        try {
            parser = W21ParserLoader
                    .begin()
                        .withInputWitsmlStrict()    // Entering restrict mode (Energistics standards)
                        .withInputRulesValidator()  // Enable input validator (Regex ...)
                        .withIgnoreInputWitsmlNS()  // Ignore Namespaces checks
                        .withResourceStats()        // Load resources statistics for Grafana, Prometheus ...
                    .build();

            System.out.println("Version " + parser.getVersionStr() + " version number " + W21ParserLoader.jniGetVersion());
            System.out.println("Build date " + parser.getBuildDateStr() + " build date number " + W21ParserLoader.jniGetBuildDate());

        } catch (W21Exception e) {
            printW21ExceptionStatus(e);
        } catch (Exception e) {
            throw new RuntimeException(e);
        } finally {
            if (parser != null) {
                int exit = parser.close(); // IMPORTANT. parser SHOULD be closed after exit JVM or process
                System.out.printf("Parser closed successfully with exit code " + exit + "\n\n");
            }
        }
    }

    private static void printW21ExceptionStatus(W21Exception e) {
        System.out.println("======================================== DOCUMENT ERROR ========================================\n");
        System.out.println("MESSAGE: " + e.getMessage() + "\n");
        System.out.println("FAULT STRING: " + e.getFaultstring() + "\n");
        System.out.println("XML FAULT STRING: " + e.getXMLfaultdetail() + "\n");
        System.out.println("================================================================================================\n");
    }
}
```

Example output:

```text
05- Version and Build date
Version 0.1.0-beta version number -9223372036854710272
Build date 202607151739-GMT: -3 build date number -216172579506632069
Parser closed successfully with exit code 0
```

See [`examples/java/05-version/src/main/java/org/example/Main.java`](https://github.com/devfabiosilva/Vortex21/blob/master/examples/java/05-version/src/main/java/org/example/Main.java) for the complete example.
