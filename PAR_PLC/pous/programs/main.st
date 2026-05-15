PROGRAM main
VAR
	core : FB_DIANACORE;
	v_din0 : bool AT %IX0.0 := FALSE;
	v_din1 : bool AT %IX0.1 := FALSE;
	v_din2 : bool AT %IX0.2 := FALSE;
	v_din3 : bool AT %IX0.3 := FALSE;
	v_din4 : bool AT %IX0.4 := FALSE;
	v_ain0 : int AT %IW0 := 0;
	v_ain1 : int AT %IW1 := 0;
	v_ain2 : int AT %IW2 := 0;
	v_ain3 : int AT %IW3 := 0;
	v_ry1 : bool AT %QX0.0 := FALSE;
	v_ry2 : bool AT %QX0.1 := FALSE;
	v_tr1 : bool AT %QX0.2 := FALSE;
	v_tr2 : bool AT %QX0.3 := FALSE;
	v_ao1 : int AT %QW0 := 0;
	v_ao2 : int AT %QW1 := 0;
	v_ao3 : int AT %QW2 := 0;
	v_ao4 : int AT %QW3 := 0;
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