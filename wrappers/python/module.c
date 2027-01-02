#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <Vortex21.h>
#include <pthread.h>
#include <py_w21_macros.h>
#include <py_w21_errors.h>

typedef struct {
  PyObject_HEAD
  struct soap *soap;
  PyObject *W21Exception;
  pthread_mutex_t lock;
  bool lock_init;
  char msg[Py_MSG_SIZE];
  char msg_xml[Py_MSG_XML_SIZE]
} Py_W21_CONFIG;

static PyObject *PyExc_W21Exception = NULL;

static void raise_w21_exception(
  const char *,
  int,
  const char *,
  const char *
);

static PyObject *py_w21_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
  PyObject *self;

  if (!(self=type->tp_alloc(type, 0)))
    Py_W21_ERROR("Could not alloc Py_WITSML2.1 object", NULL)

  Py_LOCK_INIT = false;
  PyGET_CWS_SOAP = NULL;
  memset(Py_MSG, 0, sizeof(Py_MSG));
  memset(Py_MSG_XML, 0, sizeof(Py_MSG_XML));

  Py_W21_DEBUG(stdout, "New object self created at %p\n", self)

  return (PyObject *)self;
}

static int py_w21_init(PyTypeObject *self, PyObject *args, PyObject *kwds)
{

  if (PyGET_CWS_SOAP != NULL || Py_LOCK_INIT) {
    PyErr_SetString(PyExc_RuntimeError, "Vortex21 config already initialized");
    return -1;
  }

  static char *kwlist[] = {"input_rule", "output_rule", "regex_validator_enable", NULL};

  unsigned long long input_rule = 0, output_rule = 0;
  int regex_validator = 1; // 'p' requires pointer with object size 4 (int)

  // "|" -> all optional
  // "K" -> unsigned long long (64-bit unsigned)
  // "p" -> predicate / boolean
  if (!PyArg_ParseTupleAndKeywords(
    args, kwds, "|KKp:__init__", kwlist,
    &input_rule, &output_rule, &regex_validator
  )) return -1;

  Py_W21_DEBUG(stdout, "\nInitializing config %p\n", PyGET_CWS_SOAP)

  int err = w21_config_new(&PyGET_CWS_SOAP, (uint64_t)input_rule, (uint64_t)output_rule);

  if (err) {
    PyErr_Format(PyExc_RuntimeError, "\nCould not initialize WITSML2.1 config (w21_config_new: %d)", err);
    return -1;
  }

  if (regex_validator != 0) {
    Py_W21_DEBUG(stdout, "\nInitializing input rules validator ...")
    if ((err = w21_enable_input_rules_validator(PyGET_CWS_SOAP)) != 0) {
      w21_config_free(&PyGET_CWS_SOAP);
      PyErr_Format(PyExc_RuntimeError, "Could not initialize WITSML2.1 validator (w21_enable_input_rules_validator: %d)", err);
      return -1;
    }
    Py_W21_DEBUG(stdout, Py_W21_SUCCESS)
  }

  Py_W21_DEBUG(stdout, "\nInitializing LOCKER ...")
  if ((err = pthread_mutex_init(&PyW21_LOCK, NULL))) {
    w21_config_free(&PyGET_CWS_SOAP);
    PyErr_Format(PyExc_RuntimeError, "pthread_mutex_init: %d", err);
    return -1;
  }

  Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

  Py_LOCK_INIT = true;

  Py_W21_DEBUG(stdout, "\nCreated Vortex21 instance at %p\n", PyGET_CWS_SOAP)

  return 0;
}

static void py_w21_dealloc(PyTypeObject *self)
{
  if (Py_LOCK_INIT) {
    Py_W21_DEBUG(stdout, "Destroying lock %p\n", &PyW21_LOCK)
    pthread_mutex_destroy(&PyW21_LOCK);
    Py_LOCK_INIT = false;
  }

  Py_W21_DEBUG(stdout, "Destroying config %p\n", PyGET_CWS_SOAP)
  w21_config_free(&PyGET_CWS_SOAP);
  Py_W21_DEBUG(stdout, "Destroyed config %p\n", PyGET_CWS_SOAP)
  Py_TYPE(self)->tp_free((PyObject *)self);
}

