#include "memory_layout.h"

    .resource_table SLAVE01_SOURCE_TABLE_ADDR: {
	. = ALIGN(4);
	*(.resource_table)
    }
