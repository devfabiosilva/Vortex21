import os
from setuptools import setup, Extension

use_asan = os.environ.get("USE_ASAN", "0") == "1"

local_sources =  [
    "py_w21_error.c",
    "module.c",
]

py_sources = [
    "../../stdsoap2.c",
    "../../w21_config.c",
    "../../w21_deserializer.c",
    "../../w21_errors.c",
    "../../w21_events.c",
    "../../w21_input.c",
    "../../w21_messages.c", 
    "../../w21_validator.c",
    "../../core/cws_bson_utils.c",
    "../../core/cws_utils.c",
]

all_sources = list(dict.fromkeys([*local_sources, *py_sources]))

static_libs = [
    "../../core/lib/libbson-shared-2.6.1.a",
]

core_objects = [
    "../../witsml21C_o3_native_shared.o",
]

if not core_objects:
    raise RuntimeError("No *.o file found in ../../")

all_objects = [*core_objects, *static_libs]

extra_compile_args = ["-O3", "-march=native", "-DWITH_STATISTICS", "-Wall", "-Wextra"]
extra_link_args = []

if use_asan:
    extra_compile_args = ["-O1", "-g", "-fno-omit-frame-pointer", "-fsanitize=address,leak", "-DPY_DEBUG_W21", "-Wall", "-Wextra"]
    extra_link_args = ["-fsanitize=address,leak"]

pyvortex21_ext = Extension(
    name="pyvortex21",
    sources=all_sources,
    include_dirs=[
        "../..",
        "../../core/include",
        "include",
    ],
    extra_objects=all_objects,
    libraries=["pthread"],
    extra_compile_args=extra_compile_args,
    extra_link_args=extra_link_args,
)

setup(
    name="pyvortex21",
    version="0.1.0",
    description="High performance standalone WITSML 2.1 parser",
    ext_modules=[pyvortex21_ext],
)

