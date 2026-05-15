FUNCTION_BLOCK FB_DianaCore
  VAR_INPUT
    din_0 : BOOL;
    din_1 : BOOL;
    din_2 : BOOL;
    din_3 : BOOL;
    din_4 : BOOL;
    ain_0 : INT;
    ain_1 : INT;
    ain_2 : INT;
    ain_3 : INT;
    aout_0 : INT;
    aout_1 : INT;
    aout_2 : INT;
    aout_3 : INT;
    dout_0 : BOOL;
    dout_1 : BOOL;
    dout_2 : BOOL;
    dout_3 : BOOL;
  END_VAR
  VAR_OUTPUT
    peso_g : INT;
    listo : BOOL;
    calibrando : BOOL;
    cal_estado : INT;
    cal_ref_x10 : INT;
    cal_error_x10 : INT;
    cal_digit : INT;
    enc_conteo : INT;
    enc_click : BOOL;
    enc_estado : BOOL;
    oled_pagina : INT;
    oled_retara : BOOL;
    oled_cal_trig : BOOL;
    oled_togglery1 : BOOL;
    oled_tog_ry1 : BOOL;
    oled_tog_ry2 : BOOL;
    oled_tog_tr1 : BOOL;
    oled_tog_tr2 : BOOL;
    aout_pct_ao1 : INT;
    aout_pct_ao2 : INT;
    aout_pct_ao3 : INT;
    aout_pct_ao4 : INT;
  END_VAR
  VAR
    hasBeenInitialized : BOOL := 0;
  END_VAR

  {{
  FB_DIANACORE_VARS vars;
  vars.DIN_0 = &data__->DIN_0.value;
  vars.DIN_1 = &data__->DIN_1.value;
  vars.DIN_2 = &data__->DIN_2.value;
  vars.DIN_3 = &data__->DIN_3.value;
  vars.DIN_4 = &data__->DIN_4.value;
  vars.AIN_0 = &data__->AIN_0.value;
  vars.AIN_1 = &data__->AIN_1.value;
  vars.AIN_2 = &data__->AIN_2.value;
  vars.AIN_3 = &data__->AIN_3.value;
  vars.AOUT_0 = &data__->AOUT_0.value;
  vars.AOUT_1 = &data__->AOUT_1.value;
  vars.AOUT_2 = &data__->AOUT_2.value;
  vars.AOUT_3 = &data__->AOUT_3.value;
  vars.DOUT_0 = &data__->DOUT_0.value;
  vars.DOUT_1 = &data__->DOUT_1.value;
  vars.DOUT_2 = &data__->DOUT_2.value;
  vars.DOUT_3 = &data__->DOUT_3.value;
  vars.PESO_G = &data__->PESO_G.value;
  vars.LISTO = &data__->LISTO.value;
  vars.CALIBRANDO = &data__->CALIBRANDO.value;
  vars.CAL_ESTADO = &data__->CAL_ESTADO.value;
  vars.CAL_REF_X10 = &data__->CAL_REF_X10.value;
  vars.CAL_ERROR_X10 = &data__->CAL_ERROR_X10.value;
  vars.CAL_DIGIT = &data__->CAL_DIGIT.value;
  vars.ENC_CONTEO = &data__->ENC_CONTEO.value;
  vars.ENC_CLICK = &data__->ENC_CLICK.value;
  vars.ENC_ESTADO = &data__->ENC_ESTADO.value;
  vars.OLED_PAGINA = &data__->OLED_PAGINA.value;
  vars.OLED_RETARA = &data__->OLED_RETARA.value;
  vars.OLED_CAL_TRIG = &data__->OLED_CAL_TRIG.value;
  vars.OLED_TOGGLERY1 = &data__->OLED_TOGGLERY1.value;
  vars.OLED_TOG_RY1 = &data__->OLED_TOG_RY1.value;
  vars.OLED_TOG_RY2 = &data__->OLED_TOG_RY2.value;
  vars.OLED_TOG_TR1 = &data__->OLED_TOG_TR1.value;
  vars.OLED_TOG_TR2 = &data__->OLED_TOG_TR2.value;
  vars.AOUT_PCT_AO1 = &data__->AOUT_PCT_AO1.value;
  vars.AOUT_PCT_AO2 = &data__->AOUT_PCT_AO2.value;
  vars.AOUT_PCT_AO3 = &data__->AOUT_PCT_AO3.value;
  vars.AOUT_PCT_AO4 = &data__->AOUT_PCT_AO4.value;
  }}
  if hasBeenInitialized = False then
  {{
  fb_dianacore_setup(&vars);
  }}
  hasBeenInitialized := True;
  end_if;
  {{
  fb_dianacore_loop(&vars);
  }}
