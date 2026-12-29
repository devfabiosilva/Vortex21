ENDIAN?=LITTLE
STAT?=WITH_STATISTICS
AR=ar rcs
LD=ld -r -b binary
CC=gcc
STRIP=strip
CURDIR=$(PWD)
INCLUDEDIR=$(CURDIR)/core/include

MONGO_C_GIT=https://github.com/mongodb/mongo-c-driver.git
MONGO_C_BRANCH=2.6.1
MONGO_C_DIR=$(CURDIR)/third-party/mongo-c-driver

#-march=x86-64-v4

FLAG=-lpthread -Wno-stringop-truncation -O3 -fPIC -march=native -fno-plt -Wl,--exclude-libs,libbson-shared-${MONGO_C_BRANCH}.a -D$(STAT) -DCWS_$(ENDIAN)_ENDIAN
#DEBUG_FLAG=-g -fsanitize=address,leak -DSOAP_DEBUG $(FLAG)

#TODO Eliminate unused symbols in .so
JAVA_FLAG=-fvisibility=hidden $(FLAG)

GO_FLAG=$(FLAG)

CS_FLAG=$(FLAG)

LIBDIR=$(CURDIR)/core/lib

EXAMPLES_PATH=$(CURDIR)/examples

#JNI_LIB_PATH=wrappers/java
JNI_LIB_PATH=wrappers/java/src/main/resources
JNI_LIB=libw21java11.so
JAVA_EXAMPLES=$(EXAMPLES_PATH)/java
JAVA_SIMPLE_EXAMPLE=$(JAVA_EXAMPLES)/app/SimpleExample
JAVA_SIMPLE_EXAMPLE_EXECUTE_JAR=java -jar SimpleExample-1.0-SNAPSHOT.jar

GO_BASE_PATH=$(CURDIR)/wrappers/go
GO_SRC_PATH=$(GO_BASE_PATH)/c_src
GO_LIB_PATH=$(GO_SRC_PATH)/lib
GO_INCLUDE_PATH=$(GO_SRC_PATH)/include
GO_LIB=libw21go.so

CS_BASE_PATH=$(CURDIR)/wrappers/dotNET/W21CSparser
CS_SRC_PATH=$(CS_BASE_PATH)/src
CS_LIB_PATH=$(CS_BASE_PATH)/libs
CS_INCLUDE_PATH=$(CS_BASE_PATH)/include
CS_LIB=libw21cs.so

C_LIB=libw21.so
C_LIB_PATH=$(CURDIR)

C_SIMPLE_EXAMPLE_PATH=$(CURDIR)/examples/c/shared
C_SIMPLE_EXAMPLE_EXECUTE=vortex21

C_OTHER_EXAMPLES=$(C_SIMPLE_EXAMPLE_PATH)/01_basic_initialization.c $(C_SIMPLE_EXAMPLE_PATH)/02_read_from_file.c $(C_SIMPLE_EXAMPLE_PATH)/03_read_from_stream.c $(C_SIMPLE_EXAMPLE_PATH)/04_parse.c $(C_SIMPLE_EXAMPLE_PATH)/05_recycle.c $(C_SIMPLE_EXAMPLE_PATH)/06_autodetect.c $(C_SIMPLE_EXAMPLE_PATH)/07_statistics.c $(C_SIMPLE_EXAMPLE_PATH)/08_object_name.c $(C_SIMPLE_EXAMPLE_PATH)/09_version.c
C_OTHER_EXAMPLES_EXEC=$(C_OTHER_EXAMPLES:.c=)

JAVA_EXAMPLE_PATH=$(CURDIR)/examples/java
JAVA_OTHER_EXAMPLES=$(JAVA_EXAMPLE_PATH)/01-initialization $(JAVA_EXAMPLE_PATH)/02-parsing $(JAVA_EXAMPLE_PATH)/03-parsing $(JAVA_EXAMPLE_PATH)/04-statistics $(JAVA_EXAMPLE_PATH)/05-version

PYTHON ?= python3
PY_WRAPPER_DIR := wrappers/python

# all: jni go cs
all: mvn_install

witsml21C_o3_native_shared: install_bson
ifneq ("$(wildcard $(CURDIR)/witsml21C_o3_native_shared.o)","")
	@echo "Nothing to do. Skipping witsml21C_o3_native_shared.o"
else
	@echo "Compiling witsml21C_o3_native_shared.o. It can take a little longer ..."
	@$(CC) -c -o witsml21C_o3_native_shared.o $(FLAG) -I. -Icore/include witsml21C.c -DNOHTTP -Wall
	@echo "witsml21C_o3_native_shared.o finished"
endif

c_lib: witsml21C_o3_native_shared
ifneq ("$(wildcard $(C_LIB_PATH)/$(C_LIB))","")
	@echo "Nothing to do $(C_LIB)"
