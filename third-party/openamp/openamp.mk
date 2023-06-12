ifdef CONFIG_USE_OPENAMP

INC_DIR +=  $(THIRDP_CUR_DIR)/openamp/lib \
			$(THIRDP_CUR_DIR)/openamp/lib/include \
			$(THIRDP_CUR_DIR)/openamp/lib/rpmsg \
			$(THIRDP_CUR_DIR)/openamp/ports


SRC_DIR +=  $(THIRDP_CUR_DIR)/openamp/lib \
			$(THIRDP_CUR_DIR)/openamp/lib/remoteproc \
			$(THIRDP_CUR_DIR)/openamp/lib/rpmsg \
			$(THIRDP_CUR_DIR)/openamp/lib/service/rpmsg/rpc \
			$(THIRDP_CUR_DIR)/openamp/lib/virtio \
			$(THIRDP_CUR_DIR)/openamp/ports
			 

endif #CONFIG_USE_OPENAMP