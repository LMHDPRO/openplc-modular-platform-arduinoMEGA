#include "POUS.h"
#include "Config0.h"

void FB_ENCODERROTARY_init__(FB_ENCODERROTARY *data__, BOOL retain) {
  __INIT_VAR(data__->EN,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->ENO,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->CONTEO,0,retain)
  __INIT_VAR(data__->SW_CLICK,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->SW_ESTADO,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->HASBEENINITIALIZED,0,retain)
}

// Code part
void FB_ENCODERROTARY_body__(FB_ENCODERROTARY *data__) {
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

  FB_ENCODERROTARY_VARS vars;
  vars.CONTEO = &data__->CONTEO.value;
  vars.SW_CLICK = &data__->SW_CLICK.value;
  vars.SW_ESTADO = &data__->SW_ESTADO.value;
  
  #undef GetFbVar
  #undef SetFbVar
;
  if ((__GET_VAR(data__->HASBEENINITIALIZED,) == __BOOL_LITERAL(FALSE))) {
    #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
    #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

  fb_encoderrotary_setup(&vars);
  
    #undef GetFbVar
    #undef SetFbVar
;
    __SET_VAR(data__->,HASBEENINITIALIZED,,__BOOL_LITERAL(TRUE));
  };
  #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
  #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

  fb_encoderrotary_loop(&vars);
  
  #undef GetFbVar
  #undef SetFbVar
;

  goto __end;

__end:
  return;
} // FB_ENCODERROTARY_body__() 





void FB_HX711_init__(FB_HX711 *data__, BOOL retain) {
  __INIT_VAR(data__->EN,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->ENO,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->TARA_CMD,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->ENC_DELTA,0,retain)
  __INIT_VAR(data__->ENC_CLICK,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->PESO_G,0,retain)
  __INIT_VAR(data__->LISTO,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->CALIBRANDO,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->CAL_ESTADO,0,retain)
  __INIT_VAR(data__->CAL_REF_X10,0,retain)
  __INIT_VAR(data__->CAL_ERROR_X10,0,retain)
  __INIT_VAR(data__->HASBEENINITIALIZED,0,retain)
}

// Code part
void FB_HX711_body__(FB_HX711 *data__) {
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

  FB_HX711_VARS vars;
  vars.TARA_CMD = &data__->TARA_CMD.value;
  vars.ENC_DELTA = &data__->ENC_DELTA.value;
  vars.ENC_CLICK = &data__->ENC_CLICK.value;
  vars.PESO_G = &data__->PESO_G.value;
  vars.LISTO = &data__->LISTO.value;
  vars.CALIBRANDO = &data__->CALIBRANDO.value;
  vars.CAL_ESTADO = &data__->CAL_ESTADO.value;
  vars.CAL_REF_X10 = &data__->CAL_REF_X10.value;
  vars.CAL_ERROR_X10 = &data__->CAL_ERROR_X10.value;
  
  #undef GetFbVar
  #undef SetFbVar
;
  if ((__GET_VAR(data__->HASBEENINITIALIZED,) == __BOOL_LITERAL(FALSE))) {
    #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
    #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

  fb_hx711_setup(&vars);
  
    #undef GetFbVar
    #undef SetFbVar
;
    __SET_VAR(data__->,HASBEENINITIALIZED,,__BOOL_LITERAL(TRUE));
  };
  #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
  #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

  fb_hx711_loop(&vars);
  
  #undef GetFbVar
  #undef SetFbVar
;

  goto __end;

__end:
  return;
} // FB_HX711_body__() 





void FB_OLEDI2C_init__(FB_OLEDI2C *data__, BOOL retain) {
  __INIT_VAR(data__->EN,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->ENO,__BOOL_LITERAL(TRUE),retain)
  __INIT_VAR(data__->NAV_DELTA,0,retain)
  __INIT_VAR(data__->SW_CLICK,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DIN_0,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DIN_1,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DIN_2,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DIN_3,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DIN_4,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->AIN_0,0,retain)
  __INIT_VAR(data__->AIN_1,0,retain)
  __INIT_VAR(data__->AIN_2,0,retain)
  __INIT_VAR(data__->AIN_3,0,retain)
  __INIT_VAR(data__->DOUT_0,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DOUT_1,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DOUT_2,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DOUT_3,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->DOUT_4,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->PESO_IN,0,retain)
  __INIT_VAR(data__->CAL_ESTADO_IN,0,retain)
  __INIT_VAR(data__->CAL_REF_IN,0,retain)
  __INIT_VAR(data__->CAL_ERR_IN,0,retain)
  __INIT_VAR(data__->TOGGLE_RY1,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->RETARA_HX,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->PAGINA_ACT,0,retain)
  __INIT_VAR(data__->CAL_TRIGGER,__BOOL_LITERAL(FALSE),retain)
  __INIT_VAR(data__->HASBEENINITIALIZED,0,retain)
}

