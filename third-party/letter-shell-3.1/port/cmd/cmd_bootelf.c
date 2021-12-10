/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-08-31 13:39:34
 * @LastEditTime: 2021-11-19 13:54:33
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#include <stdio.h>
#include "../src/shell.h"
#include "strto.h"
#include "ft_elf.h"

static unsigned long image_load_addr = 0x80100000;

static void BootelfCmdUsage()
{
	printf("usage:\r\n");
	printf("    bootelf [-p|-s] [address] \r\n");
    printf("    load ELF image at [address] via program headers (-p)\r\n");
    printf("    or via section headers (-s)\r\n");
}

static int BootelfCmdEntry(int argc, char *argv[])
{
    unsigned long addr; /* Address of the ELF image */
	unsigned long rc = 0; /* Return value from user code */
    unsigned long load_flg = 0;
	char *sload = NULL;

    if(argc < 2)
	{
		BootelfCmdUsage();
        return -1;
	}

	printf("argc is %d  \r\n",argc) ;
	/* Consume 'bootelf' */
	argc--; argv++;
	
	/* Check for flag. */
	if (argc >= 1 && (argv[0][0] == '-' && (argv[0][1] == 'p' || argv[0][1] == 's'))) 
    {
		sload = argv[0];
		/* Consume flag. */
		argc--; argv++;
	}


	if (argc >= 1 && (argv[0][0] == '-' && (argv[0][1] == 'l'))) 
    {
		/* Consume flag. */
		argc--; argv++;
		load_flg = 1;
	}

	/* Check for address. */
	if (argc >= 1 && strict_strtoul(argv[0], 16, &addr) == 0) 
    {
		/* Consume address */
		argc--; argv++;
	} 
    else
    {
		addr = image_load_addr; 
    }

	if (!ElfIsImageValid(addr))
		return 1;


	if (sload && sload[1] == 'p')
		addr = ElfLoadElfImagePhdr(addr);
	else
		addr = ElfLoadElfImageShdr(addr);


	
	/*
	 * pass address parameter as argv[0] (aka command name),
	 * and all remaining args
	 */
	if (load_flg == 1 ) 
    {
		// sload = argv[0];
		// /* Consume flag. */
		// argc--; argv++;
		printf("## Load application at 0x%08lx ...\n", addr);
	}else{
		printf("## Starting application at 0x%08lx ...\n", addr);
    	rc = ElfExecBootElf((void *)addr, argc, argv);
	}


    printf("## Application terminated, rc = 0x%lx\n", rc);
    return (int)rc;
}

SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), 
                 bootelf, BootelfCmdEntry, Boot from an ELF image in memory);
