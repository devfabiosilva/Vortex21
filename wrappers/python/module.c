#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <Vortex21.h>
#include <pthread.h>
#include <py_w21_macros.h>
#include <py_w21_errors.h>

typedef struct {
  PyObject_HEAD
  struct soap *soap;
  pthread_mutex_t lock;
  bool lock_init;
  char msg[Py_MSG_SIZE];
} Py_W21_CONFIG;

static PyObject *py_w21_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
  PyObject *self;

  if (!(self=type->tp_alloc(type, 0)))
    Py_W21_ERROR("Could not alloc Py_WITSML2.1 object", NULL)

  Py_LOCK_INIT = false;
  PyGET_CWS_SOAP = NULL;
  memset(Py_MSG, 0, sizeof(Py_MSG));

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
  int regex_validator = 1; // 'p' require pointer with object size 4 (int)

  // "|" -> all optional
  // "K" -> unsigned long long (64-bit unsigned)
  // "p" -> predicate / booleano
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

static PyObject *c_test(PyTypeObject *self, PyObject *args, PyObject *kwds)
{
   return Py_BuildValue("s", "Hello World test");
}

static PyMethodDef pyvortex21_methods[] = {
    {"test", (PyCFunction)c_test, METH_NOARGS, "test function"},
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

static PyModuleDef pyvortex21_module = {
    PyModuleDef_HEAD_INIT,
    .m_name="pyvortex21",
    .m_doc="High performance WITSML 2.1 parser",
    .m_size=-1,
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

   return m;
}

