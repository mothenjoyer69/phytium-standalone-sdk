/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
 * All Rights Reserved.
 *  
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it  
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
 * either version 1.0 of the License, or (at your option) any later version. 
 *  
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details. 
 *  
 * 
 * FilePath: fnand_bbm.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:56:12
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fnand_bbm.h"
#include "fnand.h"
#include "parameters.h"

#include <string.h>
#include "ft_debug.h"
#define FNAND_BBM_DEBUG_TAG "FNAND_BBM"
#define FNAND_BBM_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_BBM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_BBM_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_BBM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_BBM_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_BBM_DEBUG_TAG, format, ##__VA_ARGS__)

static FError FNandWriteBbt(FNand *instance_p,
							FNandBbtDesc *desc_p,
							FNandBbtDesc *mirror_desc_p,
							u32 target_addr);

void FNandInitBbtDesc(FNand *instance_p)
{
	int i;
	int index;
	FASSERT(instance_p != NULL);
	FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);

	for (i = 0; i < FNAND_CONNECT_MAX_NUM; i++)
	{
		/*
        * Initialize primary Bad Block Table(BBT)
        */
		instance_p->bbt_manager[i].bbt_desc.page_offset = FNAND_BBT_DESC_PAGE_OFFSET;
		instance_p->bbt_manager[i].bbt_desc.sig_offset = FNAND_BBT_DESC_SIG_OFFSET;
		instance_p->bbt_manager[i].bbt_desc.ver_offset = FNAND_BBT_DESC_VER_OFFSET;
		instance_p->bbt_manager[i].bbt_desc.max_blocks = FNAND_BBT_DESC_MAX_BLOCKS;
		instance_p->bbt_manager[i].bbt_desc.sig_length = FNAND_BBT_DESC_SIG_LEN;
		strcpy(&instance_p->bbt_manager[i].bbt_desc.signature[0], "Bbt0");
		instance_p->bbt_manager[i].bbt_desc.version = 0;
		instance_p->bbt_manager[i].bbt_desc.valid = 0;
		/*
        * Initialize mirror Bad Block Table(BBT)
        */
		instance_p->bbt_manager[i].bbt_mirror_desc.page_offset = FNAND_BBT_DESC_PAGE_OFFSET;
		instance_p->bbt_manager[i].bbt_mirror_desc.sig_offset = FNAND_BBT_DESC_SIG_OFFSET;
		instance_p->bbt_manager[i].bbt_mirror_desc.ver_offset = FNAND_BBT_DESC_VER_OFFSET;
		instance_p->bbt_manager[i].bbt_mirror_desc.sig_length = FNAND_BBT_DESC_SIG_LEN;
		instance_p->bbt_manager[i].bbt_mirror_desc.max_blocks = FNAND_BBT_DESC_MAX_BLOCKS;
		strcpy(&instance_p->bbt_manager[i].bbt_mirror_desc.signature[0], "1tbB");
		instance_p->bbt_manager[i].bbt_mirror_desc.version = 0;
		instance_p->bbt_manager[i].bbt_mirror_desc.valid = 0;

		/*
        * Initialize Bad block search pattern structure
        */
		if (instance_p->nand_geometry[i].bytes_per_page > 512)
		{
			/* For flash page size > 512 bytes */
			instance_p->bbt_manager[i].bb_pattern.options = FNAND_BBT_SCAN_2ND_PAGE;
			instance_p->bbt_manager[i].bb_pattern.offset =
				FNAND_BB_PATTERN_OFFSET_LARGE_PAGE;
			instance_p->bbt_manager[i].bb_pattern.length =
				FNAND_BB_PATTERN_LENGTH_LARGE_PAGE;
		}
		else
		{
			instance_p->bbt_manager[i].bb_pattern.options = FNAND_BBT_SCAN_2ND_PAGE;
			instance_p->bbt_manager[i].bb_pattern.offset =
				FNAND_BB_PATTERN_OFFSET_SMALL_PAGE;
			instance_p->bbt_manager[i].bb_pattern.length =
				FNAND_BB_PATTERN_LENGTH_SMALL_PAGE;
		}
		for (index = 0; index < FNAND_BB_PATTERN_LENGTH_LARGE_PAGE; index++)
		{
			instance_p->bbt_manager[i].bb_pattern.pattern[index] = FNAND_BB_PATTERN;
		}
	}
}