else
	@echo "Compiling C lib ..."
	@$(CC) -o $(C_LIB_PATH)/$(C_LIB) -shared $(FLAG) w21_validator.c w21_deserializer.c core/cws_bson_utils.c core/cws_utils.c w21_config.c w21_events.c w21_input.c w21_messages.c w21_errors.c stdsoap2.c witsml21C_o3_native_shared.o -I. -Icore/include -lbson-shared-${MONGO_C_BRANCH} -Lcore/lib -DNOHTTP -DVERGEN -D$(STAT) -Wall
	strip --strip-unneeded $(C_LIB_PATH)/$(C_LIB)
	@echo "Finished"
endif

jni: witsml21C_o3_native_shared
ifneq ("$(wildcard $(CURDIR)/$(JNI_LIB_PATH)/$(JNI_LIB))","")
	@echo "Nothing to do. $(JNI_LIB)"
else
	@echo "Compiling Java 11 wrapper"
	@$(CC) -o $(JNI_LIB_PATH)/$(JNI_LIB) -shared $(JAVA_FLAG) -I/usr/lib/jvm/default-java/include -I/usr/lib/jvm/default-java/include/linux w21_validator.c w21_deserializer.c core/cws_bson_utils.c core/cws_utils.c w21_config.c w21_events.c w21_input.c w21_messages.c w21_errors.c stdsoap2.c  witsml21C_o3_native_shared.o wrappers/java/parser.c -I. -Icore/include -Iwrappers/java -lbson-shared-${MONGO_C_BRANCH} -Lcore/lib -DNOHTTP -DVERGEN -D$(STAT) -Wall
	strip --strip-unneeded $(JNI_LIB_PATH)/$(JNI_LIB)
	@echo "Finished"
endif

# $(($(nproc) - 1))

mvn_install: jni
	@echo "Running maven ..."
ifneq ("$(wildcard $(CURDIR)/wrappers/java/target)","")
	@echo "Library already compiled. Skipping ..."
else
	pwd && cd $(CURDIR)/wrappers/java && pwd && mvn -U clean install
	@echo "Finished ..."
endif

java_examples: mvn_install
	@echo "Running example $(JAVA_SIMPLE_EXAMPLE) ..."
ifneq ("$(wildcard $(JAVA_SIMPLE_EXAMPLE)/target)","")
	@echo "Already compiled. Skip"
	pwd && cd $(JAVA_SIMPLE_EXAMPLE) && cd target && $(JAVA_SIMPLE_EXAMPLE_EXECUTE_JAR) ../LogInvalid.xml && $(JAVA_SIMPLE_EXAMPLE_EXECUTE_JAR) ../Log.xml && $(JAVA_SIMPLE_EXAMPLE_EXECUTE_JAR) ../OpsReport.xml
else
	pwd && cd $(JAVA_SIMPLE_EXAMPLE) && pwd && mvn clean install && cd target && $(JAVA_SIMPLE_EXAMPLE_EXECUTE_JAR) ../LogInvalid.xml && $(JAVA_SIMPLE_EXAMPLE_EXECUTE_JAR) ../Log.xml && $(JAVA_SIMPLE_EXAMPLE_EXECUTE_JAR) ../OpsReport.xml
endif
	@echo "Java Examples finished"

c_examples: c_lib
	@echo "Running example C examples ..."
ifneq ("$(wildcard $(C_SIMPLE_EXAMPLE_PATH)/$(C_SIMPLE_EXAMPLE_EXECUTE))","")
	@echo "Already compiled. Skip"
	pwd && cd $(C_SIMPLE_EXAMPLE_PATH) && LD_LIBRARY_PATH=$(C_LIB_PATH):$$LD_LIBRARY_PATH ./"$(C_SIMPLE_EXAMPLE_EXECUTE)" Log.xml
else
	@$(CC) -o $(C_SIMPLE_EXAMPLE_PATH)/$(C_SIMPLE_EXAMPLE_EXECUTE) $(FLAG) $(C_SIMPLE_EXAMPLE_PATH)/main.c -I. -Icore/include -Wall -L. -lw21
	pwd && cd $(C_SIMPLE_EXAMPLE_PATH) && LD_LIBRARY_PATH=$(C_LIB_PATH):$$LD_LIBRARY_PATH ./"$(C_SIMPLE_EXAMPLE_EXECUTE)" Log.xml
endif
	@echo "C Examples finished"

c_other_examples: $(C_OTHER_EXAMPLES_EXEC)

$(C_OTHER_EXAMPLES_EXEC): %: %.c c_lib
	$(CC) $(FLAG) -I. -Icore/include -Wall $< -L$(CURDIR) -lw21 -o $@

