#include "POUS.h"
#include "Config0.h"

void FB_DIANACORE_init__(FB_DIANACORE *data__, BOOL retain) {
  __INIT_VAR(data__->EN,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->ENO,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->DIN_0,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DIN_1,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DIN_2,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DIN_3,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DIN_4,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->AIN_0,0,retain)
  __INIT_VAR(data__->AIN_1,0,retain)
  __INIT_VAR(data__->AIN_2,0,retain)
  __INIT_VAR(data__->AIN_3,0,retain)
  __INIT_VAR(data__->AOUT_0,0,retain)
  __INIT_VAR(data__->AOUT_1,0,retain)
  __INIT_VAR(data__->AOUT_2,0,retain)
  __INIT_VAR(data__->AOUT_3,0,retain)
  __INIT_VAR(data__->DOUT_0,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DOUT_1,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DOUT_2,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DOUT_3,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->PESO_G,0,retain)
  __INIT_VAR(data__->LISTO,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->CALIBRANDO,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->CAL_ESTADO,0,retain)
  __INIT_VAR(data__->CAL_REF_X10,0,retain)
  __INIT_VAR(data__->CAL_ERROR_X10,0,retain)
  __INIT_VAR(data__->CAL_DIGIT,0,retain)
  __INIT_VAR(data__->ENC_CONTEO,0,retain)
  __INIT_VAR(data__->ENC_CLICK,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->ENC_ESTADO,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->OLED_PAGINA,0,retain)
  __INIT_VAR(data__->OLED_RETARA,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->OLED_CAL_TRIG,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->OLED_TOGGLERY1,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->OLED_TOG_RY1,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->OLED_TOG_RY2,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->OLED_TOG_TR1,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->OLED_TOG_TR2,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->AOUT_PCT_AO1,0,retain)
  __INIT_VAR(data__->AOUT_PCT_AO2,0,retain)
  __INIT_VAR(data__->AOUT_PCT_AO3,0,retain)
  __INIT_VAR(data__->AOUT_PCT_AO4,0,retain)
  __INIT_VAR(data__->HASBEENINITIALIZED,0,retain)
}

// Code part
void FB_DIANACORE_body__(FB_DIANACORE *data__) {
  // Control execution
  if (!__GET_VAR(data__->EN)) {
    __SET_VAR(data__->,ENO,,__BOOL_LITERAL(FALSE));
    return;
  }
  else {
    __SET_VAR(data__->,ENO,,__BOOL_LITERAL(TRUE));
  }
  // Initialise TEMP variables

  #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
  #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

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
  
  #undef GetFbVar
  #undef SetFbVar
;
  if ((__GET_VAR(data__->HASBEENINITIALIZED,) == __BOOL_LITERAL(FALSE))) {
    #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
    #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

  fb_dianacore_setup(&vars);
  
    #undef GetFbVar
    #undef SetFbVar
;
    __SET_VAR(data__->,HASBEENINITIALIZED,,__BOOL_LITERAL(TRUE));
  };
  #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
  #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

  fb_dianacore_loop(&vars);
  
  #undef GetFbVar
  #undef SetFbVar
;

  goto __end;

__end:
  return;
} // FB_DIANACORE_body__() 





void MAIN_init__(MAIN *data__, BOOL retain) {
  FB_DIANACORE_init__(&data__->CORE,retain);
  __INIT_LOCATED(BOOL,__IX0_0,data__->V_DIN0,retain)
  __INIT_LOCATED_VALUE(data__->V_DIN0,__BOOL_LITERAL(FALSE))
  __INIT_LOCATED(BOOL,__IX0_1,data__->V_DIN1,retain)
  __INIT_LOCATED_VALUE(data__->V_DIN1,__BOOL_LITERAL(FALSE))
  __INIT_LOCATED(BOOL,__IX0_2,data__->V_DIN2,retain)
  __INIT_LOCATED_VALUE(data__->V_DIN2,__BOOL_LITERAL(FALSE))
  __INIT_LOCATED(BOOL,__IX0_3,data__->V_DIN3,retain)
  __INIT_LOCATED_VALUE(data__->V_DIN3,__BOOL_LITERAL(FALSE))
  __INIT_LOCATED(BOOL,__IX0_4,data__->V_DIN4,retain)
  __INIT_LOCATED_VALUE(data__->V_DIN4,__BOOL_LITERAL(FALSE))
  __INIT_LOCATED(INT,__IW0,data__->V_AIN0,retain)
  __INIT_LOCATED_VALUE(data__->V_AIN0,0)
  __INIT_LOCATED(INT,__IW1,data__->V_AIN1,retain)
  __INIT_LOCATED_VALUE(data__->V_AIN1,0)
  __INIT_LOCATED(INT,__IW2,data__->V_AIN2,retain)
  __INIT_LOCATED_VALUE(data__->V_AIN2,0)
  __INIT_LOCATED(INT,__IW3,data__->V_AIN3,retain)
  __INIT_LOCATED_VALUE(data__->V_AIN3,0)
  __INIT_LOCATED(BOOL,__QX0_0,data__->V_RY1,retain)
  __INIT_LOCATED_VALUE(data__->V_RY1,__BOOL_LITERAL(FALSE))
  __INIT_LOCATED(BOOL,__QX0_1,data__->V_RY2,retain)
  __INIT_LOCATED_VALUE(data__->V_RY2,__BOOL_LITERAL(FALSE))
  __INIT_LOCATED(BOOL,__QX0_2,data__->V_TR1,retain)
  __INIT_LOCATED_VALUE(data__->V_TR1,__BOOL_LITERAL(FALSE))
  __INIT_LOCATED(BOOL,__QX0_3,data__->V_TR2,retain)
  __INIT_LOCATED_VALUE(data__->V_TR2,__BOOL_LITERAL(FALSE))
  __INIT_LOCATED(INT,__QW0,data__->V_AO1,retain)
  __INIT_LOCATED_VALUE(data__->V_AO1,0)
  __INIT_LOCATED(INT,__QW1,data__->V_AO2,retain)
  __INIT_LOCATED_VALUE(data__->V_AO2,0)
  __INIT_LOCATED(INT,__QW2,data__->V_AO3,retain)
  __INIT_LOCATED_VALUE(data__->V_AO3,0)
  __INIT_LOCATED(INT,__QW3,data__->V_AO4,retain)
  __INIT_LOCATED_VALUE(data__->V_AO4,0)
}