static PyObject *c_read_from_file(PyTypeObject *self, PyObject *args, PyObject *kwds)
{
  static char *kwlist[] = {"file_name", NULL};
  const char *file_name = NULL;

  if (!PyArg_ParseTupleAndKeywords(args, kwds, "s:c_read_from_file", kwlist, &file_name))
    return NULL;

  int err;

  Py_BEGIN_ALLOW_THREADS

  if (pthread_mutex_lock(&PyW21_LOCK) == 0) {

    w21_recycle(PyGET_CWS_SOAP);
    err = cw21rd_AutoDetect_from_file(PyGET_CWS_SOAP, file_name);

    PyVORTEX21_CATCH_ERROR_MESSAGE_FROM_GIL

    pthread_mutex_unlock(&PyW21_LOCK);

  } else
    PyVORTEX21_SET_ERROR_MESSAGE_FROM_GIL(PY_E_READ_FROMFILE_INIT_LOCK_FAILED);

  Py_END_ALLOW_THREADS

  if (err == 0)
    Py_RETURN_NONE;

  PyVORTEX21_THROW_EXCEPTION("c_read_from_file")

  return NULL;
}

static PyObject *c_get_object_name(PyObject *self, PyObject *Py_UNUSED(ignored))
{
  int err = 0;
  PyObject *py_obj_name = NULL;

  Py_BEGIN_ALLOW_THREADS

  if (pthread_mutex_lock(&PyW21_LOCK) == 0) {

    const char *object_name = w21_get_input_object_name(PyGET_CWS_SOAP);

    if (object_name != NULL) {
      py_obj_name = PyUnicode_FromString(object_name);
      // If py_obj_name is NULL, error will be catched outside using PyVORTEX21_THROW_EXCEPTION_MSG(err = PY_E_GET_OBJECT_NAME_UNICODE_FROM_STRING_FAILED)
    } else
      err = PY_E_GET_OBJECT_NAME_NOT_PARSED_YET_OR_OBJECT_ERROR;

    pthread_mutex_unlock(&PyW21_LOCK);

  } else
    PyVORTEX21_SET_ERROR_MESSAGE_FROM_GIL(PY_E_GET_OBJECT_NAME_INIT_LOCK_FAILED)

  Py_END_ALLOW_THREADS

  if (err == 0) {
    if (py_obj_name)
      return py_obj_name;

    err = PY_E_GET_OBJECT_NAME_UNICODE_FROM_STRING_FAILED;
  }

  PyVORTEX21_THROW_EXCEPTION_MSG(err)

  return NULL;
}

static PyObject *c_get_error_description(PyTypeObject *self, PyObject *args, PyObject *kwds)
{
  static char *kwlist[] = {"error_number", NULL};
  int error_number = 0;

  if (!PyArg_ParseTupleAndKeywords(args, kwds, "i:c_get_error_description", kwlist, &error_number))
    return NULL;

  W21_ERROR_DETAIL err_detail, *err_detail_ptr;

  err_detail_ptr = py_w21_error_detail(&err_detail, error_number);

  return Py_BuildValue(
    "{s:i, s:s, s:s}",
    "error", err_detail_ptr->err,
    "tag", err_detail_ptr->tag,
    "detail", err_detail_ptr->detail
  );
}

