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

