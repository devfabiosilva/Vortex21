#ifndef MODULES_MACROS_H
 #define MODULES_MACROS_H

#ifdef PY_DEBUG_W21
 #define Py_W21_DEBUG(std, ...) \
    fprintf(std, __VA_ARGS__);
#else
 #define Py_W21_DEBUG(std, ...)
#endif

#define Py_W21_ERROR(err_msg, errNumber) do {\
 {\
   PyErr_SetString(PyExc_Exception, err_msg);\
   return errNumber;\
 }\
 } while (0);

#define PyGET_CWS_SOAP ((Py_W21_CONFIG *)self)->soap
#define PyW21_LOCK ((Py_W21_CONFIG *)self)->lock

#define Py_MSG_SIZE 512
#define Py_MSG_LEN (Py_MSG_SIZE - 1)
#define Py_MSG ((Py_W21_CONFIG *)self)->msg
#define Py_LOCK_INIT ((Py_W21_CONFIG *)self)->lock_init
#define Py_W21_SUCCESS " SUCCESS"

#endif

