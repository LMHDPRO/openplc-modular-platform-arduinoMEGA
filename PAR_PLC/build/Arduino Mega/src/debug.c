/*
 * This file is part of OpenPLC Runtime
 *
 * Copyright (C) 2023 Autonomy, GP Orcullo
 * Based on the work by GP Orcullo on Beremiz for uC
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include <stdbool.h>

// Include defines.h first for Arduino builds to set USE_*_BLOCKS macros
// before iec_std_FB.h processes its conditional includes
#ifdef ARDUINO
#include "../examples/Baremetal/defines.h"
#endif

#include "iec_types_all.h"
#include "POUS.h"

#define SAME_ENDIANNESS      0
#define REVERSE_ENDIANNESS   1

char plc_program_md5[] = "8b0a3c30ee83e772840aaab64f165b15";

uint8_t endianness;


extern MAIN RES0__INSTANCE0;

static const struct {
    void *ptr;
    __IEC_types_enum type;
} debug_vars[] = {
    {&(RES0__INSTANCE0.CORE.EN), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.ENO), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.DIN_0), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.DIN_1), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.DIN_2), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.DIN_3), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.DIN_4), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.AIN_0), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AIN_1), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AIN_2), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AIN_3), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AOUT_0), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AOUT_1), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AOUT_2), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AOUT_3), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.DOUT_0), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.DOUT_1), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.DOUT_2), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.DOUT_3), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.PESO_G), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.LISTO), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.CALIBRANDO), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.CAL_ESTADO), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.CAL_REF_X10), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.CAL_ERROR_X10), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.CAL_DIGIT), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.ENC_CONTEO), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.ENC_CLICK), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.ENC_ESTADO), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.OLED_PAGINA), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.OLED_RETARA), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.OLED_CAL_TRIG), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.OLED_TOGGLERY1), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.OLED_TOG_RY1), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.OLED_TOG_RY2), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.OLED_TOG_TR1), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.OLED_TOG_TR2), BOOL_ENUM},
    {&(RES0__INSTANCE0.CORE.AOUT_PCT_AO1), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AOUT_PCT_AO2), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AOUT_PCT_AO3), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.AOUT_PCT_AO4), INT_ENUM},
    {&(RES0__INSTANCE0.CORE.HASBEENINITIALIZED), BOOL_ENUM},
    {&(RES0__INSTANCE0.V_DIN0), BOOL_P_ENUM},
    {&(RES0__INSTANCE0.V_DIN1), BOOL_P_ENUM},
    {&(RES0__INSTANCE0.V_DIN2), BOOL_P_ENUM},
    {&(RES0__INSTANCE0.V_DIN3), BOOL_P_ENUM},
    {&(RES0__INSTANCE0.V_DIN4), BOOL_P_ENUM},
    {&(RES0__INSTANCE0.V_AIN0), INT_P_ENUM},
    {&(RES0__INSTANCE0.V_AIN1), INT_P_ENUM},
    {&(RES0__INSTANCE0.V_AIN2), INT_P_ENUM},
    {&(RES0__INSTANCE0.V_AIN3), INT_P_ENUM},
    {&(RES0__INSTANCE0.V_RY1), BOOL_O_ENUM},
    {&(RES0__INSTANCE0.V_RY2), BOOL_O_ENUM},
    {&(RES0__INSTANCE0.V_TR1), BOOL_O_ENUM},
    {&(RES0__INSTANCE0.V_TR2), BOOL_O_ENUM},
    {&(RES0__INSTANCE0.V_AO1), INT_O_ENUM},
    {&(RES0__INSTANCE0.V_AO2), INT_O_ENUM},
    {&(RES0__INSTANCE0.V_AO3), INT_O_ENUM},
    {&(RES0__INSTANCE0.V_AO4), INT_O_ENUM},
};

#define VAR_COUNT               59

uint16_t get_var_count(void)
{
    return VAR_COUNT;
}

size_t get_var_size(size_t idx)
{
    if (idx >= VAR_COUNT)
    {
        return 0;
    }
    switch (debug_vars[idx].type) {
    case INT_ENUM:
    case INT_O_ENUM:
    case INT_P_ENUM:
        return sizeof(INT);
    case BOOL_ENUM:
    case BOOL_O_ENUM:
    case BOOL_P_ENUM:
        return sizeof(BOOL);
    default:
        return 0;
    }
}

void *get_var_addr(size_t idx)
{
    void *ptr = debug_vars[idx].ptr;

    switch (debug_vars[idx].type) {
    case INT_ENUM:
        return (void *)&((__IEC_INT_t *) ptr)->value;
    case INT_O_ENUM:
    case INT_P_ENUM:
        return (void *)((((__IEC_INT_p *) ptr)->flags & __IEC_FORCE_FLAG)
                        ? &(((__IEC_INT_p *) ptr)->fvalue)
                        : ((__IEC_INT_p *) ptr)->value);
    case BOOL_ENUM:
        return (void *)&((__IEC_BOOL_t *) ptr)->value;
    case BOOL_O_ENUM:
    case BOOL_P_ENUM:
        return (void *)((((__IEC_BOOL_p *) ptr)->flags & __IEC_FORCE_FLAG)
                        ? &(((__IEC_BOOL_p *) ptr)->fvalue)
                        : ((__IEC_BOOL_p *) ptr)->value);
    default:
        return 0;
    }
}

void force_var(size_t idx, bool forced, void *val)
{
    void *ptr = debug_vars[idx].ptr;

    if (forced) {
        size_t var_size = get_var_size(idx);
        switch (debug_vars[idx].type) {
        case INT_ENUM: {
            memcpy(&((__IEC_INT_t *) ptr)->value, val, var_size);
            ((__IEC_INT_t *) ptr)->flags |= __IEC_FORCE_FLAG;
            break;
        }
    
        case INT_O_ENUM: {
            memcpy((((__IEC_INT_p *) ptr)->value), val, var_size);
            memcpy(&((__IEC_INT_p *) ptr)->fvalue, val, var_size);
            ((__IEC_INT_p *) ptr)->flags |= __IEC_FORCE_FLAG;
            break;
        }
        case INT_P_ENUM: {
            memcpy(&((__IEC_INT_p *) ptr)->fvalue, val, var_size);
            ((__IEC_INT_p *) ptr)->flags |= __IEC_FORCE_FLAG;
            break;
        }
        case BOOL_ENUM: {
            memcpy(&((__IEC_BOOL_t *) ptr)->value, val, var_size);
            ((__IEC_BOOL_t *) ptr)->flags |= __IEC_FORCE_FLAG;
            break;
        }
    
        case BOOL_O_ENUM: {
            memcpy((((__IEC_BOOL_p *) ptr)->value), val, var_size);
            memcpy(&((__IEC_BOOL_p *) ptr)->fvalue, val, var_size);
            ((__IEC_BOOL_p *) ptr)->flags |= __IEC_FORCE_FLAG;
            break;
        }
        case BOOL_P_ENUM: {
            memcpy(&((__IEC_BOOL_p *) ptr)->fvalue, val, var_size);
            ((__IEC_BOOL_p *) ptr)->flags |= __IEC_FORCE_FLAG;
            break;
        }
        default:
            break;
        }
    } else {
        switch (debug_vars[idx].type) {
        case INT_ENUM:
            ((__IEC_INT_t *) ptr)->flags &= ~__IEC_FORCE_FLAG;
            break;
        case INT_O_ENUM:
        case INT_P_ENUM:
            ((__IEC_INT_p *) ptr)->flags &= ~__IEC_FORCE_FLAG;
            break;
        case BOOL_ENUM:
            ((__IEC_BOOL_t *) ptr)->flags &= ~__IEC_FORCE_FLAG;
            break;
        case BOOL_O_ENUM:
        case BOOL_P_ENUM:
            ((__IEC_BOOL_p *) ptr)->flags &= ~__IEC_FORCE_FLAG;
            break;
        default:
            break;
        }
    }
}

void swap_bytes(void *ptr, size_t size)
{
    uint8_t *bytePtr = (uint8_t *)ptr;
    size_t i;
    for (i = 0; i < size / 2; ++i)
    {
        uint8_t temp = bytePtr[i];
        bytePtr[i] = bytePtr[size - 1 - i];
        bytePtr[size - 1 - i] = temp;
    }
}

void trace_reset(void)
{
    for (size_t i=0; i < VAR_COUNT; i++)
    {
        force_var(i, false, 0);
    }
}

void set_trace(size_t idx, bool forced, void *val)
{
    if (idx >= 0 && idx < VAR_COUNT)
    {
        if (endianness == REVERSE_ENDIANNESS)
        {
            // Prevent swapping for STRING type
            if (debug_vars[idx].type == STRING_ENUM)
            {
                // Do nothing
                ;
            }
            else
            {
                swap_bytes(val, get_var_size(idx));
            }
        }

        force_var(idx, forced, val);
    }
}

void set_endianness(uint8_t value)
{
    if (value == SAME_ENDIANNESS || value == REVERSE_ENDIANNESS)
    {
        endianness = value;
    }
}