static void FNandConvertBbt(FNand *instance_p, u8 *buf, u32 target_addr)
{
	u32 block_offset;
	u32 block_shift;
	u32 data;
	u8 block_type;
	u32 block_index;
	u32 bbtlen = instance_p->nand_geometry[target_addr].num_blocks >>
				 FNAND_BBT_BLOCK_SHIFT;

	for (block_offset = 0; block_offset < bbtlen; block_offset++)
	{
		data = buf[block_offset];

		/*
	* Clear the RAM based Bad Block Table(BBT) contents
	*/
		instance_p->bbt_manager[target_addr].bbt[block_offset] = 0x0;

		/*
	* Loop through the every 4 blocks in the bitmap
	*/
		for (block_index = 0; block_index < FNAND_BBT_ENTRY_NUM_BLOCKS;
			 block_index++)
		{
			block_shift = FNAND_BBTBLOCKSHIFT(block_index);
			block_type = (data >> block_shift) &
						 FNAND_BLOCK_TYPE_MASK;
			switch (block_type)
			{
			case FNAND_FLASH_BLOCK_FACTORY_BAD:
				/* Factory bad block */
				instance_p->bbt_manager[target_addr].bbt[block_offset] |=
					FNAND_BLOCK_FACTORY_BAD << block_shift;
				break;
			case FNAND_FLASH_BLOCK_RESERVED:
				/* Reserved block */
				instance_p->bbt_manager[target_addr].bbt[block_offset] |=
					FNAND_BLOCK_RESERVED << block_shift;
				break;
			case FNAND_FLASH_BLOCK_BAD:
				/* Bad block due to wear */
				instance_p->bbt_manager[target_addr].bbt[block_offset] |=
					FNAND_BLOCK_BAD << block_shift;
				break;
			default:
				/* Good block */
				/* The BBT entry already defaults to
						* zero */
				break;
			}
		}
	}
}

static FError FNandUpdateBbt(FNand *instance_p, u32 target_addr)
{
	FError ret;
	u8 version;

	/*
	* Update the version number
	*/
	version = instance_p->bbt_manager[target_addr].bbt_desc.version;
	instance_p->bbt_manager[target_addr].bbt_desc.version = (version + 1) % 256;
	version = instance_p->bbt_manager[target_addr].bbt_mirror_desc.version;
	instance_p->bbt_manager[target_addr].bbt_mirror_desc.version = (version + 1) % 256;

	/*
	* Update the primary Bad Block Table(BBT) in flash
	*/
	ret = FNandWriteBbt(instance_p,
						&instance_p->bbt_manager[target_addr].bbt_desc,
						&instance_p->bbt_manager[target_addr].bbt_mirror_desc, target_addr);
	if (ret != FT_SUCCESS)
	{
		return ret;
	}

	/*
	* Update the mirrored Bad Block Table(BBT) in flash
	*/
	ret = FNandWriteBbt(instance_p,
						&instance_p->bbt_manager[target_addr].bbt_mirror_desc,
						&instance_p->bbt_manager[target_addr].bbt_desc, target_addr);
	if (ret != FT_SUCCESS)
	{
		return ret;
	}

	return FT_SUCCESS;
}

static FError FNandMarkBbt(FNand *instance_p,
						   FNandBbtDesc *desc_p,
						   u32 target_addr)
{

	u32 block_index;
	u32 block_offset;
	u8 block_shift;
	u8 old_val;
	u8 new_val;
	FError ret;
	u32 updatebbt = 0;
	u32 index;

	/*
	 * Mark the last four blocks as Reserved
	 */
	block_index = instance_p->nand_geometry[target_addr].num_blocks - desc_p->max_blocks - 1;

	for (index = 0; index < desc_p->max_blocks; index++, block_index++)
	{

		block_offset = block_index >> FNAND_BBT_BLOCK_SHIFT;
		block_shift = FNAND_BBTBLOCKSHIFT(block_index);
		old_val = instance_p->bbt_manager[target_addr].bbt[block_offset];
		new_val = old_val | (FNAND_BLOCK_RESERVED << block_shift);
		instance_p->bbt_manager[target_addr].bbt[block_offset] = new_val;

		if (old_val != new_val)
		{
			updatebbt = 1;
		}
	}

	/*
	 * Update the BBT to flash
	 */
	if (updatebbt)
	{
		ret = FNandUpdateBbt(instance_p, target_addr);
		if (ret != FT_SUCCESS)
		{
			return ret;
		}
	}
	return FT_SUCCESS;
}

