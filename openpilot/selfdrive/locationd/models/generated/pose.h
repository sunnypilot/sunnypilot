#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8355019928418992448);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7146860090573368202);
void pose_H_mod_fun(double *state, double *out_1603517642333887179);
void pose_f_fun(double *state, double dt, double *out_7667503558649501108);
void pose_F_fun(double *state, double dt, double *out_511084721946604463);
void pose_h_4(double *state, double *unused, double *out_6875083453342140332);
void pose_H_4(double *state, double *unused, double *out_6756036027372967914);
void pose_h_10(double *state, double *unused, double *out_7929723339359383661);
void pose_H_10(double *state, double *unused, double *out_9149339136637678392);
void pose_h_13(double *state, double *unused, double *out_3455882260175699626);
void pose_H_13(double *state, double *unused, double *out_8478434221004250901);
void pose_h_14(double *state, double *unused, double *out_1546033242028536389);
void pose_H_14(double *state, double *unused, double *out_3673247595077595618);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}