static PyObject *c_parse(PyObject *self, PyObject *Py_UNUSED(ignored))
{
  int err = 0;
  PyObject *py_obj_name = NULL;

  Py_W21_DEBUG(stdout, "\nc_parse: Entering Py_BEGIN_ALLOW_THREADS ...")
  Py_BEGIN_ALLOW_THREADS

  Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

  Py_W21_DEBUG(stdout, "\nc_parse: Trying lock ...")
  if (pthread_mutex_lock(&PyW21_LOCK) == 0) {

    Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

    if (PyGET_IN_BSON == NULL) {
      Py_W21_DEBUG(stdout, "\nc_parse: Transform WITSML 2.1 to C struct alloc'd object to BSON ...")
      err = bson_read_AutoDetect21(PyGET_CWS_SOAP);
    }
#ifdef PY_DEBUG_W21
    else
      Py_W21_DEBUG(stdout, "\nc_parse: bson read already alloc'd. Ignoring transformation")
#endif

    if (err == 0) {
      Py_W21_DEBUG(stdout, "\nc_parse: Call w21_bson_serialize to transform BSON object to BSON serialized byte array ...")
      struct c_bson_serialized_t *bson_ser = w21_bson_serialize(PyGET_CWS_SOAP);

      Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

      if (bson_ser) {
        Py_W21_DEBUG(stdout, "\nc_parse: Copy %zu bytes to Python byte array  ...", bson_ser->bson_size)
        py_obj_name = PyByteArray_FromStringAndSize((const char *)bson_ser->bson, (Py_ssize_t)bson_ser->bson_size);
        // If py_obj_name is NULL, error will be catched outside using PyVORTEX21_THROW_EXCEPTION_MSG(PY_E_PARSE_PYTHON_OBJECT_FAILED)
      } else {

        Py_W21_DEBUG(stderr, "\nc_parse: w21_bson_serialize returned NULL. Catching error ...")
        // w21_bson_serialize (if error ), message is stored in Vortex21 instance message buffer. We must get err from W21_CONFIG because we MUST catch this information for human readable reason of serialized error (if occurs)
        err = PyGET_CONFIG->error;
      }
    }
#ifdef PY_DEBUG_W21
    else
      Py_W21_DEBUG(stderr, "\nc_parse: Failed to create BSON serialized. Error: %d", err)
#endif

    PyVORTEX21_CATCH_ERROR_MESSAGE_FROM_GIL

    Py_W21_DEBUG(stdout, "\nc_parse: Unlock ...")

    pthread_mutex_unlock(&PyW21_LOCK);

    Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

  } else {
    Py_W21_DEBUG(stderr, "\nc_parse: Lock failed. Catching error ...")
    PyVORTEX21_SET_ERROR_MESSAGE_FROM_GIL(PY_E_PARSE_INIT_LOCK_FAILED)
  }

  Py_W21_DEBUG(stdout, "\nc_parse: Exiting Py_BEGIN_ALLOW_THREADS ...")
  Py_END_ALLOW_THREADS
  Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

  if (err == 0) {
    if (py_obj_name)
      return py_obj_name;

    PyVORTEX21_THROW_EXCEPTION_MSG(PY_E_PARSE_PYTHON_OBJECT_FAILED)

    return NULL;
  }

  PyVORTEX21_THROW_EXCEPTION("c_parse")

  return NULL;
}

static PyObject *c_parse_json(PyObject *self, PyObject *Py_UNUSED(ignored))
{
  int err = 0;
  PyObject *py_obj_name = NULL;

  Py_BEGIN_ALLOW_THREADS

  if (pthread_mutex_lock(&PyW21_LOCK) == 0) {

    if (PyGET_IN_BSON == NULL)
      err = bson_read_AutoDetect21(PyGET_CWS_SOAP);

    if (err == 0) {
      struct c_json_str_t *json = w21_get_json(PyGET_CWS_SOAP);

      if (json) {
        py_obj_name = PyUnicode_FromStringAndSize((const char *)json->json, json->json_len);
        // If py_obj_name is NULL, error will be catched outside using PyVORTEX21_THROW_EXCEPTION_MSG(PY_E_PARSE_JSON_PYTHON_OBJECT_FAILED)
      } else {
        // w21_get_json (if error ), message is stored in Vortex21 instance message buffer. We must get err from W21_CONFIG because we MUST catch this information for human readable reason of string error (if occurs)
        err = PyGET_CONFIG->error;
      }
    }

    PyVORTEX21_CATCH_ERROR_MESSAGE_FROM_GIL

    pthread_mutex_unlock(&PyW21_LOCK);

  } else
    PyVORTEX21_SET_ERROR_MESSAGE_FROM_GIL(PY_E_PARSE_JSON_INIT_LOCK_FAILED)

  Py_END_ALLOW_THREADS

  if (err == 0) {
    if (py_obj_name)
      return py_obj_name;

    PyVORTEX21_THROW_EXCEPTION_MSG(PY_E_PARSE_JSON_PYTHON_OBJECT_FAILED)

    return NULL;
  }

  PyVORTEX21_THROW_EXCEPTION("c_parse_json")

  return NULL;
}

static PyMethodDef pyvortex21_methods[] = {
    {"read_from_file", (PyCFunction)c_read_from_file, METH_VARARGS|METH_KEYWORDS, "Reads a WITSML 2.1 document from file"},
    {"get_object_name", (PyCFunction)c_get_object_name, METH_NOARGS, "Reads WITSML 2.1 object parsed"},
    {"parse", (PyCFunction)c_parse, METH_NOARGS, "Loads serialized BSON from WITSML 2.1 document"},
    {"parse_json", (PyCFunction)c_parse_json, METH_NOARGS, "Loads JSON string from WITSML 2.1 document"},
    {NULL}
};

static PyTypeObject pyvortex21_type = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name="pyvortex21.Vortex21",
    .tp_doc="This modules implements Vortex21 WITSML 2.1 parser in Python 3",
    .tp_basicsize=sizeof(Py_W21_CONFIG),
    .tp_itemsize=0,
    .tp_flags=Py_TPFLAGS_DEFAULT|Py_TPFLAGS_BASETYPE,
    .tp_new=py_w21_new,
    .tp_init=(initproc)py_w21_init,
    .tp_dealloc=(destructor)py_w21_dealloc,
    .tp_methods=pyvortex21_methods
};

