#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_705359616218612747);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5760620970478963215);
void pose_H_mod_fun(double *state, double *out_42187015010369244);
void pose_f_fun(double *state, double dt, double *out_8343667058164137028);
void pose_F_fun(double *state, double dt, double *out_1034673942754552680);
void pose_h_4(double *state, double *unused, double *out_3839064210202428543);
void pose_H_4(double *state, double *unused, double *out_6334055301590513462);
void pose_h_10(double *state, double *unused, double *out_5206229137225820555);
void pose_H_10(double *state, double *unused, double *out_6771565151796704241);
void pose_h_13(double *state, double *unused, double *out_782456130145640928);
void pose_H_13(double *state, double *unused, double *out_1276575906726187467);
void pose_h_14(double *state, double *unused, double *out_1414939179440920925);
void pose_H_14(double *state, double *unused, double *out_2370814445251028933);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}