// Code part
void FB_OLEDI2C_body__(FB_OLEDI2C *data__) {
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

  FB_OLEDI2C_VARS vars;
  vars.NAV_DELTA = &data__->NAV_DELTA.value;
  vars.SW_CLICK = &data__->SW_CLICK.value;
  vars.DIN_0 = &data__->DIN_0.value;
  vars.DIN_1 = &data__->DIN_1.value;
  vars.DIN_2 = &data__->DIN_2.value;
  vars.DIN_3 = &data__->DIN_3.value;
  vars.DIN_4 = &data__->DIN_4.value;
  vars.AIN_0 = &data__->AIN_0.value;
  vars.AIN_1 = &data__->AIN_1.value;
  vars.AIN_2 = &data__->AIN_2.value;
  vars.AIN_3 = &data__->AIN_3.value;
  vars.DOUT_0 = &data__->DOUT_0.value;
  vars.DOUT_1 = &data__->DOUT_1.value;
  vars.DOUT_2 = &data__->DOUT_2.value;
  vars.DOUT_3 = &data__->DOUT_3.value;
  vars.DOUT_4 = &data__->DOUT_4.value;
  vars.PESO_IN = &data__->PESO_IN.value;
  vars.CAL_ESTADO_IN = &data__->CAL_ESTADO_IN.value;
  vars.CAL_REF_IN = &data__->CAL_REF_IN.value;
  vars.CAL_ERR_IN = &data__->CAL_ERR_IN.value;
  vars.TOGGLE_RY1 = &data__->TOGGLE_RY1.value;
  vars.RETARA_HX = &data__->RETARA_HX.value;
  vars.PAGINA_ACT = &data__->PAGINA_ACT.value;
  vars.CAL_TRIGGER = &data__->CAL_TRIGGER.value;
  
  #undef GetFbVar
  #undef SetFbVar
;
  if ((__GET_VAR(data__->HASBEENINITIALIZED,) == __BOOL_LITERAL(FALSE))) {
    #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
    #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

  fb_oledi2c_setup(&vars);
  
    #undef GetFbVar
    #undef SetFbVar
;
    __SET_VAR(data__->,HASBEENINITIALIZED,,__BOOL_LITERAL(TRUE));
  };
  #define GetFbVar(var,...) __GET_VAR(data__->var,__VA_ARGS__)
  #define SetFbVar(var,val,...) __SET_VAR(data__->,var,__VA_ARGS__,val)

  fb_oledi2c_loop(&vars);
  
  #undef GetFbVar
  #undef SetFbVar
;

  goto __end;

__end:
  return;
} // FB_OLEDI2C_body__() 





void MAIN_init__(MAIN *data__, BOOL retain) {
  FB_HX711_init__(&data__->HX,retain);
  FB_OLEDI2C_init__(&data__->OLED,retain);
  FB_ENCODERROTARY_init__(&data__->ENC,retain);
}

// Code part
void MAIN_body__(MAIN *data__) {
  // Initialise TEMP variables

  __SET_VAR(data__->,OLED.NAV_DELTA,,__GET_VAR(data__->ENC.CONTEO,));
  __SET_VAR(data__->,OLED.SW_CLICK,,__GET_VAR(data__->ENC.SW_CLICK,));
  __SET_VAR(data__->,HX.ENC_DELTA,,__GET_VAR(data__->ENC.CONTEO,));
  __SET_VAR(data__->,HX.ENC_CLICK,,__GET_VAR(data__->ENC.SW_CLICK,));
  __SET_VAR(data__->,HX.TARA_CMD,,__GET_VAR(data__->OLED.RETARA_HX,));
  __SET_VAR(data__->,OLED.PESO_IN,,__GET_VAR(data__->HX.PESO_G,));
  __SET_VAR(data__->,OLED.CAL_ESTADO_IN,,__GET_VAR(data__->HX.CAL_ESTADO,));
  __SET_VAR(data__->,OLED.CAL_REF_IN,,__GET_VAR(data__->HX.CAL_REF_X10,));
  __SET_VAR(data__->,OLED.CAL_ERR_IN,,__GET_VAR(data__->HX.CAL_ERROR_X10,));

  goto __end;

__end:
  return;
} // MAIN_body__() 