// BEGIN PY_W21Exception

static void pyvortex21_free(void *module)
{
  (void)module;

  Py_W21_DEBUG(stdout, "Py_DECREF(PyExc_W21Exception) at %p  ...", PyExc_W21Exception);
  Py_CLEAR(PyExc_W21Exception); // Releases PyExc_W21Exception and set PyExc_W21Exception to NULL
  Py_W21_DEBUG(stdout, "Py_DECREF(PyExc_W21Exception) after release %p  ...", PyExc_W21Exception);
  Py_W21_DEBUG(stdout, Py_W21_SUCCESS)
}

static void raise_w21_exception(
  const char *message,
  int error_code,
  const char *faultstring,
  const char *xml_faultdetail
)
{
  // 1. Instances W21Exception(message)
  Py_W21_DEBUG(stdout, "Creating W21Exception instance PyExc_W21Exception %p", PyExc_W21Exception);
  PyObject *exc_instance = PyObject_CallFunction(
    PyExc_W21Exception, "s", message ? message : ""
  );

  if (exc_instance == NULL) {
    Py_W21_DEBUG(stderr, "Creating W21Exception FAILED. Exit ...");
    return;
  }

  // 2. Create attributes
  Py_W21_DEBUG(stdout, "Creating py_err attribute in W21Exception ...");
  PyObject *py_err = PyLong_FromLong((long)error_code);
  if (py_err == NULL) {
    Py_DECREF(exc_instance);
    Py_W21_DEBUG(stderr, "Creating py_err attribute in W21Exception FAILED. Exit ...");
    return;
  }

  Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

  Py_W21_DEBUG(stdout, "Creating py_fault attribute in W21Exception ...");
  PyObject *py_fault = PyUnicode_FromString(faultstring ? faultstring : "");
  if (py_fault == NULL) {
    Py_DECREF(py_err);
    Py_DECREF(exc_instance);
    Py_W21_DEBUG(stderr, "Creating py_fault attribute in W21Exception FAILED. Exit ...");
    return;
  }

  Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

  Py_W21_DEBUG(stdout, "Creating py_xml attribute in W21Exception ...");
  PyObject *py_xml = PyUnicode_FromString(xml_faultdetail ? xml_faultdetail : "");
  if (py_xml == NULL) {
    Py_DECREF(py_fault);
    Py_DECREF(py_err);
    Py_DECREF(exc_instance);
    Py_W21_DEBUG(stderr, "Creating py_xml attribute in W21Exception FAILED. Exit ...");
    return;
  }

  // 3. Binds atrributes
  Py_W21_DEBUG(stdout, "Setting py_err attribute in W21Exception ...");
  if (PyObject_SetAttrString(exc_instance, "error", py_err) < 0) {
    Py_W21_DEBUG(stderr, "Setting py_err attribute in W21Exception FAILED. Exit ...");
    goto raise_w21_exception_error;
  }

  Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

  Py_W21_DEBUG(stdout, "Setting py_fault attribute in W21Exception ...");
  if (PyObject_SetAttrString(exc_instance, "faultstring", py_fault) < 0) {
    Py_W21_DEBUG(stderr, "Setting py_fault attribute in W21Exception FAILED. Exit ...");
    goto raise_w21_exception_error;
  }

  Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

  Py_W21_DEBUG(stdout, "Setting py_xml attribute in W21Exception ...");
  if (PyObject_SetAttrString(exc_instance, "XMLfaultdetail", py_xml) < 0) {
    Py_W21_DEBUG(stderr, "Setting py_xml attribute in W21Exception FAILED. Exit ...");
    goto raise_w21_exception_error;
  }

  // 4. Shots an exception
  Py_W21_DEBUG(stdout, "Call PyExc_W21Exception at exc_instance %p ...", exc_instance);
  PyErr_SetObject(PyExc_W21Exception, exc_instance);
  Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

raise_w21_exception_error:

  Py_DECREF(py_xml);
  Py_DECREF(py_fault);
  Py_DECREF(py_err);
  Py_DECREF(exc_instance);
}

// END PY_W21Exception

static PyModuleDef pyvortex21_module = {
    PyModuleDef_HEAD_INIT,
    .m_name="pyvortex21",
    .m_doc="High performance WITSML 2.1 parser",
    .m_size=-1,
    .m_free = pyvortex21_free
};