// Code part
void MAIN_body__(MAIN *data__) {
  // Initialise TEMP variables

  __SET_VAR(data__->CORE.,DIN_0,,__GET_LOCATED(data__->V_DIN0,));
  __SET_VAR(data__->CORE.,DIN_1,,__GET_LOCATED(data__->V_DIN1,));
  __SET_VAR(data__->CORE.,DIN_2,,__GET_LOCATED(data__->V_DIN2,));
  __SET_VAR(data__->CORE.,DIN_3,,__GET_LOCATED(data__->V_DIN3,));
  __SET_VAR(data__->CORE.,DIN_4,,__GET_LOCATED(data__->V_DIN4,));
  __SET_VAR(data__->CORE.,AIN_0,,__GET_LOCATED(data__->V_AIN0,));
  __SET_VAR(data__->CORE.,AIN_1,,__GET_LOCATED(data__->V_AIN1,));
  __SET_VAR(data__->CORE.,AIN_2,,__GET_LOCATED(data__->V_AIN2,));
  __SET_VAR(data__->CORE.,AIN_3,,__GET_LOCATED(data__->V_AIN3,));
  __SET_VAR(data__->CORE.,AOUT_0,,__GET_LOCATED(data__->V_AO1,));
  __SET_VAR(data__->CORE.,AOUT_1,,__GET_LOCATED(data__->V_AO2,));
  __SET_VAR(data__->CORE.,AOUT_2,,__GET_LOCATED(data__->V_AO3,));
  __SET_VAR(data__->CORE.,AOUT_3,,__GET_LOCATED(data__->V_AO4,));
  __SET_VAR(data__->CORE.,DOUT_0,,__GET_LOCATED(data__->V_RY1,));
  __SET_VAR(data__->CORE.,DOUT_1,,__GET_LOCATED(data__->V_RY2,));
  __SET_VAR(data__->CORE.,DOUT_2,,__GET_LOCATED(data__->V_TR1,));
  __SET_VAR(data__->CORE.,DOUT_3,,__GET_LOCATED(data__->V_TR2,));
  FB_DIANACORE_body__(&data__->CORE);
  if (__GET_VAR(data__->CORE.OLED_TOG_RY1,)) {
    __SET_LOCATED(data__->,V_RY1,,!(__GET_LOCATED(data__->V_RY1,)));
  };
  if (__GET_VAR(data__->CORE.OLED_TOG_RY2,)) {
    __SET_LOCATED(data__->,V_RY2,,!(__GET_LOCATED(data__->V_RY2,)));
  };
  if (__GET_VAR(data__->CORE.OLED_TOG_TR1,)) {
    __SET_LOCATED(data__->,V_TR1,,!(__GET_LOCATED(data__->V_TR1,)));
  };
  if (__GET_VAR(data__->CORE.OLED_TOG_TR2,)) {
    __SET_LOCATED(data__->,V_TR2,,!(__GET_LOCATED(data__->V_TR2,)));
  };
  __SET_LOCATED(data__->,V_AO1,,((__GET_VAR(data__->CORE.AOUT_PCT_AO1,) * 1023) / 100));
  __SET_LOCATED(data__->,V_AO2,,((__GET_VAR(data__->CORE.AOUT_PCT_AO2,) * 1023) / 100));
  __SET_LOCATED(data__->,V_AO3,,((__GET_VAR(data__->CORE.AOUT_PCT_AO3,) * 1023) / 100));
  __SET_LOCATED(data__->,V_AO4,,((__GET_VAR(data__->CORE.AOUT_PCT_AO4,) * 1023) / 100));

  goto __end;

__end:
  return;
} // MAIN_body__() 