static FError FNandWriteBbt(FNand *instance_p,
							FNandBbtDesc *desc_p,
							FNandBbtDesc *mirror_desc_p,
							u32 target_addr)
{
	u64 offset;
	u32 block = instance_p->nand_geometry[target_addr].num_blocks - 1;
	u8 buf[FNAND_MAX_BLOCKS >> FNAND_BBT_BLOCK_SHIFT];
	u8 sparebuf[FNAND_MAX_SPARE_SIZE];
	u8 mask[4] = {0x00, 0x01, 0x02, 0x03};
	u8 Data;
	u32 block_offset;
	u32 block_shift;
	FError ret;
	u32 block_index;
	u32 index;
	u8 block_type;
	u32 bbtlen = instance_p->nand_geometry[target_addr].num_blocks >>
				 FNAND_BBT_BLOCK_SHIFT;

	/*
	 * Find a valid block to write the Bad Block Table(BBT)
	 */
	if (!desc_p->valid)
	{
		for (index = 0; index < desc_p->max_blocks; index++)
		{
			block = (block - index);
			block_offset = block >> FNAND_BBT_BLOCK_SHIFT;
			block_shift = FNAND_BBTBLOCKSHIFT(block);
			block_type = (instance_p->bbt_manager[target_addr].bbt[block_offset] >>
						  block_shift) &
						 FNAND_BLOCK_TYPE_MASK;
			switch (block_type)
			{
			case FNAND_BLOCK_BAD:
			case FNAND_BLOCK_FACTORY_BAD:
				continue;
			default:
				/* Good Block */
				break;
			}
			desc_p->page_offset = block *
								  instance_p->nand_geometry[target_addr].pages_per_block;
			if (desc_p->page_offset != mirror_desc_p->page_offset)
			{
				/* Free block found */
				desc_p->valid = 1;
				break;
			}
		}

		/*
		 * Block not found for writing Bad Block Table(BBT)
		 */
		if (index >= desc_p->max_blocks)
		{
			return FNAND_VALUE_FAILURE;
		}
	}
	else
	{
		block = desc_p->page_offset / instance_p->nand_geometry[target_addr].pages_per_block;
	}

	/*
	 * Convert the memory based BBT to flash based table
	 */
	memset(buf, 0xff, bbtlen);

	/*
	 * Loop through the number of blocks
	 */
	for (block_offset = 0; block_offset < bbtlen; block_offset++)
	{
		Data = instance_p->bbt_manager[target_addr].bbt[block_offset];
		/*
		 * Calculate the bit mask for 4 blocks at a time in loop
		 */
		for (block_index = 0; block_index < FNAND_BBT_ENTRY_NUM_BLOCKS;
			 block_index++)
		{
			block_shift = FNAND_BBTBLOCKSHIFT(block_index);
			buf[block_offset] &= ~(mask[Data &
										FNAND_BLOCK_TYPE_MASK]
								   << block_shift);
			Data >>= FNAND_BBT_BLOCK_SHIFT;
		}
	}

	/*
	 * Write the Bad Block Table(BBT) to flash
	 */
	ret = FNandEraseBlock(instance_p, block, target_addr);
	if (ret != FT_SUCCESS)
	{
		return ret;
	}

	/*
	 * Write the signature and version in the spare data area
	 */
	memset(sparebuf, 0xff, instance_p->nand_geometry[target_addr].spare_bytes_per_page);
	memcpy(sparebuf + desc_p->sig_offset, &desc_p->signature[0],
		   desc_p->sig_length);
	memcpy(sparebuf + desc_p->ver_offset, &desc_p->version, 1);

	/*
	 * Write the BBT to page offset
	 */
	offset = ((u64)desc_p->page_offset) * ((u64)instance_p->nand_geometry[target_addr].bytes_per_page);

	ret = FNandWritePage(instance_p, offset, bbtlen, &buf[0], sparebuf, target_addr);
	if (ret != FT_SUCCESS)
	{
		return ret;
	}
	return FT_SUCCESS;
}

