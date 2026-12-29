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

        System.out.println("\n\n04- CPU, Memory resources and Document statistics");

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

            // CPU, Memory resources and Document statistics
            System.out.printf(parser.loadStatistics().toString() + "\n\n");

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
