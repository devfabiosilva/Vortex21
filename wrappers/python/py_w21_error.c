#include <Vortex21.h>
#include <py_w21_errors.h>
#include <stddef.h>

static W21_ERROR_DETAIL py_w21_error_detail_list[] =
{
    SET_W21_ERROR_DETAIL(PY_E_READ_FROMFILE_INIT_LOCK_FAILED, "Python wrapper input: Unable to start reading file due to lock process failed")
    SET_W21_ERROR_DETAIL(PY_E_GET_OBJECT_NAME_INIT_LOCK_FAILED, "Python wrapper output: Unable to start get object name due to lock process failed")
    SET_W21_ERROR_DETAIL(PY_E_GET_OBJECT_NAME_UNICODE_FROM_STRING_FAILED, "Python wrapper output: Unable to get object name from string. Reason: PyUnicode_FromString return NULL from non NULL C string pointer")
    SET_W21_ERROR_DETAIL(PY_E_GET_OBJECT_NAME_NOT_PARSED_YET_OR_OBJECT_ERROR, "Python wrapper output: Object not parsed yet or object parsing error")
    SET_W21_ERROR_DETAIL(PY_E_PARSE_INIT_LOCK_FAILED, "Python wrapper output: Unable to parse to BSON due to lock process failed")
    SET_W21_ERROR_DETAIL(PY_E_PARSE_PYTHON_OBJECT_FAILED, "Python wrapper output: Unable to parse to BSON. Reason PyByteArray_FromStringAndSize returned NULL")
    SET_W21_ERROR_DETAIL(PY_E_PARSE_JSON_INIT_LOCK_FAILED, "Python wrapper output: Unable to parse to JSON string due to lock process failed")
    SET_W21_ERROR_DETAIL(PY_E_PARSE_JSON_PYTHON_OBJECT_FAILED, "Python wrapper output: Unable to parse to JSON string. Reason PyUnicode_FromStringAndSize returned NULL")
    {0, NULL, NULL}
};

_Static_assert((sizeof(py_w21_error_detail_list)/sizeof(py_w21_error_detail_list[0])) > 1, "py_w21_error_detail_list should not be empty");

W21_ERROR_DETAIL *py_w21_error_detail(W21_ERROR_DETAIL *aux, int error)
{
  W21_ERROR_DETAIL *res = w21_get_error_detail(error);

  if (res)
    return res;

  res = &py_w21_error_detail_list[0];

  while ((res->err != error) && ((++res)->tag != NULL));

  if (res->tag)
    return res;

  aux->err = error;
  aux->tag = "<NOT FOUND TAG>";
  aux->detail = "Unknown error";

  return aux;
}

