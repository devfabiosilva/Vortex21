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

            String logFfile = Paths.get("examples/c/shared/Log.xml").toAbsolutePath().toString();
            parser.readFromFile(logFfile, Log);
            //parser.readFromFile("../../c/shared/Log.xml", Log);

            System.out.printf("\n\nObject detected in file: " + parser.getInputObjectName() + "\n\n");

            parser.readFromStream(BhaRunStream.bhaRunXmlString, BhaRun);

            System.out.printf("\n\nObject detected in stream: " + parser.getInputObjectName() + "\n\n");


            // AUTODETECT MODE
            parser.readFromFile(logFfile);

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