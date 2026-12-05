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

