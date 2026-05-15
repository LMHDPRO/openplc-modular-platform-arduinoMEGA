#ifndef C_BLOCKS_H
#define C_BLOCKS_H

//definition of external blocks - FB_ENCODERROTARY
typedef struct {
  IEC_INT *CONTEO;
  IEC_BOOL *SW_CLICK;
  IEC_BOOL *SW_ESTADO;
} FB_ENCODERROTARY_VARS;
void fb_encoderrotary_setup(FB_ENCODERROTARY_VARS *vars);
void fb_encoderrotary_loop(FB_ENCODERROTARY_VARS *vars);

//definition of external blocks - FB_HX711
typedef struct {
  IEC_BOOL *TARA_CMD;
  IEC_INT *ENC_DELTA;
  IEC_BOOL *ENC_CLICK;
  IEC_INT *PESO_G;
  IEC_BOOL *LISTO;
  IEC_BOOL *CALIBRANDO;
  IEC_INT *CAL_ESTADO;
  IEC_INT *CAL_REF_X10;
  IEC_INT *CAL_ERROR_X10;
} FB_HX711_VARS;
void fb_hx711_setup(FB_HX711_VARS *vars);
void fb_hx711_loop(FB_HX711_VARS *vars);

//definition of external blocks - FB_OLEDI2C
typedef struct {
  IEC_INT *NAV_DELTA;
  IEC_BOOL *SW_CLICK;
  IEC_BOOL *DIN_0;
  IEC_BOOL *DIN_1;
  IEC_BOOL *DIN_2;
  IEC_BOOL *DIN_3;
  IEC_BOOL *DIN_4;
  IEC_INT *AIN_0;
  IEC_INT *AIN_1;
  IEC_INT *AIN_2;
  IEC_INT *AIN_3;
  IEC_BOOL *DOUT_0;
  IEC_BOOL *DOUT_1;
  IEC_BOOL *DOUT_2;
  IEC_BOOL *DOUT_3;
  IEC_BOOL *DOUT_4;
  IEC_INT *PESO_IN;
  IEC_INT *CAL_ESTADO_IN;
  IEC_INT *CAL_REF_IN;
  IEC_INT *CAL_ERR_IN;
  IEC_BOOL *TOGGLE_RY1;
  IEC_BOOL *RETARA_HX;
  IEC_INT *PAGINA_ACT;
  IEC_BOOL *CAL_TRIGGER;
} FB_OLEDI2C_VARS;
void fb_oledi2c_setup(FB_OLEDI2C_VARS *vars);
void fb_oledi2c_loop(FB_OLEDI2C_VARS *vars);

#endif // C_BLOCKS_H
