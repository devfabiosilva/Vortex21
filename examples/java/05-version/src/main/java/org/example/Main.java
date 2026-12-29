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