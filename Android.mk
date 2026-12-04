LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := RAGEPhysicsRagdoll
LOCAL_SRC_FILES := main.cpp include/mod/logger.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include
LOCAL_CPPFLAGS += -std=c++17 -O2 -fvisibility=hidden
LOCAL_CFLAGS += -mfloat-abi=softfp -DNDEBUG
LOCAL_LDLIBS += -llog

include $(BUILD_SHARED_LIBRARY)