static void FNandCreateBbt(FNand *instance_p, u32 target_addr)
{
	u32 block_index;
	u32 page_index;
	u32 length;
	u32 block_offset;
	u32 block_shift;
	u32 num_pages;
	u32 page;
	u8 buf[FNAND_MAX_SPARE_SIZE];
	u32 bbt_len = instance_p->nand_geometry[target_addr].num_blocks >>
				  FNAND_BBT_BLOCK_SHIFT;
	int status;

	/*
	 * Number of pages to search for bad block pattern
	 */
	if (instance_p->bbt_manager[target_addr].bb_pattern.options & FNAND_BBT_SCAN_2ND_PAGE)
	{
		num_pages = 2;
	}
	else
	{
		num_pages = 1;
	}

	/*
	 * Zero the RAM based Bad Block Table(BBT) entries
	 */
	memset(&instance_p->bbt_manager[target_addr].bbt[0], 0, bbt_len);

	/*
	 * Scan all the blocks for factory marked bad blocks
	 */
	for (block_index = 0; block_index <
						  instance_p->nand_geometry[target_addr].num_blocks;
		 block_index++)
	{
		/*
		 * Block offset in Bad Block Table(BBT) entry
		 */
		block_offset = block_index >> FNAND_BBT_BLOCK_SHIFT;
		/*
		 * Block shift value in the byte
		 */
		block_shift = FNAND_BBTBLOCKSHIFT(block_index);
		page = block_index * instance_p->nand_geometry[target_addr].pages_per_block;

		/*
		 * Search for the bad block pattern
		 */

		for (page_index = 0; page_index < num_pages; page_index++)
		{
			status = FNandReadSpareBytes(instance_p,
										 (page + page_index), &buf[0], FNAND_MAX_SPARE_SIZE, target_addr);

			if (status != FT_SUCCESS)
			{
				/* Marking as bad block */
				instance_p->bbt_manager[target_addr].bbt[block_offset] |=
					(FNAND_BLOCK_FACTORY_BAD << block_shift);
				break;
			}

			/*
			 * Read the spare bytes to check for bad block
			 * pattern
			 */
			for (length = 0; length <
							 instance_p->bbt_manager[target_addr].bb_pattern.length;
				 length++)
			{
				if (buf[instance_p->bbt_manager[target_addr].bb_pattern.offset + length] !=
					instance_p->bbt_manager[target_addr].bb_pattern.pattern[length])
				{
					/* Bad block found */
					instance_p->bbt_manager[target_addr].bbt[block_offset] |=
						(FNAND_BLOCK_FACTORY_BAD << block_shift);
					break;
				}
			}
		}
	}
}

FError FNandSearchBbt(FNand *instance_p, FNandBbtDesc *desc, u32 target_addr)
{
	u32 start_block;
	u32 sig_offset;
	u32 ver_offset;
	u32 max_blocks;
	u32 pageoff;
	u32 sig_length;
	u8 buf[FNAND_MAX_SPARE_SIZE];
	u32 block;
	u32 offset;
	FError ret;

	start_block = instance_p->nand_geometry[target_addr].num_blocks - 1;
	sig_offset = desc->sig_offset;
	ver_offset = desc->ver_offset;
	max_blocks = desc->max_blocks;
	sig_length = desc->sig_length;

	for (block = 0; block < max_blocks; block++)
	{
		pageoff = (start_block - block) *
				  instance_p->nand_geometry[target_addr].pages_per_block;

		ret = FNandReadSpareBytes(instance_p, pageoff, &buf[0], FNAND_MAX_SPARE_SIZE, target_addr);
		if (ret != FT_SUCCESS)
		{
			continue;
		}

		/*
		 * Check the Bad Block Table(BBT) signature
		 */
		for (offset = 0; offset < sig_length; offset++)
		{
			if (buf[offset + sig_offset] != desc->signature[offset])
			{
				break; /* Check the next blocks */
			}
		}
		if (offset >= sig_length)
		{
			/*
			 * Bad Block Table(BBT) found
			 */
			desc->page_offset = pageoff;
			desc->version = buf[ver_offset];
			desc->valid = 1;
			return FT_SUCCESS;
		}
	}
	/*
	 * Bad Block Table(BBT) not found
	 */
	return FNAND_VALUE_ERROR;
}

