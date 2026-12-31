#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_883530734696462340);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3654347083426950345);
void car_H_mod_fun(double *state, double *out_1597022200765930999);
void car_f_fun(double *state, double dt, double *out_7800809327099433404);
void car_F_fun(double *state, double dt, double *out_2583560781588437962);
void car_h_25(double *state, double *unused, double *out_4049714543616646871);
void car_H_25(double *state, double *unused, double *out_3197808642161938110);
void car_h_24(double *state, double *unused, double *out_1200678361700931556);
void car_H_24(double *state, double *unused, double *out_5370458241167437676);
void car_h_30(double *state, double *unused, double *out_2599083150987763704);
void car_H_30(double *state, double *unused, double *out_679475683654689483);
void car_h_26(double *state, double *unused, double *out_6015356440636833720);
void car_H_26(double *state, double *unused, double *out_6939311961035994334);
void car_h_27(double *state, double *unused, double *out_1012928492172314186);
void car_H_27(double *state, double *unused, double *out_8546475789619580397);
void car_h_29(double *state, double *unused, double *out_7600756418648609349);
void car_H_29(double *state, double *unused, double *out_169244339340297299);
void car_h_28(double *state, double *unused, double *out_6014601759833159831);
void car_H_28(double *state, double *unused, double *out_5251643356409827873);
void car_h_31(double *state, double *unused, double *out_3774520481332140982);
void car_H_31(double *state, double *unused, double *out_7565520063269345810);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}