run_other_examples: c_other_examples
	@for bin in $(C_OTHER_EXAMPLES_EXEC); do \
		echo "=== Executing $$bin ==="; \
		LD_LIBRARY_PATH=$(CURDIR) "$$bin" || exit 1; \
	done

run_other_java_examples: mvn_install
	@for ex in $(JAVA_OTHER_EXAMPLES); do \
		echo "=== Executing $$ex ==="; \
		mvn -f "$$ex/pom.xml" compile exec:java -Dexec.mainClass="org.example.Main" -Dexec.workingdir="$$ex"; \
	done

py-install: witsml21C_o3_native_shared
	$(PYTHON) -m pip install --no-build-isolation --no-deps --force-reinstall ./$(PY_WRAPPER_DIR)

py-install-asan: witsml21C_o3_native_shared
	USE_ASAN=1 $(PYTHON) -m pip install --no-build-isolation --no-deps --force-reinstall ./$(PY_WRAPPER_DIR)

py-wheel: witsml21C_o3_native_shared
	$(PYTHON) -m pip wheel --no-build-isolation --no-deps -w $(PY_WRAPPER_DIR)/dist ./$(PY_WRAPPER_DIR)

.PHONY:
install_bson:
	@echo "Check if mongo-c-driver directory exists ..."
ifneq ("$(wildcard $(MONGO_C_DIR))","")
	@echo "Already cloned. Skip"
