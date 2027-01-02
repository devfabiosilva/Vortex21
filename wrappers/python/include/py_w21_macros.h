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
#define PyGET_CONFIG ((W21_CONFIG *)(PyGET_CWS_SOAP->user))
//#define PyGET_IN_OBJECT PyGET_CONFIG->in_object
#define PyGET_IN_BSON PyGET_CONFIG->in_bson

#define PyGET_DETAIL_MESSAGE (PyGET_CONFIG->detail_message)
#define PyGET_DETAIL_MESSAGE_XML (PyGET_CONFIG->detail_message_xml)

#define Py_MSG_SIZE sizeof(((W21_CONFIG *)0)->detail_message)
#define Py_MSG_LEN (Py_MSG_SIZE - 1)
#define Py_MSG_XML_SIZE sizeof(((W21_CONFIG *)0)->detail_message_xml)
#define Py_MSG_XML_LEN (Py_MSG_XML_SIZE - 1)

#define Py_MSG ((Py_W21_CONFIG *)self)->msg
#define Py_MSG_XML ((Py_W21_CONFIG *)self)->msg_xml
#define Py_LOCK_INIT ((Py_W21_CONFIG *)self)->lock_init
#define Py_W21_SUCCESS " SUCCESS"

#define PyVORTEX21_CATCH_ERROR_MESSAGE_FROM_GIL do { \
  if (err) { \
    strncpy(Py_MSG, PyGET_DETAIL_MESSAGE, Py_MSG_LEN); \
    Py_MSG[Py_MSG_LEN] = 0; \
    strncpy(Py_MSG_XML, PyGET_DETAIL_MESSAGE_XML, Py_MSG_XML_LEN); \
    Py_MSG_XML[Py_MSG_XML_LEN] = 0; \
  } \
} while(0);

#define PyVORTEX21_THROW_EXCEPTION(func) \
  raise_w21_exception( \
    func" error. See faultstring for details", \
    err, \
    Py_MSG, \
    Py_MSG_XML \
  );

#define PyVORTEX21_THROW_EXCEPTION_MSG(err) \
  W21_ERROR_DETAIL err_detail; \
\
  raise_w21_exception( \
    py_w21_error_detail(&err_detail, err)->detail, \
    err, \
    NULL, \
    NULL \
  );

#define PyVORTEX21_SET_ERROR_MESSAGE_FROM_GIL(err) do { \
\
  W21_ERROR_DETAIL err_detail; \
\
  strncpy(Py_MSG, py_w21_error_detail(&err_detail, err)->detail, Py_MSG_LEN); \
  Py_MSG[Py_MSG_LEN] = 0; \
  Py_MSG_XML[0] = 0; \
} while (0);

#endif

