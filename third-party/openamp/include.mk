ifdef CONFIG_USE_OPENAMP

BUILD_INC_PATH_DIR +=  $(SDK_DIR)/thrid-party/openamp/lib \
			$(SDK_DIR)/thrid-party/openamp/lib/include \
			$(SDK_DIR)/thrid-party/openamp/lib/rpmsg \
			$(SDK_DIR)/thrid-party/openamp/ports
			$(SDK_DIR)/thrid-party/openamp/lib/remoteproc \
			$(SDK_DIR)/thrid-party/openamp/lib/rpmsg \
			$(SDK_DIR)/thrid-party/openamp/lib/service/rpmsg/rpc \
			$(SDK_DIR)/thrid-party/openamp/lib/virtio \
			$(SDK_DIR)/thrid-party/openamp/ports
			 

endif #CONFIG_USE_OPENAMP