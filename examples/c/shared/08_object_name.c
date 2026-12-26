#include <stdio.h>
#include "bha_run.h"
#include <Vortex21.h>

static void print_error_detail(struct soap *);

#define OTHER_WITSML_DOC "Trying another WITSML 2.1 document ...\n"

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;

  // [1. Initialize]
  struct soap *soap = NULL; // Pointer must be initialized to NULL

  fprintf(stdout, "\nExample: 08- Object name\n");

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

  // [2. Validate] -> Validate WITSML 2.1 XML input File or String (structure / schema / rules)

  if ((err = cw21rd_Log_from_file(soap, "examples/c/shared/Log.xml"))) { // From file
    fprintf(stderr, "\nUnable reading from stream\n"OTHER_WITSML_DOC);
    print_error_detail(soap);
    goto main_recycle;
  }

  const char *object_name = w21_get_input_object_name(soap);
  object_name = (object_name)?(object_name):"Unknown object";

  fprintf(stdout, "\nStream 1: %s validated successfully !\n", object_name);

  //[3. Parse]
  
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

  fprintf(stdout, "\nStream 2: %s validated successfully !\n", object_name);

  //[3. Parse]

  // ...

main_exit:

  //[5. Finalize]
  fprintf(stdout, "\nFree all WITSML 2.1 instance in memory.\n");
  w21_config_free(&soap);

  return err;
}

static void print_error_detail(struct soap *soap)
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

