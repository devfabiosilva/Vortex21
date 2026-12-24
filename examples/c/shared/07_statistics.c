#include <stdio.h>

#ifdef WITH_STATISTICS

#include <stdio.h>
#include <Vortex21.h>

void print_error_detail(struct soap *);

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;

  // [1. Initialize]
  struct soap *soap = NULL; // Pointer must be initialized to NULL

  fprintf(stdout, "\nExample: 07- Statistics\n");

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

  // STATISTIC MEASURE BEGIN: Hardware resource measure reading and validation object statistics
  if ((err = w21_hard_summary_read_begin(soap)))
     fprintf(stderr, "\nUnable start measure hardware resource for reading and validate WITSML 2.1 object %d.\nIgnoring ...",  err);

  if ((err = cw21rd_Log_from_file(soap, "examples/c/shared/Log.xml"))) { // From file
    fprintf(stderr, "\nUnable reading from stream");
    print_error_detail(soap);
    goto main_exit;
  }

  // STATISTIC MEASURE END: Hardware resource measure reading and validation object statistics
  if ((err = w21_hard_summary_read_end(soap)))
     fprintf(stderr, "\nUnable end measure hardware resource for reading and validate WITSML 2.1 object %d.\nIgnoring ...",  err);

  const char *object_name = w21_get_input_object_name(soap);
  object_name = (object_name)?(object_name):"Unknown object";

  fprintf(stdout, "\nStream %s validated successfully !\n", object_name);

  //[3. Parse]

  // STATISTIC MEASURE BEGIN: Hardware resource measure for WITSML 2.1 C structs to BSON object statistics
  // Recommended: Surround bson_read_<OBJECTS>21 and w21_bson_serialize with w21_hard_summary_parse_begin and w21_hard_summary_parse_end.
  if ((err = w21_hard_summary_parse_begin(soap)))
     fprintf(stderr, "\nUnable to start measure hardware resource for WITSML 2.1 C structs to BSON object statistics %d.\nIgnoring ...",  err);

  // Now, with all object validated in memory we are able to parse to BSON object into memory
  if ((err = bson_read_Log21(soap))) {
    fprintf(stderr, "\nUnable to parse %s", object_name);
    print_error_detail(soap);
    goto main_exit;
  }

  // At this step we can parse to BSON serialized or JSON string...

  // Get alloc'd BSON bytes
  struct c_bson_serialized_t *bson_ser = w21_bson_serialize(soap);

  // STATISTIC MEASURE END: Hardware resource measure for WITSML 2.1 C structs to BSON object statistics
  if ((err = w21_hard_summary_parse_end(soap)))
     fprintf(stderr, "\nUnable to end measure hardware resource for WITSML 2.1 C structs to BSON object statistics %d.\nIgnoring ...",  err);

  if (bson_ser == NULL) {
    fprintf(stderr, "\nUnable to parse BSON serialized");
    print_error_detail(soap);
    goto main_exit;
  }

  fprintf(stdout, "\nBSON serialized pointer at %p with %lu bytes", bson_ser->bson, bson_ser->bson_size);

  // STATISTIC MEASURE BEGIN: Hardware resource measure for WITSML 2.1 BSON to JSON string object statistics
  if ((err = w21_hard_summary_parse_json_begin(soap)))
     fprintf(stderr, "\nUnable to start measure hardware resource for WITSML 2.1 BSON to JSON string object statistics %d.\nIgnoring ...",  err);

  // Get alloc'd JSON string
  struct c_json_str_t *json_ptr = w21_get_json(soap);

  // STATISTIC MEASURE END: Hardware resource measure for WITSML 2.1 BSON to JSON string object statistics
  if ((err = w21_hard_summary_parse_json_end(soap)))
     fprintf(stderr, "\nUnable to end measure hardware resource for WITSML 2.1 BSON to JSON string object statistics %d.\nIgnoring ...",  err);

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

#else

int main(int argc, char **argv)
{
  fprintf(stdout, "\nStatistics feature WITH_STATISTICS not enabled\nCompile with -DWITH_STATISTICS to enable it");
  return 0;
}

#endif