else
	@echo "Cloning branch $(MONGO_C_BRANCH) from $(MONGO_C_GIT)"
	pwd && cd $(CURDIR)/third-party && pwd && git clone -b $(MONGO_C_BRANCH) $(MONGO_C_GIT) && cd mongo-c-driver && mkdir compiled && cd compiled && cmake .. -DCMAKE_BUILD_TYPE=Release -DENABLE_MONGOC=OFF -DCMAKE_C_FLAGS="-O3 -march=native -fno-plt" -DCMAKE_INSTALL_PREFIX=$(MONGO_C_DIR)/compiled/out && make -j12 && make install && pwd && cp out/lib/libbson2.a $(LIBDIR)/libbson-static-$(MONGO_C_BRANCH).a -v && cp -frv out/include/bson-$(MONGO_C_BRANCH)/bson $(INCLUDEDIR) && cd src/libbson/CMakeFiles/bson_shared.dir && pwd && ar rcs $(LIBDIR)/libbson-shared-$(MONGO_C_BRANCH).a src/bson/*.o src/jsonsl/*.o __/common/src/*.o
endif

go: witsml21C_o3_native_shared
	@echo "Compiling Golang wrapper"
ifneq ("$(wildcard $(GO_LIB_PATH)/$(GO_LIB))","")
	@echo "Already compiled $(GO_LIB). Skipping ..."
else
	@$(CC) -o $(GO_LIB_PATH)/$(GO_LIB) -shared $(GO_FLAG) w21_validator.c w21_deserializer.c core/cws_bson_utils.c core/cws_utils.c w21_config.c w21_events.c w21_input.c w21_messages.c w21_errors.c stdsoap2.c witsml21C_o3_native_shared.o $(GO_SRC_PATH)/w21go.c -I. -I$(GO_INCLUDE_PATH) -Icore/include -lbson-shared-${MONGO_C_BRANCH} -Lcore/lib -DNOHTTP -DVERGEN -D$(STAT) -Wall
	strip --strip-unneeded $(GO_LIB_PATH)/$(GO_LIB)
	@echo "Finished"
endif

cs: witsml21C_o3_native_shared
	@echo "Compiling .NET/C# wrapper"
ifneq ("$(wildcard $(CS_LIB_PATH)/$(CS_LIB))","")
	@echo "Already compiled $(CS_LIB). Skipping ..."
else
	@$(CC) -o $(CS_LIB_PATH)/$(CS_LIB) -shared $(CS_FLAG) w21_validator.c w21_deserializer.c core/cws_bson_utils.c core/cws_utils.c w21_config.c w21_events.c w21_input.c w21_messages.c w21_errors.c stdsoap2.c witsml21C_o3_native_shared.o $(CS_SRC_PATH)/w21_csparser.c -I. -I$(CS_INCLUDE_PATH) -Icore/include -lbson-shared-${MONGO_C_BRANCH} -Lcore/lib -DNOHTTP -DVERGEN -D$(STAT) -Wall
	strip --strip-unneeded $(CS_LIB_PATH)/$(CS_LIB)
	@echo "Finished"
endif

remove_bson:
ifneq ("$(wildcard $(LIBDIR)/lib*.a)","")
	@echo "Removing BSON library"
	rm -v $(LIBDIR)/lib*.a
	@echo "Removed"
else
	@echo "Nothing to do to remove BSON library"
endif

ifneq ("$(wildcard $(INCLUDEDIR)/bson)","")
	@echo "Removing BSON includes $(INCLUDEDIR)/bson"
	rm -rfv $(INCLUDEDIR)/bson
	@echo "Removed BSON includes $(INCLUDEDIR)/bson"
else
	@echo "Nothing to do to remove BSON includes $(INCLUDEDIR)/bson"
endif

ifneq ("$(wildcard $(MONGO_C_DIR))","")
	@echo "Removing Mongo C branch $(MONGO_C_BRANCH)"
	rm -rfv $(MONGO_C_DIR)
	@echo "Removed Mongo C $(MONGO_C_BRANCH)"
else
	@echo "Nothing to do to remove Mongo C $(MONGO_C_BRANCH)"
endif


remove_pre:
ifneq ("$(wildcard $(CURDIR)/witsml21C_o3_native_shared.o)","")
	@echo "Removing witsml21C_o3_native_shared.o ..."
	rm -v $(CURDIR)/witsml21C_o3_native_shared.o
	@echo "Removed"
else
	@echo "Nothing to do to witsml21C_o3_native_shared.o"
endif


clean:
ifneq ("$(wildcard $(CURDIR)/$(JNI_LIB_PATH)/$(JNI_LIB))","")
	@echo "Removing  $(JNI_LIB)..."
	rm -v $(CURDIR)/$(JNI_LIB_PATH)/$(JNI_LIB)
	@echo "Cleaning maven ..."
	cd $(CURDIR)/wrappers/java && mvn -U clean
	@echo "Cleaning Java examples"
	cd $(JAVA_EXAMPLES)/app/SimpleExample && mvn clean
 ifneq ("$(wildcard $(JAVA_EXAMPLES)/app/SimpleExample/*.bson)","")
	@echo "Removing *.bson documents in Vortex21 JAVA samples"
	rm -v $(JAVA_EXAMPLES)/app/SimpleExample/*.bson
 else
	@echo "No *.bson document found in Vortex21 JAVA samples"
 endif

 ifneq ("$(wildcard $(JAVA_EXAMPLES)/app/SimpleExample/*.json)","")

	rm -v $(JAVA_EXAMPLES)/app/SimpleExample/*.json
 else
	@echo "No *.json document found in Vortex21 JAVA samples"
 endif

	@echo "Finished"
else
	@echo "Nothing to do on removing $(JNI_LIB)"
endif

ifneq ("$(wildcard $(GO_LIB_PATH)/$(GO_LIB))","")
	@echo "Removing $(GO_LIB)..."
	rm -v $(GO_LIB_PATH)/$(GO_LIB)
	@echo "Finished"
else
	@echo "Nothing to do on removing $(GO_LIB)"
endif

ifneq ("$(wildcard $(CS_LIB_PATH)/$(CS_LIB))","")
	@echo "Removing $(CS_LIB)..."
	rm -v $(CS_LIB_PATH)/$(CS_LIB)
	@echo "Finished"
else
	@echo "Nothing to do on removing $(CS_LIB)"
endif

ifneq ("$(wildcard $(C_LIB_PATH)/$(C_LIB))","")
	@echo "Removing $(C_LIB)..."
	rm -v $(C_LIB_PATH)/$(C_LIB)
	@echo "Finished"
else
	@echo "Nothing to do on removing $(C_LIB)"
endif

ifneq ("$(wildcard $(C_SIMPLE_EXAMPLE_PATH)/$(C_SIMPLE_EXAMPLE_EXECUTE))","")
	@echo "Cleaning C examples ..."
	rm -v $(C_SIMPLE_EXAMPLE_PATH)/$(C_SIMPLE_EXAMPLE_EXECUTE)
	@echo "Cleaned C examples"
else
	@echo "Nothing to do with C examples"
endif

ifeq ($(wildcard $(C_OTHER_EXAMPLES_EXEC)),)
	@echo "Empty C other examples, nothing to remove."
else
	rm -f $(wildcard $(C_OTHER_EXAMPLES_EXEC))
endif

	@for ex in $(JAVA_OTHER_EXAMPLES); do \
		if [ -d "$$ex/target" ]; then \
			echo "=== Cleaning $$ex ==="; \
			mvn -f "$$ex/pom.xml" clean || exit 1; \
		else \
			echo "=== Skipping $$ex (no target directory) ==="; \
		fi; \
	done

	#PYTHON INSTALL REMOVE
	rm -rfv $(PY_WRAPPER_DIR)/build $(PY_WRAPPER_DIR)/*.egg-info $(PY_WRAPPER_DIR)/dist
	rm -fv $(PY_WRAPPER_DIR)/*.o
	rm -rfv $(PY_WRAPPER_DIR)/core

