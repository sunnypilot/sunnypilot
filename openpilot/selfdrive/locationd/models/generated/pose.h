#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7447866501727851137);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7785789678703544914);
void pose_H_mod_fun(double *state, double *out_6563854452821526323);
void pose_f_fun(double *state, double dt, double *out_2793828474143512039);
void pose_F_fun(double *state, double dt, double *out_8412636674745133020);
void pose_h_4(double *state, double *unused, double *out_7926877625634424788);
void pose_H_4(double *state, double *unused, double *out_2380507213236295019);
void pose_h_10(double *state, double *unused, double *out_361688692053864160);
void pose_H_10(double *state, double *unused, double *out_1121535886534975882);
void pose_h_13(double *state, double *unused, double *out_8606522882325995262);
void pose_H_13(double *state, double *unused, double *out_831766612096037782);
void pose_h_14(double *state, double *unused, double *out_805342008965213067);
void pose_H_14(double *state, double *unused, double *out_2815623739881178618);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}