END_FUNCTION_BLOCK

PROGRAM main
  VAR
    core : FB_DIANACORE;
  END_VAR
  VAR
    v_din0 AT %IX0.0 : BOOL := FALSE;
    v_din1 AT %IX0.1 : BOOL := FALSE;
    v_din2 AT %IX0.2 : BOOL := FALSE;
    v_din3 AT %IX0.3 : BOOL := FALSE;
    v_din4 AT %IX0.4 : BOOL := FALSE;
    v_ain0 AT %IW0 : INT := 0;
    v_ain1 AT %IW1 : INT := 0;
    v_ain2 AT %IW2 : INT := 0;
    v_ain3 AT %IW3 : INT := 0;
    v_ry1 AT %QX0.0 : BOOL := FALSE;
    v_ry2 AT %QX0.1 : BOOL := FALSE;
    v_tr1 AT %QX0.2 : BOOL := FALSE;
    v_tr2 AT %QX0.3 : BOOL := FALSE;
    v_ao1 AT %QW0 : INT := 0;
    v_ao2 AT %QW1 : INT := 0;
    v_ao3 AT %QW2 : INT := 0;
    v_ao4 AT %QW3 : INT := 0;
  END_VAR

  core(
      din_0  := v_din0,
      din_1  := v_din1,
      din_2  := v_din2,
      din_3  := v_din3,
      din_4  := v_din4,
      ain_0  := v_ain0,
      ain_1  := v_ain1,
      ain_2  := v_ain2,
      ain_3  := v_ain3,
      aout_0 := v_ao1,
      aout_1 := v_ao2,
      aout_2 := v_ao3,
      aout_3 := v_ao4,
      dout_0 := v_ry1,
      dout_1 := v_ry2,
      dout_2 := v_tr1,
      dout_3 := v_tr2
  );

  IF core.oled_tog_ry1 THEN v_ry1 := NOT v_ry1; END_IF;
  IF core.oled_tog_ry2 THEN v_ry2 := NOT v_ry2; END_IF;
  IF core.oled_tog_tr1 THEN v_tr1 := NOT v_tr1; END_IF;
  IF core.oled_tog_tr2 THEN v_tr2 := NOT v_tr2; END_IF;

  v_ao1 := (core.aout_pct_ao1 * 1023) / 100;
  v_ao2 := (core.aout_pct_ao2 * 1023) / 100;
  v_ao3 := (core.aout_pct_ao3 * 1023) / 100;
  v_ao4 := (core.aout_pct_ao4 * 1023) / 100;
END_PROGRAM


