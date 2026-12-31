#include <Vortex21.h>
#include <py_w21_errors.h>
#include <stddef.h>

static W21_ERROR_DETAIL py_w21_error_detail_list[] =
{
    SET_W21_ERROR_DETAIL(PY_E_READ_FROMFILE_INIT_LOCK_FAILED, "Python wrapper input: Unable to start reading file due to lock process failed")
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