FError FNandReadBbt(FNand *instance_p, u32 target_addr)
{
	u64 offset;
	u8 buf[FNAND_MAX_BLOCKS >> FNAND_BBT_BLOCK_SHIFT];
	FError status1;
	FError status2;
	FError ret;
	u32 bbtlen;

	FNandBbtDesc *desc_p = &instance_p->bbt_manager[target_addr].bbt_desc;
	FNandBbtDesc *mirror_desc_p = &instance_p->bbt_manager[target_addr].bbt_mirror_desc;

	bbtlen = instance_p->nand_geometry[target_addr].num_blocks >> FNAND_BBT_BLOCK_SHIFT;

	status1 = FNandSearchBbt(instance_p, desc_p, target_addr);
	status2 = FNandSearchBbt(instance_p, mirror_desc_p, target_addr);

	if ((status1 != FT_SUCCESS) && (status2 != FT_SUCCESS))
	{
		FNAND_BBM_DEBUG_E("FNandReadBbt error status1 %x, status2 %x", status1, status2);
		;
		return FNAND_VALUE_FAILURE;
	}

	/*
	 * Bad Block Table found
	 */

	if (desc_p->valid && mirror_desc_p->valid)
	{
		if (desc_p->version > mirror_desc_p->version)
		{
			/*
			* Valid BBT & Mirror BBT found
			*/
			offset = ((u64)desc_p->page_offset) * ((u64)instance_p->nand_geometry[target_addr].bytes_per_page);
			FNandReadPage(instance_p, offset, bbtlen, buf, NULL, target_addr);

			/*
			 * Convert flash BBT to memory based BBT
			*/
			FNandConvertBbt(instance_p, &buf[0], target_addr);
			mirror_desc_p->version = desc_p->version;

			/*
			 * Write the BBT to Mirror BBT location in flash
			 */
			ret = FNandWriteBbt(instance_p, mirror_desc_p,
								desc_p, target_addr);
			if (ret != FT_SUCCESS)
			{
				return ret;
			}
		}
		else if (desc_p->version < mirror_desc_p->version)
		{
			offset = ((u64)mirror_desc_p->page_offset) * ((u64)instance_p->nand_geometry[target_addr].bytes_per_page);
			FNandReadPage(instance_p, offset, bbtlen, buf, NULL, target_addr);

			/*
			 * Convert flash BBT to memory based BBT
			*/
			FNandConvertBbt(instance_p, &buf[0], target_addr);
			desc_p->version = mirror_desc_p->version;

			/*
			 * Write the BBT to Mirror BBT location in flash
			 */
			ret = FNandWriteBbt(instance_p, desc_p,
								mirror_desc_p, target_addr);
			if (ret != FT_SUCCESS)
			{
				return ret;
			}
		}
		else
		{
			/* Both are up-to-date */
			offset = ((u64)desc_p->page_offset) * ((u64)instance_p->nand_geometry[target_addr].bytes_per_page);
			FNandReadPage(instance_p, offset, bbtlen, buf, NULL, target_addr);

			/*
			 * Convert flash BBT to memory based BBT
			*/
			FNandConvertBbt(instance_p, &buf[0], target_addr);
		}
	}
	else if (desc_p->valid)
	{
		/*
		* Valid Primary BBT found
		*/
		offset = ((u64)desc_p->page_offset) * ((u64)instance_p->nand_geometry[target_addr].bytes_per_page);
		FNandReadPage(instance_p, offset, bbtlen, buf, NULL, target_addr);
		/*
			* Convert flash BBT to memory based BBT
		*/
		FNandConvertBbt(instance_p, &buf[0], target_addr);
		desc_p->version = mirror_desc_p->version;

		/*
		* Write the BBT to Mirror BBT location in flash
		*/
		ret = FNandWriteBbt(instance_p, mirror_desc_p,
							desc_p, target_addr);
		if (ret != FT_SUCCESS)
		{
			return ret;
		}
	}
	else
	{
		/*
		 * Valid Mirror BBT found
		 */
		offset = ((u64)mirror_desc_p->page_offset) * ((u64)instance_p->nand_geometry[target_addr].bytes_per_page);
		FNandReadPage(instance_p, offset, bbtlen, buf, NULL, target_addr);

		/*
		* Convert flash BBT to memory based BBT
		*/
		FNandConvertBbt(instance_p, &buf[0], target_addr);
		desc_p->version = mirror_desc_p->version;

		/*
		* Write the BBT to Mirror BBT location in flash
		*/
		ret = FNandWriteBbt(instance_p, desc_p,
							mirror_desc_p, target_addr);
		if (ret != FT_SUCCESS)
		{
			return ret;
		}
	}
	return FT_SUCCESS;
}

