/**
 * @file bit_tools.h
 * @brief Bit manipulation tools (Hardware-Agnostic)
 *
 * ```LICENSE
 * Copyright (c) 2026 furdog <https://github.com/furdog>
 *
 * SPDX-License-Identifier: 0BSD
 * ```
 *
 * NO LMM has been used. All the code below is handwritten by
 * human expert (me, furdog). Following strict MISRA and NASA guidelines.
 */
#ifndef BIT_TOOLS_H
#define BIT_TOOLS_H

#include <assert.h>
#include <stdint.h>

/******************************************************************************
 * MASK RELATED FUNCTIONS (uint8_t)
 *****************************************************************************/
/** This function returns bitmask by
 *  following example diagram (len=2):
 *                    76 543210 | bit index
 *                    -- ------
 *                    00|111111 | bits
 *                    |/ \    /
 *       MSB bits masked  \  /
 *                         |/
 *                    untouched bits
 *
 * Inv: None. Pre: None. Post: B0: r=0 if len >= 8 */
uint8_t bt_mask_msb_u8(uint8_t len);

/** This function returns bitmask by
 *  following example diagram (len=3):
 *                    76543 210 | bit index
 *                    ----- ---
 *                    11111|000 | bits
 *                    \   / \ |
 *                     \ |   \|
 *                      \|   LSB bits masked
 *                    untouched bits
 *
 * Inv: None. Pre: None. Post: B0: r=0 if len >= 8 */
uint8_t bt_mask_lsb_u8(uint8_t len);

/** This function masks bits in byte by
 *  following diagram (msb=2, lsb=2):
 *
 *         76 5432 10 | bit index
 *         -- ---- --
 *         00|1111|00 | bits
 *         \/ \  / \/
 *  MSB mask   \|  LSB mask
 *              |
 *     untouched bits (4)
 * Inv: None. Pre: None. Post: see: bt_mask_msb_u8, bt_mask_lsb_u8 */
uint8_t bt_mask_rng_u8(uint8_t msb, uint8_t lsb);

/** Same as bt_mask_rng_u8, but inverted. */
uint8_t bt_imask_rng_u8(uint8_t msb, uint8_t lsb);

/** Test masking functions satisfy their contracts. */
void bt_mask_test(void);

#ifndef BIT_TOOLS_NO_IMPL
uint8_t bt_mask_msb_u8(uint8_t len)
{
	const uint8_t mask    = 0xFFU;
	const uint8_t max_len = 8U;

	/* Prevent undefined behaviour (UB). Satisfy B0 */
	return (len >= max_len) ? 0x00U : (uint8_t)(mask >> len);
}

uint8_t bt_mask_lsb_u8(uint8_t len)
{
	const uint8_t mask    = 0xFFU;
	const uint8_t max_len = 8U;

	/* Prevent undefined behaviour (UB). Satisfy B0 */
	return (len >= max_len) ? 0x00U : (uint8_t)(mask << len);
}

uint8_t bt_mask_rng_u8(uint8_t msb, uint8_t lsb)
{
	return (bt_mask_msb_u8(msb) & bt_mask_lsb_u8(lsb));
}

uint8_t bt_imask_rng_u8(uint8_t msb, uint8_t lsb)
{
	return ~bt_mask_rng_u8(msb, lsb);
}

void bt_mask_test(void)
{
	/** NOLINTBEGIN (readability-magic-numbers) */
	/** Test simple working cases */
	assert(bt_mask_msb_u8(2U) == 0x3FU);	  /* 0011 1111 */
	assert(bt_mask_lsb_u8(2U) == 0xFCU);	  /* 1111 1100 */
	assert(bt_imask_rng_u8(2U, 2U) == 0xC3U); /* 1100 0011 */

	/** Test contracts (B0) */
	assert(bt_mask_msb_u8(7U) == 0x01U); /* 0000 0001 */
	assert(bt_mask_msb_u8(8U) == 0x00U);
	assert(bt_mask_lsb_u8(7U) == 0x80U); /* 1000 0000 */
	assert(bt_mask_lsb_u8(8U) == 0x00U);

	/** Extra checks, to be sure */
	assert(bt_imask_rng_u8(3U, 3U) == 0xE7U); /* 1110 0111 */
	assert(bt_imask_rng_u8(4U, 4U) == 0xFFU);
	assert(bt_imask_rng_u8(8U, 8U) == 0xFFU);

	/** NOLINTEND (readability-magic-numbers) */
}
#endif /* BIT_TOOLS_NO_IMPL */

#endif /* BIT_TOOLS_H */
