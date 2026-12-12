#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2021445146392856714);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2650220839536158757);
void pose_H_mod_fun(double *state, double *out_137596970521270638);
void pose_f_fun(double *state, double dt, double *out_693577350360527509);
void pose_F_fun(double *state, double dt, double *out_3967048946828178725);
void pose_h_4(double *state, double *unused, double *out_3277550802186711960);
void pose_H_4(double *state, double *unused, double *out_1060350511361627466);
void pose_h_10(double *state, double *unused, double *out_3997755509253593549);
void pose_H_10(double *state, double *unused, double *out_6207395453966315631);
void pose_h_13(double *state, double *unused, double *out_2097277121728697303);
void pose_H_13(double *state, double *unused, double *out_4272624336693960267);
void pose_h_14(double *state, double *unused, double *out_8883280188066060151);
void pose_H_14(double *state, double *unused, double *out_5023591367701111995);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}