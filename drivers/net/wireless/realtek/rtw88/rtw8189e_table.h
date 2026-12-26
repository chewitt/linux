/* SPDX-License-Identifier: GPL-2.0 OR BSD-3-Clause */
/* Copyright(c) 2007-2017, 2026  Realtek Corporation
 * Copyright(c) 2026 Alex Novak <alx.linux.dev@gmail.com>
 */

#ifndef __RTW8189E_TABLE_H__
#define __RTW8189E_TABLE_H__

struct rtw8189e_mac_step {
	u16 reg;
	u32 val;
};

extern const struct rtw8189e_mac_step rtw8189e_mac_init_seq[];
extern const size_t rtw8189e_mac_init_seq_len;
extern const struct rtw_table rtw8189e_bb_tbl;
extern const struct rtw_table rtw8189e_agc_tbl;
extern const struct rtw_table rtw8189e_rf_a_tbl;
extern const struct rtw_table rtw8189e_bb_pg_tbl;
extern const struct rtw_table rtw8189e_txpwr_lmt_tbl;

#endif
