

all :
	$(MAKE) -C ./rc 
	$(MAKE) -C ./ep 

boot :
	$(MAKE) -C ./rc boot 
	$(MAKE) -C ./ep boot

clean :
	$(MAKE) -C ./rc clean 
	$(MAKE) -C ./ep clean

back :
	$(MAKE) -C ./rc backup_kconfig
	$(MAKE) -C ./ep backup_kconfig


load_e2000q_aarch32 :
	$(MAKE) -C ./rc load_kconfig LOAD_CONFIG_NAME=e2000q_aarch32_demo_baremetal_rc
	$(MAKE) -C ./ep load_kconfig LOAD_CONFIG_NAME=e2000q_aarch32_demo_baremetal_ep


load_e2000q_aarch64 :
	$(MAKE) -C ./rc load_kconfig LOAD_CONFIG_NAME=e2000q_aarch64_demo_baremetal_rc
	$(MAKE) -C ./ep load_kconfig LOAD_CONFIG_NAME=e2000q_aarch64_demo_baremetal_ep

