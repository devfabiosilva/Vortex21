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

