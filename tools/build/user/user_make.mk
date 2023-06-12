# user code
$(BUILD_OUT_PATH)/libuser.a: libuser.a
libuser.a: 
	$(call invoke_make_in_directory,tools/build/user,makefile,all,USER_CSRC="$(USER_CSRC)" USER_ASRC="$(USER_ASRC)" USER_CXXSRC="$(USER_CXXSRC)" USER_INCLUDE_PATH="$(USER_INCLUDE)" LIBS_NAME=libuser)
libuser_debug:
	$(call invoke_make_in_directory,tools/build/user,makefile,debug,USER_CSRC="$(USER_CSRC)" USER_ASRC="$(USER_ASRC)" USER_CXXSRC="$(USER_CXXSRC)" USER_INCLUDE_PATH="$(USER_INCLUDE)")
libuser_info:
	$(call invoke_make_in_directory,tools/build/user,makefile,compiler_info,USER_CSRC="$(USER_CSRC)" USER_ASRC="$(USER_ASRC)" USER_CXXSRC="$(USER_CXXSRC)" USER_INCLUDE_PATH="$(USER_INCLUDE)")
BAREMETAL_LIBS+= $(BUILD_OUT_PATH)/libuser.a
