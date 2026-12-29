#include <Vortex21.h>
#include <py_w21_errors.h>
#include <stddef.h>

static W21_ERROR_DETAIL py_w21_error_detail_list[] =
{
    SET_W21_ERROR_DETAIL(PY_E_UNABLE_TO_PARSE_PARAMETERS, "In/Out: Could not initialize instance due to wrong input parameters") // TODO REMOVE
    SET_W21_ERROR_DETAIL(PY_E_UNABLE_TO_INITIALIZE_CWS_21_INSTANCE, "In/Out: Unable to initialize WITSML 2.1 instance") // TODO remove
    {0, NULL, NULL}
};

_Static_assert((sizeof(py_w21_error_detail_list)/sizeof(py_w21_error_detail_list[0])) > 1, "py_w21_error_detail_list should not be empty");

static W21_ERROR_DETAIL _py_w21_unknown_error = {
    .err = 8000,
    .tag = "<NOT FOUND TAG>",
    .detail = "Unknown error"
};

W21_ERROR_DETAIL *py_w21_error_detail(int error)
{
    W21_ERROR_DETAIL *res = w21_get_error_detail(error);

    if (res)
        return res;

    res = &py_w21_error_detail_list[0];

    do {
        if (res->err == error)
            return res;
    } while ((++res)->tag);

    return &_py_w21_unknown_error;
}
