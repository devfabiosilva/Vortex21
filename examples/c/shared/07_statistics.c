#include <stdio.h>

#ifdef WITH_STATISTICS

#include <stdio.h>
#include "bha_run.h"
#include <Vortex21.h>

static void print_error_detail(struct soap *);
static void print_statistics(struct soap *);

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

   // Loading other document from memory
   if ((err = cw21rd_BhaRun(soap, BHARUN_OBJ, BHARUN_OBJ_LEN))) {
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
  if ((err = bson_read_BhaRun21(soap))) {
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

  print_statistics(soap);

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

static void print_statistics(struct soap *soap)
{
  int err = W21_ERROR(soap);

  if (err == 0) {
    size_t xml_len = BHARUN_OBJ_LEN;
    size_t cpb_xml = 0;
    size_t xml_total_nanos = 0;
    size_t xml_used_memory = 0;

    // Checks if statistics calculation is SUCCESS. PHASE 1 (validation and parsing WITSML objects to C structs)
    if ((err = (W21_HARDWARE_STATISTICS(soap).in_err)) == 0) {

      // Cycles Per Bytes (CPB) calculation. Total CPU cycles / size of WITSML XML document
      cpb_xml = W21_HARDWARE_STATISTICS(soap).in_total_cycles / xml_len;
      xml_total_nanos = W21_HARDWARE_STATISTICS(soap).in_total_nanos;
      xml_used_memory = W21_HARDWARE_STATISTICS(soap).in_mem_delta;

      fprintf(
        stdout,
        "\nPHASE 1 (validation and parsing WITSML objects to C structs):"
        "\n\tCPB: %lu"
        "\n\tTotal time: %lu ns"
        "\n\tUsed memory: %lu Bytes",
        cpb_xml, xml_total_nanos, xml_used_memory
      );

    } else
      fprintf(stderr, "\nInput WITSML 2.1 XML statistics error %d\n", err);

    // Get alloc'd BSON bytes
    struct c_bson_serialized_t *bson_ser = w21_bson_serialize(soap);

    size_t cpb_bson = 0;
    size_t bson_total_nanos = 0;
    size_t bson_used_memory = 0;

    if (bson_ser) {

      // Checks if statistics calculation is SUCCESS. PHASE 2 (C structs to BSON object serialization is OK)
      if ((err = (W21_HARDWARE_STATISTICS(soap).in_parse_err)) == 0) {
        cpb_bson = W21_HARDWARE_STATISTICS(soap).in_parse_total_cycles / bson_ser->bson_size;
        bson_total_nanos = W21_HARDWARE_STATISTICS(soap).in_parse_total_nanos;
        bson_used_memory = W21_HARDWARE_STATISTICS(soap).in_parse_mem_delta;

        fprintf(
          stdout,
          "\n\nPHASE 2 (C structs to BSON serialized object):"
          "\n\tCPB: %lu"
          "\n\tTotal time: %lu ns"
          "\n\tUsed memory: %lu Bytes",
          cpb_bson, bson_total_nanos, bson_used_memory
        );

      } else
        fprintf(stderr, "\nBSON object statistics error %d\n", err);

    } else
      fprintf(stderr, "\nCould not calculate PHASE 2 for BSON parsing object statistics");

    // Get alloc'd JSON string
    struct c_json_str_t *json_ptr = w21_get_json(soap);

    size_t cpb_json = 0;
    size_t json_total_nanos = 0;
    size_t json_used_memory = 0;

    if (json_ptr) {
      // Checks if statistics calculation is SUCCESS. PHASE 2 (BSON objectt to JSON string is OK)
      if ((err = (W21_HARDWARE_STATISTICS(soap).in_parse_json_err)) == 0) {
        cpb_json = W21_HARDWARE_STATISTICS(soap).in_parse_json_total_cycles / json_ptr->json_len;
        json_total_nanos = W21_HARDWARE_STATISTICS(soap).in_parse_json_total_nanos;
        json_used_memory = W21_HARDWARE_STATISTICS(soap).in_parse_json_mem_delta;

        fprintf(
          stdout,
          "\n\nPHASE 2 (C structs to JSON STRING object):"
          "\n\tCPB: %lu"
          "\n\tTotal time: %lu ns"
          "\n\tUsed memory: %lu Bytes",
          cpb_json, json_total_nanos, json_used_memory
        );
      } else
        fprintf(stderr, "\nJSON STRING statistics error %d\n", err);

    } else
      fprintf(stderr, "\nCould not calculate PHASE 2 for JSON string statistics");

    fprintf(
      stdout,
      "\n\nTOTAL:"
      "\n\tCPB: %lu"
      "\n\tTotal time: %lu ns"
      "\n\tUsed memory: %lu Bytes",
      cpb_xml + cpb_bson + cpb_json, xml_total_nanos + bson_total_nanos + json_total_nanos, xml_used_memory + bson_used_memory + json_used_memory
    );

    struct statistics_t *document_statistics = w21_get_statistics(soap);

    //Statistics in WITSML 2.1 document
    fprintf(stdout,
      "\n\nDOCUMENTS STATISTICS"
      "\n\tCosts: %u"
      "\n\tStrings: %u"
      "\n\tShorts: %u"
      "\n\tInts: %u"
      "\n\tLong64s: %u"
      "\n\tEmums: %u"
      "\n\tArrays: %u"
      "\n\tBooleans: %u"
      "\n\tDoubles: %u"
      "\n\tDate times: %u"
      "\n\tMeasures: %u"
      "\n\tEvent types: %u"
      "\n\tTotal: %u",
      document_statistics->costs,
      document_statistics->strings,
      document_statistics->shorts,
      document_statistics->ints,
      document_statistics->long64s,
      document_statistics->enums,
      document_statistics->arrays,
      document_statistics->booleans,
      document_statistics->doubles,
      document_statistics->date_times,
      document_statistics->measures,
      document_statistics->event_types,
      document_statistics->total
    );

  } else
    fprintf(stderr, "\nCould not calculate statistics. Vortex21 error: %d\n", err);
}

#else

int main(int argc, char **argv)
{
  fprintf(stdout, "\nStatistics feature WITH_STATISTICS not enabled\nCompile with -DWITH_STATISTICS to enable it");
  return 0;
}

#endif