static PyMethodDef pyvortex21_module_functions[] = {
    {"get_error_description", (PyCFunction)c_get_error_description, METH_VARARGS|METH_KEYWORDS, "Vortex21 error description from a given number"},
    {NULL}
};

// BEGIN CONSTANT MANIPULATION
_Static_assert(sizeof(unsigned long long) >= sizeof(uint64_t), "Vortex21 option bits requires long variable >= 8 bytes");

typedef struct _pyvortex21_u64_const_t {
  const char *name;
  uint64_t value;
} PYVORTEX21_U64_CONST;

#define PY_VORTEX21_ADD_U64_CONST(val) {#val, (uint64_t)val}

static PYVORTEX21_U64_CONST _PYVORTEX21_U64_LIST[] = {
  PY_VORTEX21_ADD_U64_CONST(SOAP_XML_STRICT),
  PY_VORTEX21_ADD_U64_CONST(SOAP_XML_IGNORENS),
  {NULL, 0}
};

#undef PY_VORTEX21_ADD_U64_CONST

_Static_assert((sizeof(_PYVORTEX21_U64_LIST) / sizeof(_PYVORTEX21_U64_LIST[0])) > 1, "_PYVORTEX21_U64_LIST Should not be empty");

static int _add_flag_u64(PyObject *m, const char *name, uint64_t value)
{
  PyObject *val = PyLong_FromUnsignedLongLong(value);

  if (val) {
    int res = PyModule_AddObjectRef(m, name, val);
    Py_DECREF(val);
    return res;
  }

  return -10;
}

static int add_flag_u64(PyObject *m)
{
  PYVORTEX21_U64_CONST *pyvortex21_u64_const_list = &_PYVORTEX21_U64_LIST[0];
  int err;

  while (((err = _add_flag_u64(m, pyvortex21_u64_const_list->name, pyvortex21_u64_const_list->value)) == 0) && ((++pyvortex21_u64_const_list)->name != NULL));

  return err;
}

// END CONSTANT MANIPULATION

PyMODINIT_FUNC PyInit_pyvortex21(void)
{
   PyObject *m;

   Py_W21_DEBUG(stdout, "Check is pyvortex21 is ready\n")
   if (PyType_Ready(&pyvortex21_type) < 0)
      Py_W21_ERROR("Can't initialize Python module. Type is not ready\n", NULL)

   Py_W21_DEBUG(stdout, "Creating module ...\n")
   if (!(m = PyModule_Create(&pyvortex21_module)))
      Py_W21_ERROR("Cannot create module \"pyvortex21_module\"\n", NULL)

   Py_W21_DEBUG(stdout, "Module %p created.\n Adding init object", m);
   if (PyModule_AddObjectRef(m, "config", (PyObject *) &pyvortex21_type) < 0) {
      Py_DECREF(m);
      Py_W21_ERROR("Error \"config\" from \"pyvortex21_type\"\n", NULL)
   }

   Py_W21_DEBUG(stdout, "Adding U64 constants")
   int err = add_flag_u64(m);
   if (err) {
      Py_DECREF(m);
      Py_W21_DEBUG(stderr, "add_flag_u64: Adding U64 constants error %d", err)
      Py_W21_ERROR("Error \"add_flag_u64\"", NULL)
   }

   Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

   Py_W21_DEBUG(stdout, "Adding functions to pyvortex21 ...")
   if (PyModule_AddFunctions(m, pyvortex21_module_functions) < 0) {
     Py_DECREF(m);
     Py_W21_DEBUG(stderr, "\nCannot add function to mudule pyvortex21\n")
     Py_W21_ERROR("\nCannot add function to modulemudule pyvortex21\n", NULL)
   }

   Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

   Py_W21_DEBUG(stdout, "Creating PyExc_W21Exception ...", m);
   PyExc_W21Exception = PyErr_NewExceptionWithDoc(
     "pyvortex21.W21Exception",
      "Base PyVortex21 exception",
      PyExc_Exception,
      NULL
   );

   if (PyExc_W21Exception == NULL) {
      Py_DECREF(m);
      Py_W21_ERROR("Error creating W21Exception\"\n", NULL)
   }

   Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

   Py_W21_DEBUG(stdout, "Adding PyExc_W21Exception in PyVortex21 moodule ...", m);

   if (PyModule_AddObjectRef(m, "W21Exception", PyExc_W21Exception) < 0) {
      Py_CLEAR(PyExc_W21Exception);
      Py_DECREF(m);
      Py_W21_ERROR("Error adding W21Exception in module PyVortex21\"\n", NULL)
   }

   Py_W21_DEBUG(stdout, Py_W21_SUCCESS)

   return m;
}