FError FNandScanBbt(FNand *instance_p, u32 target_addr)
{
	FError ret;
	FASSERT(instance_p != NULL);
	FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);

	if (FNandReadBbt(instance_p, target_addr) != FT_SUCCESS)
	{
		/*
		* Create memory based Bad Block Table(BBT)
		*/
		FNandCreateBbt(instance_p, target_addr);

		/*
		* Write the Bad Block Table(BBT) to the flash
		*/
		ret = FNandWriteBbt(instance_p,
							&instance_p->bbt_manager[target_addr].bbt_desc,
							&instance_p->bbt_manager[target_addr].bbt_mirror_desc, target_addr);
		if (ret != FT_SUCCESS)
		{
			return ret;
		}

		/*
		* Write the Mirror Bad Block Table(BBT) to the flash
		*/
		ret = FNandWriteBbt(instance_p,
							&instance_p->bbt_manager[target_addr].bbt_mirror_desc,
							&instance_p->bbt_manager[target_addr].bbt_desc, target_addr);
		if (ret != FT_SUCCESS)
		{
			return ret;
		}

		/*
	* Mark the blocks containing Bad Block Table(BBT) as Reserved
	*/
		FNandMarkBbt(instance_p, &instance_p->bbt_manager[target_addr].bbt_desc, target_addr);
		FNandMarkBbt(instance_p, &instance_p->bbt_manager[target_addr].bbt_mirror_desc, target_addr);
	}

	return FT_SUCCESS;
}

int FNandIsBlockBad(FNand *instance_p, u32 block, u32 target_addr)
{
	u8 data;
	u8 block_shift;
	u8 BlockType;
	u32 BlockOffset;

	FASSERT(instance_p != NULL);
	FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
	FASSERT(block < instance_p->nand_geometry[target_addr].num_blocks);

	BlockOffset = block >> FNAND_BBT_BLOCK_SHIFT;
	block_shift = FNAND_BBTBLOCKSHIFT(block);
	data = instance_p->bbt_manager[target_addr].bbt[BlockOffset]; /* Block information in BBT */
	BlockType = (data >> block_shift) & FNAND_BLOCK_TYPE_MASK;

	if (BlockType != FNAND_BLOCK_GOOD)
		return FT_SUCCESS;
	else
		return FNAND_VALUE_FAILURE;
}

int FNandMarkBlockBad(FNand *instance_p, u32 block, u32 target_addr)
{
	u8 data;
	u8 block_shift;
	u32 block_offset;
	u8 oldval;
	u8 newval;
	u32 Status;

	FASSERT(instance_p != NULL);
	FASSERT(instance_p->is_ready == FT_COMPONENT_IS_READY);
	FASSERT(block < instance_p->nand_geometry[target_addr].num_blocks);

	block_offset = block >> FNAND_BBT_BLOCK_SHIFT;
	block_shift = FNAND_BBTBLOCKSHIFT(block);
	data = instance_p->bbt_manager[target_addr].bbt[block_offset]; /* Block information in BBT */

	/*
	 * Mark the block as bad in the RAM based Bad Block Table
	 */
	oldval = data;
	data &= ~(FNAND_BLOCK_TYPE_MASK << block_shift);
	data |= (FNAND_BLOCK_BAD << block_shift);
	newval = data;
	instance_p->bbt_manager[target_addr].bbt[block_offset] = data;

	/*
	 * Update the Bad Block Table(BBT) in flash
	 */
	if (oldval != newval)
	{
		Status = FNandUpdateBbt(instance_p, target_addr);
		if (Status != FT_SUCCESS)
		{
			return Status;
		}
	}
	return FT_SUCCESS;
}