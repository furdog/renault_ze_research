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
 * BIT SHIFT RELATED FUNCTIONS (uint8_t)
 *
 * Enhanced safety measures:
 * - Undefined behaviour(UB) prevention:
 *   Result is guaranted to be 0x00 if `len` is bigger than type length.
 *
 * - Implicit type conversion and integer promotion prevention:
 *   Explicit casts to base type for bitwise operations.
 *****************************************************************************/

/** Shifts data right (>>). */
uint8_t bt_rsh_u8(uint8_t data, uint8_t len);

/** Shifts data left (<<). */
uint8_t bt_lsh_u8(uint8_t data, uint8_t len);

/** Returns `len` MSB bit mask. Example len=4: 00001111b. */
uint8_t bt_msb_u8(uint8_t len);

/** Returns `len` LSB bit mask. Example len=4: 11110000b. */
uint8_t bt_lsb_u8(uint8_t len);

/** Inverts bits. */
uint8_t bt_inv_u8(uint8_t data);

#ifndef BIT_TOOLS_NO_IMPL
uint8_t bt_rsh_u8(const uint8_t data, const uint8_t len)
{
	return (len >= 8U) /* NOLINT (readability-magic-numbers) */
		   ? 0x00U
		   : (uint8_t)(data >> len);
}

uint8_t bt_lsh_u8(const uint8_t data, const uint8_t len)
{
	return (len >= 8U) /* NOLINT (readability-magic-numbers) */
		   ? 0x00U
		   : (uint8_t)(data << len);
}

uint8_t bt_msb_u8(const uint8_t len)
{
	return bt_rsh_u8(0xFFU, len); /* NOLINT (readability-magic-numbers) */
}

uint8_t bt_lsb_u8(const uint8_t len)
{
	return bt_lsh_u8(0xFFU, len); /* NOLINT (readability-magic-numbers) */
}

uint8_t bt_inv_u8(const uint8_t data) { return ~data; }
#endif /* BIT_TOOLS_NO_IMPL */

#endif /* BIT_TOOLS_H */
