ifdef CONFIG_USE_FREEMODBUS

	CSRCS_FILES += $(wildcard *.c) 
	CSRCS_FILES += $(wildcard functions/*.c)
	CSRCS_FILES += $(wildcard port/*.c)
	
	ifdef CONFIG_USE_MODBUS_ASCII
		CSRCS_FILES += $(wildcard ascii/*.c)
	endif
	ifdef CONFIG_USE_MODBUS_RTU
		CSRCS_FILES += $(wildcard rtu/*.c)
	endif
	ifdef CONFIG_USE_MODBUS_TCP
		CSRCS_FILES += $(wildcard tcp /*.c)
	endif
endif