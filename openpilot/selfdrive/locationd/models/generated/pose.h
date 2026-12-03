#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2472986140640899891);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8841689384933568813);
void pose_H_mod_fun(double *state, double *out_3235265609282151786);
void pose_f_fun(double *state, double dt, double *out_7431466508695749842);
void pose_F_fun(double *state, double dt, double *out_1179813906367722077);
void pose_h_4(double *state, double *unused, double *out_811738190859178025);
void pose_H_4(double *state, double *unused, double *out_4934898983546123914);
void pose_h_10(double *state, double *unused, double *out_7717017472332652873);
void pose_H_10(double *state, double *unused, double *out_4446025993072192914);
void pose_h_13(double *state, double *unused, double *out_1298865449565329116);
void pose_H_13(double *state, double *unused, double *out_8147172808878456715);
void pose_h_14(double *state, double *unused, double *out_4548971419222586855);
void pose_H_14(double *state, double *unused, double *out_2546246831733616510);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}