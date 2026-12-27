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
W21ParserLoader parser = W21ParserLoader.begin()
    .withInputRulesValidator()
    .withInputWitsmlStrict()
    .withResourceStats()
    .withIgnoreInputWitsmlNS()
    .build();

try {
    // Use the initialized parser in subsequent API operations.
} finally {
    parser.close();
}
```

This page currently documents installation and initialization. Additional Java API operations will be documented in separate sections as they are covered.
