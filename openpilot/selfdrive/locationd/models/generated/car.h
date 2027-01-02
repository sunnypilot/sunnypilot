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
void car_err_fun(double *nom_x, double *delta_x, double *out_4379172647059592193);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5112595163688263994);
void car_H_mod_fun(double *state, double *out_3945485185543312941);
void car_f_fun(double *state, double dt, double *out_6034647658568507911);
void car_F_fun(double *state, double dt, double *out_62860304143673586);
void car_h_25(double *state, double *unused, double *out_6240235418299816208);
void car_H_25(double *state, double *unused, double *out_4820793929882315921);
void car_h_24(double *state, double *unused, double *out_7954507793036380184);
void car_H_24(double *state, double *unused, double *out_74284602915806887);
void car_h_30(double *state, double *unused, double *out_6083048749948687063);
void car_H_30(double *state, double *unused, double *out_7339126888389564548);
void car_h_26(double *state, double *unused, double *out_7401315326079571321);
void car_H_26(double *state, double *unused, double *out_1079290611008259697);
void car_h_27(double *state, double *unused, double *out_7283307932146194577);
void car_H_27(double *state, double *unused, double *out_8884023114136043851);
void car_h_29(double *state, double *unused, double *out_695480005669899414);
void car_H_29(double *state, double *unused, double *out_7849358232703956732);
void car_h_28(double *state, double *unused, double *out_2281634664485348932);
void car_H_28(double *state, double *unused, double *out_2766959215634426158);
void car_h_31(double *state, double *unused, double *out_4521715942986367781);
void car_H_31(double *state, double *unused, double *out_453082508774908221);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}