CONFIGURATION Config0

  RESOURCE Res0 ON PLC
    TASK task0(INTERVAL := T#20ms,PRIORITY := 1);
    PROGRAM instance0 WITH task0 : main;
  END_RESOURCE
END_CONFIGURATION

(*DBG:char md5[] = "8b0a3c30ee83e772840aaab64f165b15";*)
(*DBG:/**)
(*DBG: * This file is part of OpenPLC Runtime*)
(*DBG: **)
(*DBG: * Copyright (C) 2023 Autonomy, GP Orcullo*)
(*DBG: * Based on the work by GP Orcullo on Beremiz for uC*)
(*DBG: **)
(*DBG: * This program is free software; you can redistribute it and/or*)
(*DBG: * modify it under the terms of the GNU General Public License*)
(*DBG: * as published by the Free Software Foundation; either version 2*)
(*DBG: * of the License, or (at your option) any later version.*)
(*DBG: **)
(*DBG: * This program is distributed in the hope that it will be useful,*)
(*DBG: * but WITHOUT ANY WARRANTY; without even the implied warranty of*)
(*DBG: * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the*)
(*DBG: * GNU General Public License for more details.*)
(*DBG: **)
(*DBG: * You should have received a copy of the GNU General Public License*)
(*DBG: * along with this program; If not, see <http://www.gnu.org/licenses/>.*)
(*DBG: **)
(*DBG: */*)
(*DBG:*)
(*DBG:#include <stdbool.h>*)
(*DBG:*)
(*DBG:// Include defines.h first for Arduino builds to set USE_*_BLOCKS macros*)
(*DBG:// before iec_std_FB.h processes its conditional includes*)
(*DBG:#ifdef ARDUINO*)
(*DBG:#include "../examples/Baremetal/defines.h"*)
(*DBG:#endif*)
(*DBG:*)
(*DBG:#include "iec_types_all.h"*)
(*DBG:#include "POUS.h"*)
(*DBG:*)
(*DBG:#define SAME_ENDIANNESS      0*)
(*DBG:#define REVERSE_ENDIANNESS   1*)
(*DBG:*)
(*DBG:char plc_program_md5[] = "8b0a3c30ee83e772840aaab64f165b15";*)
(*DBG:*)
(*DBG:uint8_t endianness;*)
(*DBG:*)
(*DBG:*)
(*DBG:extern MAIN RES0__INSTANCE0;*)
(*DBG:*)
(*DBG:static const struct {*)
(*DBG:    void *ptr;*)
(*DBG:    __IEC_types_enum type;*)
(*DBG:} debug_vars[] = {*)
(*DBG:    {&(RES0__INSTANCE0.CORE.EN), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.ENO), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.DIN_0), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.DIN_1), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.DIN_2), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.DIN_3), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.DIN_4), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AIN_0), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AIN_1), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AIN_2), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AIN_3), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AOUT_0), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AOUT_1), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AOUT_2), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AOUT_3), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.DOUT_0), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.DOUT_1), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.DOUT_2), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.DOUT_3), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.PESO_G), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.LISTO), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.CALIBRANDO), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.CAL_ESTADO), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.CAL_REF_X10), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.CAL_ERROR_X10), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.CAL_DIGIT), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.ENC_CONTEO), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.ENC_CLICK), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.ENC_ESTADO), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.OLED_PAGINA), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.OLED_RETARA), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.OLED_CAL_TRIG), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.OLED_TOGGLERY1), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.OLED_TOG_RY1), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.OLED_TOG_RY2), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.OLED_TOG_TR1), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.OLED_TOG_TR2), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AOUT_PCT_AO1), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AOUT_PCT_AO2), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AOUT_PCT_AO3), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.AOUT_PCT_AO4), INT_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.CORE.HASBEENINITIALIZED), BOOL_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_DIN0), BOOL_P_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_DIN1), BOOL_P_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_DIN2), BOOL_P_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_DIN3), BOOL_P_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_DIN4), BOOL_P_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_AIN0), INT_P_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_AIN1), INT_P_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_AIN2), INT_P_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_AIN3), INT_P_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_RY1), BOOL_O_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_RY2), BOOL_O_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_TR1), BOOL_O_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_TR2), BOOL_O_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_AO1), INT_O_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_AO2), INT_O_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_AO3), INT_O_ENUM},*)
(*DBG:    {&(RES0__INSTANCE0.V_AO4), INT_O_ENUM},*)
(*DBG:};*)
(*DBG:*)
(*DBG:#define VAR_COUNT               59*)
(*DBG:*)
(*DBG:uint16_t get_var_count(void)*)
(*DBG:{*)
(*DBG:    return VAR_COUNT;*)
(*DBG:}*)
(*DBG:*)
(*DBG:size_t get_var_size(size_t idx)*)
(*DBG:{*)
(*DBG:    if (idx >= VAR_COUNT)*)
(*DBG:    {*)
(*DBG:        return 0;*)
(*DBG:    }*)
(*DBG:    switch (debug_vars[idx].type) {*)
(*DBG:    case INT_ENUM:*)
(*DBG:    case INT_O_ENUM:*)
(*DBG:    case INT_P_ENUM:*)
(*DBG:        return sizeof(INT);*)
(*DBG:    case BOOL_ENUM:*)
(*DBG:    case BOOL_O_ENUM:*)
(*DBG:    case BOOL_P_ENUM:*)
(*DBG:        return sizeof(BOOL);*)
(*DBG:    default:*)
(*DBG:        return 0;*)
(*DBG:    }*)
(*DBG:}*)
(*DBG:*)
(*DBG:void *get_var_addr(size_t idx)*)
(*DBG:{*)
(*DBG:    void *ptr = debug_vars[idx].ptr;*)
(*DBG:*)
(*DBG:    switch (debug_vars[idx].type) {*)
(*DBG:    case INT_ENUM:*)
(*DBG:        return (void *)&((__IEC_INT_t *) ptr)->value;*)
(*DBG:    case INT_O_ENUM:*)
(*DBG:    case INT_P_ENUM:*)
(*DBG:        return (void *)((((__IEC_INT_p *) ptr)->flags & __IEC_FORCE_FLAG)*)
(*DBG:                        ? &(((__IEC_INT_p *) ptr)->fvalue)*)
(*DBG:                        : ((__IEC_INT_p *) ptr)->value);*)
(*DBG:    case BOOL_ENUM:*)
(*DBG:        return (void *)&((__IEC_BOOL_t *) ptr)->value;*)
(*DBG:    case BOOL_O_ENUM:*)
(*DBG:    case BOOL_P_ENUM:*)
(*DBG:        return (void *)((((__IEC_BOOL_p *) ptr)->flags & __IEC_FORCE_FLAG)*)
(*DBG:                        ? &(((__IEC_BOOL_p *) ptr)->fvalue)*)
(*DBG:                        : ((__IEC_BOOL_p *) ptr)->value);*)
(*DBG:    default:*)
(*DBG:        return 0;*)
(*DBG:    }*)
(*DBG:}*)
(*DBG:*)
(*DBG:void force_var(size_t idx, bool forced, void *val)*)
(*DBG:{*)
(*DBG:    void *ptr = debug_vars[idx].ptr;*)
(*DBG:*)
(*DBG:    if (forced) {*)
(*DBG:        size_t var_size = get_var_size(idx);*)
(*DBG:        switch (debug_vars[idx].type) {*)
(*DBG:        case INT_ENUM: {*)
(*DBG:            memcpy(&((__IEC_INT_t *) ptr)->value, val, var_size);*)
(*DBG:            ((__IEC_INT_t *) ptr)->flags |= __IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        }*)
(*DBG:    *)
(*DBG:        case INT_O_ENUM: {*)
(*DBG:            memcpy((((__IEC_INT_p *) ptr)->value), val, var_size);*)
(*DBG:            memcpy(&((__IEC_INT_p *) ptr)->fvalue, val, var_size);*)
(*DBG:            ((__IEC_INT_p *) ptr)->flags |= __IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        }*)
(*DBG:        case INT_P_ENUM: {*)
(*DBG:            memcpy(&((__IEC_INT_p *) ptr)->fvalue, val, var_size);*)
(*DBG:            ((__IEC_INT_p *) ptr)->flags |= __IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        }*)
(*DBG:        case BOOL_ENUM: {*)
(*DBG:            memcpy(&((__IEC_BOOL_t *) ptr)->value, val, var_size);*)
(*DBG:            ((__IEC_BOOL_t *) ptr)->flags |= __IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        }*)
(*DBG:    *)
(*DBG:        case BOOL_O_ENUM: {*)
(*DBG:            memcpy((((__IEC_BOOL_p *) ptr)->value), val, var_size);*)
(*DBG:            memcpy(&((__IEC_BOOL_p *) ptr)->fvalue, val, var_size);*)
(*DBG:            ((__IEC_BOOL_p *) ptr)->flags |= __IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        }*)
(*DBG:        case BOOL_P_ENUM: {*)
(*DBG:            memcpy(&((__IEC_BOOL_p *) ptr)->fvalue, val, var_size);*)
(*DBG:            ((__IEC_BOOL_p *) ptr)->flags |= __IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        }*)
(*DBG:        default:*)
(*DBG:            break;*)
(*DBG:        }*)
(*DBG:    } else {*)
(*DBG:        switch (debug_vars[idx].type) {*)
(*DBG:        case INT_ENUM:*)
(*DBG:            ((__IEC_INT_t *) ptr)->flags &= ~__IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        case INT_O_ENUM:*)
(*DBG:        case INT_P_ENUM:*)
(*DBG:            ((__IEC_INT_p *) ptr)->flags &= ~__IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        case BOOL_ENUM:*)
(*DBG:            ((__IEC_BOOL_t *) ptr)->flags &= ~__IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        case BOOL_O_ENUM:*)
(*DBG:        case BOOL_P_ENUM:*)
(*DBG:            ((__IEC_BOOL_p *) ptr)->flags &= ~__IEC_FORCE_FLAG;*)
(*DBG:            break;*)
(*DBG:        default:*)
(*DBG:            break;*)
(*DBG:        }*)
(*DBG:    }*)
(*DBG:}*)
(*DBG:*)
(*DBG:void swap_bytes(void *ptr, size_t size)*)
(*DBG:{*)
(*DBG:    uint8_t *bytePtr = (uint8_t *)ptr;*)
(*DBG:    size_t i;*)
(*DBG:    for (i = 0; i < size / 2; ++i)*)
(*DBG:    {*)
(*DBG:        uint8_t temp = bytePtr[i];*)
(*DBG:        bytePtr[i] = bytePtr[size - 1 - i];*)
(*DBG:        bytePtr[size - 1 - i] = temp;*)
(*DBG:    }*)
(*DBG:}*)
(*DBG:*)
(*DBG:void trace_reset(void)*)
(*DBG:{*)
(*DBG:    for (size_t i=0; i < VAR_COUNT; i++)*)
(*DBG:    {*)
(*DBG:        force_var(i, false, 0);*)
(*DBG:    }*)
(*DBG:}*)
(*DBG:*)
(*DBG:void set_trace(size_t idx, bool forced, void *val)*)
(*DBG:{*)
(*DBG:    if (idx >= 0 && idx < VAR_COUNT)*)
(*DBG:    {*)
(*DBG:        if (endianness == REVERSE_ENDIANNESS)*)
(*DBG:        {*)
(*DBG:            // Prevent swapping for STRING type*)
(*DBG:            if (debug_vars[idx].type == STRING_ENUM)*)
(*DBG:            {*)
(*DBG:                // Do nothing*)
(*DBG:                ;*)
(*DBG:            }*)
(*DBG:            else*)
(*DBG:            {*)
(*DBG:                swap_bytes(val, get_var_size(idx));*)
(*DBG:            }*)
(*DBG:        }*)
(*DBG:*)
(*DBG:        force_var(idx, forced, val);*)
(*DBG:    }*)
(*DBG:}*)
(*DBG:*)
(*DBG:void set_endianness(uint8_t value)*)
(*DBG:{*)
(*DBG:    if (value == SAME_ENDIANNESS || value == REVERSE_ENDIANNESS)*)
(*DBG:    {*)
(*DBG:        endianness = value;*)
(*DBG:    }*)
(*DBG:}*)
(*DBG:*)